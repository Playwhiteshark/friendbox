#!/usr/bin/env python3
"""
FriendBox 2.5D mechanical fit simulator
Pure standard-library Python (tkinter + json).
Coordinates are millimetres. Origin = top-left of the 60 x 88 mm portrait enclosure.

Controls
--------
Click a component to select.
Drag: move in X/Y.
Arrow keys: nudge 1 mm.
Shift + arrows: nudge 0.1 mm.
R: rotate selected component 90 degrees.
W / S: raise / lower Z by 0.5 mm.
1: recommended preset.
2: header-mounted XIAO preset (taller).
Ctrl+S: save current layout JSON.

The tool is intentionally "2.5D": exact X/Y rectangles + actual Z intervals.
That is much more useful for this shallow enclosure than a decorative 3D model.
"""
import tkinter as tk
from tkinter import ttk, filedialog
import json, math, os

BOX_W, BOX_H = 60.0, 88.0
INNER_X, INNER_Y, INNER_W, INNER_H = 1.5, 1.5, 57.0, 85.0
INNER_Z = 16.0

WINDOW = dict(x=8.2, y=10.6, w=39.6, h=52.3)
RECESS = dict(x=5.5, y=8.3, w=44.6, h=57.1)

SCALE = 7.0
PAD = 25
CANVAS_W = int(BOX_W*SCALE + 2*PAD)
CANVAS_H = int(BOX_H*SCALE + 2*PAD)

COLORS = {
    "breadboard":"#f4f4f4",
    "screen":"#1d3557",
    "xiao":"#e63946",
    "button":"#f4a261",
    "antenna":"#222222",
    "usb_notch":"#8d99ae"
}

class Part:
    def __init__(self,name,x,y,w,h,z0,z1,layer,color,rotatable=True,window_fit=False):
        self.name=name; self.x=x; self.y=y; self.w=w; self.h=h
        self.z0=z0; self.z1=z1; self.layer=layer; self.color=color
        self.rotatable=rotatable; self.window_fit=window_fit
    def as_dict(self):
        return {k:getattr(self,k) for k in ("x","y","w","h","z0","z1","layer")}

def make_parts(header=False):
    xiao_z1 = 15.5 if header else 13.8
    return [
        Part("breadboard",2.5,3.0,55,82,0,8.8,"base",COLORS["breadboard"],False),
        Part("screen",12.0,14.9,32,43.7,13.42,16.0,"lid",COLORS["screen"],True,True),
        Part("xiao",21.1,64.0,17.8,21,8.8,xiao_z1,"base",COLORS["xiao"]),
        Part("button",50.0,69.5,6,6,10.5,15.5,"lid",COLORS["button"],False),
        Part("antenna",11.3,42.0,37.4,17.5,8.9,9.2,"base",COLORS["antenna"]),
        Part("usb_notch",24.5,83.0,11,5,9.5,15.0,"cutout",COLORS["usb_notch"],False),
    ]

def overlap_1d(a0,a1,b0,b1):
    return min(a1,b1) - max(a0,b0) > 1e-6
def boxes_collide(a,b):
    # cutout is intentionally void, not a physical part
    if a.layer=="cutout" or b.layer=="cutout": return False
    # breadboard supports items that start exactly at/above its upper surface.
    return (overlap_1d(a.x,a.x+a.w,b.x,b.x+b.w) and
            overlap_1d(a.y,a.y+a.h,b.y,b.y+b.h) and
            overlap_1d(a.z0,a.z1,b.z0,b.z1))

class App:
    def __init__(self,root):
        self.root=root
        self.root.title("FriendBox 2.5D Fit Simulator")
        self.parts=make_parts(False)
        self.selected=None
        self.drag_dx=self.drag_dy=0
        self.build()
        self.bind()
        self.redraw()

    def build(self):
        main=ttk.Frame(self.root,padding=8); main.pack(fill="both",expand=True)
        left=ttk.Frame(main); left.grid(row=0,column=0,sticky="nsew")
        right=ttk.Frame(main); right.grid(row=0,column=1,sticky="ns",padx=(12,0))
        main.columnconfigure(0,weight=1); main.rowconfigure(0,weight=1)

        self.cv=tk.Canvas(left,width=CANVAS_W,height=CANVAS_H,bg="white",highlightthickness=1)
        self.cv.pack(fill="both",expand=True)

        ttk.Label(right,text="Selected",font=("TkDefaultFont",11,"bold")).pack(anchor="w")
        self.sel=ttk.Label(right,text="None"); self.sel.pack(anchor="w",pady=(0,8))
        self.xyz=ttk.Label(right,text=""); self.xyz.pack(anchor="w")
        self.status=tk.Text(right,width=42,height=18,wrap="word"); self.status.pack(pady=8)
        self.status.configure(state="disabled")

        ttk.Button(right,text="Preset 1 — low-profile",command=lambda:self.preset(False)).pack(fill="x")
        ttk.Button(right,text="Preset 2 — header-mounted XIAO",command=lambda:self.preset(True)).pack(fill="x",pady=(4,0))
        ttk.Button(right,text="Save layout JSON",command=self.save).pack(fill="x",pady=(12,0))

        ttk.Label(right,text="\nControls:\nDrag = XY\nArrows = 1 mm\nShift+Arrows = 0.1 mm\nR = rotate\nW/S = Z ±0.5 mm\n\nBlue = clear plastic window\nDashed = estimated inner wall",
                  justify="left").pack(anchor="w")

    def mmxy(self,event):
        return (event.x-PAD)/SCALE,(event.y-PAD)/SCALE

    def bind(self):
        self.cv.bind("<Button-1>",self.on_down)
        self.cv.bind("<B1-Motion>",self.on_drag)
        self.root.bind("<Key>",self.on_key)
        self.root.bind("<Control-s>",lambda e:self.save())

    def on_down(self,e):
        x,y=self.mmxy(e)
        # reverse order for top-most selection
        for p in reversed(self.parts):
            if p.x<=x<=p.x+p.w and p.y<=y<=p.y+p.h:
                self.selected=p
                self.drag_dx=x-p.x; self.drag_dy=y-p.y
                self.redraw(); return
        self.selected=None; self.redraw()

    def on_drag(self,e):
        if not self.selected: return
        x,y=self.mmxy(e)
        self.selected.x=round(x-self.drag_dx,1)
        self.selected.y=round(y-self.drag_dy,1)
        self.redraw()

    def on_key(self,e):
        if e.char=="1": self.preset(False); return
        if e.char=="2": self.preset(True); return
        if not self.selected: return
        step=.1 if (e.state & 0x1) else 1.0
        if e.keysym=="Left": self.selected.x-=step
        elif e.keysym=="Right": self.selected.x+=step
        elif e.keysym=="Up": self.selected.y-=step
        elif e.keysym=="Down": self.selected.y+=step
        elif e.char.lower()=="r" and self.selected.rotatable:
            cx=self.selected.x+self.selected.w/2; cy=self.selected.y+self.selected.h/2
            self.selected.w,self.selected.h=self.selected.h,self.selected.w
            self.selected.x=cx-self.selected.w/2; self.selected.y=cy-self.selected.h/2
        elif e.char.lower()=="w":
            self.selected.z0+=.5; self.selected.z1+=.5
        elif e.char.lower()=="s":
            self.selected.z0-=.5; self.selected.z1-=.5
        self.selected.x=round(self.selected.x,2); self.selected.y=round(self.selected.y,2)
        self.redraw()

    def preset(self,header):
        self.parts=make_parts(header)
        self.selected=None
        self.redraw()

    def part_issues(self,p):
        issues=[]
        # Use outer boundary for lid/cutout; effective inner boundary for base parts.
        if p.layer=="base":
            if p.x<INNER_X or p.y<INNER_Y or p.x+p.w>INNER_X+INNER_W or p.y+p.h>INNER_Y+INNER_H:
                issues.append("outside estimated inner XY boundary")
        else:
            if p.x<0 or p.y<0 or p.x+p.w>BOX_W or p.y+p.h>BOX_H:
                issues.append("outside enclosure outline")
        if p.z0 < -1e-6 or p.z1 > INNER_Z+1e-6:
            issues.append(f"Z exceeds estimated 0–{INNER_Z:.1f} mm cavity")
        if p.window_fit:
            if not (p.x>=WINDOW["x"] and p.y>=WINDOW["y"] and
                    p.x+p.w<=WINDOW["x"]+WINDOW["w"] and p.y+p.h<=WINDOW["y"]+WINDOW["h"]):
                issues.append("screen PCB does not fit behind clear-window rectangle")
        return issues

    def all_issues(self):
        out=[]
        for p in self.parts:
            for s in self.part_issues(p):
                out.append(f"{p.name}: {s}")
        for i,a in enumerate(self.parts):
            for b in self.parts[i+1:]:
                if boxes_collide(a,b):
                    out.append(f"3D collision: {a.name} ↔ {b.name}")
        # Mechanical warning: antenna under/near screen is an RF experiment even if no collision.
        out.append("RF note: mechanical fit ≠ RF guarantee. Test closed-box RSSI before committing antenna location.")
        return out

    def redraw(self):
        self.cv.delete("all")
        # enclosure
        self.cv.create_rectangle(PAD,PAD,PAD+BOX_W*SCALE,PAD+BOX_H*SCALE,fill="#dfe3e7",outline="#333",width=2)
        # inner
        x1=PAD+INNER_X*SCALE; y1=PAD+INNER_Y*SCALE
        x2=x1+INNER_W*SCALE; y2=y1+INNER_H*SCALE
        self.cv.create_rectangle(x1,y1,x2,y2,outline="#777",dash=(5,4))
        # window recess and clear area
        for r,color in [(RECESS,"#667"),(WINDOW,"#2a9df4")]:
            self.cv.create_rectangle(PAD+r["x"]*SCALE,PAD+r["y"]*SCALE,
                                     PAD+(r["x"]+r["w"])*SCALE,PAD+(r["y"]+r["h"])*SCALE,
                                     outline=color,width=2)
        self.cv.create_text(PAD+(WINDOW["x"]+WINDOW["w"]/2)*SCALE,PAD+(WINDOW["y"]+3)*SCALE,
                            text="CLEAR WINDOW",fill="#1479b8",font=("TkDefaultFont",8,"bold"))

        issues=self.all_issues()
        collision_names=set()
        for msg in issues:
            if msg.startswith("3D collision:"):
                pair=msg.split(": ",1)[1].split(" ↔ ")
                collision_names.update(pair)

        for p in self.parts:
            x1=PAD+p.x*SCALE; y1=PAD+p.y*SCALE; x2=x1+p.w*SCALE; y2=y1+p.h*SCALE
            fill=p.color
            stipple="gray25" if p.layer=="cutout" else ""
            outline="#ff0000" if p.name in collision_names or self.part_issues(p) else "#111"
            width=4 if p is self.selected else 2
            self.cv.create_rectangle(x1,y1,x2,y2,fill=fill,outline=outline,width=width,stipple=stipple)
            fg="white" if p.name in ("screen","antenna") else "black"
            self.cv.create_text((x1+x2)/2,(y1+y2)/2,text=p.name,fill=fg,font=("TkDefaultFont",8,"bold"))

        if self.selected:
            p=self.selected
            self.sel.configure(text=p.name)
            self.xyz.configure(text=f"x={p.x:.1f}  y={p.y:.1f}  size={p.w:.1f}×{p.h:.1f}\nz={p.z0:.1f}…{p.z1:.1f} mm")
        else:
            self.sel.configure(text="None"); self.xyz.configure(text="")

        self.status.configure(state="normal"); self.status.delete("1.0","end")
        if issues:
            self.status.insert("end","FIT / DESIGN CHECKS\n\n")
            for msg in issues:
                self.status.insert("end","• "+msg+"\n")
        else:
            self.status.insert("end","No detected geometric issues.")
        self.status.configure(state="disabled")

    def save(self):
        path=filedialog.asksaveasfilename(defaultextension=".json",filetypes=[("JSON","*.json")],initialfile="friendbox_layout_saved.json")
        if not path: return
        data={p.name:p.as_dict() for p in self.parts}
        with open(path,"w",encoding="utf-8") as f: json.dump(data,f,indent=2)

if __name__=="__main__":
    root=tk.Tk()
    App(root)
    root.mainloop()
