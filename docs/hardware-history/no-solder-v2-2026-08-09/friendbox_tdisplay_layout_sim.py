#!/usr/bin/env python3
import tkinter as tk
from tkinter import ttk
import json

S=7.0; PAD=25
BOX_W=60.0; BOX_H=88.0
WIN={"x":8.2,"y":10.6,"w":39.6,"h":52.3}
BOARD={"w":26.3126243465,"h":61.982208,"depth":9.88}
LCD={"w":25.95,"h":49.87,"top":7.862208}
ACTIVE={"w":22.70,"h":42.72}
bx=(BOX_W-BOARD["w"])/2; by=9.0

root=tk.Tk(); root.title("FriendBox V2 — T-Display-S3 placement")
cv=tk.Canvas(root,width=int(BOX_W*S+2*PAD),height=int(BOX_H*S+2*PAD),bg="white")
cv.grid(row=0,column=0,rowspan=2,padx=8,pady=8)
info=ttk.Label(root,justify="left")
info.grid(row=0,column=1,sticky="nw",padx=8,pady=8)
selected={"drag":False,"dx":0,"dy":0}

def draw():
    cv.delete("all")
    cv.create_rectangle(PAD,PAD,PAD+BOX_W*S,PAD+BOX_H*S,fill="#dfe3e7",outline="#333",width=2)
    cv.create_rectangle(PAD+WIN["x"]*S,PAD+WIN["y"]*S,
                        PAD+(WIN["x"]+WIN["w"])*S,PAD+(WIN["y"]+WIN["h"])*S,
                        fill="#d8f4ff",outline="#168aad",width=2)
    cv.create_rectangle(PAD+bx*S,PAD+by*S,PAD+(bx+BOARD["w"])*S,PAD+(by+BOARD["h"])*S,
                        fill="#20262e",outline="black",width=2,tags="board")
    cv.create_rectangle(PAD+bx*S,PAD+by*S,PAD+(bx+BOARD["w"])*S,PAD+(by+7.8)*S,
                        fill="#f4a261",outline="#e76f51",tags="board")
    sx=bx+(BOARD["w"]-LCD["w"])/2; sy=by+LCD["top"]
    ax= sx+(LCD["w"]-ACTIVE["w"])/2; ay=sy+(LCD["h"]-ACTIVE["h"])/2
    cv.create_rectangle(PAD+sx*S,PAD+sy*S,PAD+(sx+LCD["w"])*S,PAD+(sy+LCD["h"])*S,
                        fill="#101820",outline="#222",tags="board")
    cv.create_rectangle(PAD+ax*S,PAD+ay*S,PAD+(ax+ACTIVE["w"])*S,PAD+(ay+ACTIVE["h"])*S,
                        fill="#4361ee",outline="#4cc9f0",width=2,tags="board")
    cv.create_text(PAD+(ax+ACTIVE["w"]/2)*S,PAD+(ay+ACTIVE["h"]/2)*S,
                   text="170×320\nACTIVE",fill="white",font=("TkDefaultFont",9,"bold"),tags="board")
    antenna_clear=max(0, WIN["y"]-by)
    active_bottom=ay+ACTIVE["h"]; hidden=max(0, active_bottom-(WIN["y"]+WIN["h"]))
    info.config(text=f"""Board top-left: x={bx:.1f} mm, y={by:.1f} mm
Board: {BOARD["w"]:.31g} × {BOARD["h"]:.3f} × {BOARD["depth"]:.2f} mm
Window estimate: {WIN["w"]:.1f} × {WIN["h"]:.1f} mm

Antenna-zone top hidden by metal: {antenna_clear:.1f} mm
Active LCD below window: {hidden:.2f} mm

Drag board to compare positions.
Arrow keys: 0.5 mm
Shift+arrow: 0.1 mm

Design target:
• antenna zone mostly behind PVC window
• active LCD wholly/nearly wholly in window
• buttons below window in metal area
• USB cable routed to seam with 90° plug
""")

def down(e):
    x=(e.x-PAD)/S; y=(e.y-PAD)/S
    if bx<=x<=bx+BOARD["w"] and by<=y<=by+BOARD["h"]:
        selected["drag"]=True; selected["dx"]=x-bx; selected["dy"]=y-by
def move(e):
    global bx,by
    if selected["drag"]:
        x=(e.x-PAD)/S; y=(e.y-PAD)/S
        bx=round(x-selected["dx"],2); by=round(y-selected["dy"],2); draw()
def up(e): selected["drag"]=False
def key(e):
    global bx,by
    step=.1 if (e.state & 1) else .5
    if e.keysym=="Left": bx-=step
    elif e.keysym=="Right": bx+=step
    elif e.keysym=="Up": by-=step
    elif e.keysym=="Down": by+=step
    else: return
    bx=round(bx,2); by=round(by,2); draw()

cv.bind("<Button-1>",down); cv.bind("<B1-Motion>",move); cv.bind("<ButtonRelease-1>",up)
root.bind("<Key>",key)
draw(); root.mainloop()
