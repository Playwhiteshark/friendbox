# FriendBox mechanical/electrical design bundle

## What this is
A 2.5D mechanical layout for the 88 x 60 x 18 mm Maccaferri USB tin shown in the photos.
The enclosure appears to match the common C1192-style partial-window tin.

The simulator uses exact X/Y rectangles and Z intervals. This is intentionally simpler than full CAD:
for a shallow box, the main questions are:
1. Is every footprint inside the case/window?
2. Do two things occupy the same X/Y area at overlapping Z heights?
3. Is the total stack below the internal lid plane?
4. Can USB and antenna routing reach an edge?

## Important measured vs estimated values
- Outer tin: 88 x 60 x 18 mm — matched to published C1192-style box and user measurement.
- Clear window: ~52.3 x 39.6 mm — estimated by calibrating the user's top-down photo to the 88 x 60 mm outer size.
- Effective internal cavity: 85 x 57 x ~16 mm — conservative estimate; MEASURE this before final assembly.
- Breadboard: 82 x 55 x 8.8 mm — standard half-board estimate; replace with your actual measurement.
- XIITIA 1.54" ST7789 module: 43.7 x 32 x 2.58 mm.
- XIAO ESP32-S3: 21 x 17.8 mm plan size.
- XIAO FPC antenna A-02: 37.4 x 17.5 mm, 65 mm coax.

## Recommended mechanical architecture
Portrait orientation:
- TFT glued/taped flat to the inside of the transparent lid window.
- Do NOT install a tall straight pin header on the TFT. Solder wires flat to its 8 pads.
- Breadboard fills the base.
- XIAO goes at the bottom/logo end, USB-C pointing toward the short wall.
- Start with XIAO mounted low-profile (soldered leads or the shortest workable header arrangement).
- One 6x6 tactile button mounts under the lid in the lower-right metal area.
- USB gets a U-shaped EDGE NOTCH, not a large rectangular face cutout.
- First test the antenna internally. Only if closed-box RSSI is poor, route the 1.13 mm coax through a tiny seam notch and put the FPC antenna on a non-metal spacer outside.

## Hole/cut strategy
### Button
Do not drill until the exact button is in hand.
For a common 6x6 tactile switch with ~3.5 mm actuator:
- Start with ~4.0 mm round hole.
- Tape both faces.
- Support tin against scrap wood.
- Make a light centre dimple.
- Drill a 1.5–2 mm pilot, then final HSS bit at low speed.
- Clamp the lid; thin sheet can grab and spin.
- Deburr with a needle file/countersink.
- Insulate exposed edge.

### USB-C
Do NOT try to drill a rectangular hole in the face.
- Put XIAO with USB-C facing the short edge.
- Mark the connector/plug position with the board physically installed.
- File/cut a U-notch down from the lid/base edge.
- Start around 11 mm wide x 5 mm high, deliberately undersize.
- File until YOUR USB-C plug enters without rubbing.
- Add electrical tape, hot glue, or edge trim to the cut metal.

### Antenna
Do not make an antenna hole on day one.
Run a closed-box Wi-Fi test first.
If the signal degrades badly:
- make a ~2 mm seam notch for the 1.13 mm coax;
- route only the coax through it;
- keep the FPC radiator itself off the metal using plastic/foam/card spacer.

## Wiring
TFT:
- VCC -> XIAO 3V3
- BL -> XIAO 3V3
- GND -> XIAO GND
- SCL/SCK -> XIAO D8 / GPIO7
- SDA/MOSI -> XIAO D10 / GPIO9
- CS -> XIAO D1 / GPIO2
- RST -> XIAO D2 / GPIO3
- DC -> XIAO D3 / GPIO4

Button:
- one side -> XIAO D4 / GPIO5
- other side -> GND
- firmware uses INPUT_PULLUP

## Running the simulator
Python 3:
    python friendbox_layout_sim.py

No pip installs are needed if your Python installation includes tkinter.

Controls:
- click + drag: X/Y
- arrows: 1 mm
- Shift+arrows: 0.1 mm
- R: rotate
- W/S: Z +/- 0.5 mm
- 1: low-profile XIAO preset
- 2: taller/header-mounted XIAO preset
- Ctrl+S: save layout

## Biggest unresolved measurement
The critical dimension is NOT the 88x60 footprint; it is the real usable internal Z-height after the lid overlap.
Before committing, measure:
1. breadboard total height;
2. breadboard + XIAO/header height;
3. inner base floor to inner lid/window surface when fully closed.
Then edit INNER_Z and XIAO z-height in the simulator.
