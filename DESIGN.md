# DESIGN.md: Open Remote Camera

## Identity & Purpose
Open Remote Camera is a focused desktop remote-shooting instrument for USB-tethered digital cameras (reference: Canon EOS 60D). The interface behaves like a physical camera monitor and control deck: the Live View frame is the primary subject, and controls stay quiet, legible, and tactile around it.

## Antislop Dials
- `Dial: ENERGY 1 / RHYTHM 1 / MOTION 1`
- **ENERGY 1 (Calm):** Utilitarian instrument precision. Nothing competes with the Live View image.
- **RHYTHM 1 (Uniform):** Predictable, fixed-zone desktop layout (top status bar, dominant Live View canvas, collapsible right control rail, bottom recent-captures strip).
- **MOTION 1 (Functional):** State-driven feedback only (shutter trigger flash, AF lock indicator, transfer progress bar). No decorative fade-ups, bounces, or floating effects.

## Color Palette (Dark Instrument Theme)
- **Canvas Surround (Neutral Base):** `#121316` (matte dark charcoal to preserve eye adaptation for Live View framing and exposure judgment)
- **Control Surface (Elevated Neutral):** `#1C1E22` (control dock, top status bar, thumbnail strip)
- **Hairline Divider:** `#2C3038` (1px structural separation instead of heavy drop shadows)
- **Primary Text:** `#EAECEF` (high-contrast off-white on `#1C1E22` and `#121316`)
- **Secondary Label Text:** `#9AA1AE` (WCAG AA >= 4.5:1 on `#1C1E22` for parameter labels)
- **Unavailable / Unsupported State:** `#5F6673` (disabled camera controls that are not supported in the current camera mode)
- **Deliberate Accent (1):** `#E04F33` (shutter tally red-orange, reserved strictly for the Shutter Release button, active Live View tally dot, and critical alerts)
- **Status Lock (Semantic):** `#3FA36C` (used only for USB Connected and AF Lock indicators)

## Typography
- **UI Labels:** Platform native sans-serif (Qt system font) for zero-friction legibility across macOS, Windows, and Linux.
- **Exposure & Camera Readouts:** Monospace / tabular numerals (`ISO`, `Shutter Speed`, `Aperture`, `White Balance`) so numeric steps (`1/125` -> `1/250`, `f/2.8` -> `f/4.0`) never shift horizontally during adjustment.

## Layout & Camera Control Character
- **Live View-First:** 70-80% of the main window on wide desktop layouts; aspect ratio strictly preserved (`fit to window` by default), with collapsible control rail and fullscreen toggle (double-click or shortcut).
- **Tactile Control Rail:** Controls grouped by shooting workflow:
  1. Primary Action: Shutter Release (distinctive circular/tactile trigger with `#E04F33` accent) + Focus trigger.
  2. Exposure Triangle: ISO, Shutter Speed, Aperture (stepped selectors with clear current value).
  3. Color & Focus Mode: White Balance, AF/MF status.
- **Corner Radius:** Crisp `4px` on parameter selectors and buttons, `6px` on dock containers; circular shape reserved exclusively for the Shutter Release trigger.
- **Resilience:** Explicit states for camera disconnected (empty/prompt), connecting/transferring (loading/progress), and USB or write error (clear actionable message).
