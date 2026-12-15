FriendBox V2 — NO-SOLDER mechanical plan

Architecture:
- Use one preassembled LILYGO T-Display-S3 per box.
- No breadboard is required in the final gift.
- No separate TFT wiring.
- No external button wiring.
- Use one of the board's existing GPIO0/GPIO14 pushbuttons through a small access hole/pusher.
- Use the board's built-in PCB Wi-Fi antenna.
- Do NOT plan on the U.FL connector: on this board the RF selector 0-ohm resistor normally must be moved to select the external antenna, which violates the no-solder constraint.

Important dimensions:
- C1192-family tin: nominal 87–88 x 60 x 18 mm.
- Comparable/OEM tinplate thickness: ~0.20–0.23 mm.
- Photo-derived clear PVC window: ~39.6 x 52.3 mm.
- LILYGO official STEP-derived full assembly: 26.313 x 61.982 x 9.88 mm.
- STEP-derived LCD solid: 25.95 x 49.87 x 1.53 mm.
- 1.9-inch LCD active area: 22.70 x 42.72 mm.

Recommended starting placement:
- portrait tin, 60 mm wide × 88 mm tall;
- center T-Display horizontally;
- board top about 9 mm below outer top edge.

This deliberately favors RF:
- the PCB antenna at the top of the T-Display lies almost entirely behind the nonconductive PVC window;
- the active LCD remains essentially fully visible;
- the user buttons land below the window, in the metal/logo area;
- the whole board thickness is only 9.88 mm, so the breadboard-depth problem disappears.

Power:
The screen-optimal board position does NOT put its USB-C socket directly at the tin wall.
Lowest-risk no-solder solution:
- use a 90-degree USB-C plug/cable;
- route the cable sideways to the lid/base seam;
- either allow the lid to sit a few millimetres proud, or file a small rounded cable notch in the seam.
Do not cut a large USB-C-shaped rectangular hole unless you need to.

Button:
Do not use theoretical hole coordinates.
Mount the physical board first, dab removable marker/paint/chalk on the GPIO14 button actuator, close the lid gently to transfer the mark, then drill exactly there.
The tin is only about 0.2–0.23 mm thick, so drill supported against scrap wood.

RF:
At 2.45 GHz wavelength is about 122 mm. The ~52 mm clear window is ~0.43 wavelength in its longest dimension, so it is a very large electromagnetic aperture; the tin is not a good Faraday cage through that opening. Place the antenna behind the PVC, not behind solid tin.
