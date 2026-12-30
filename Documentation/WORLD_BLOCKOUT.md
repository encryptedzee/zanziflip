# ZanziFlip - World and Level Blockout

## First level: Forodhani Waterfront Prototype

This is a compact gameplay space inspired by the public waterfront character of Forodhani and the adjacent Stone Town setting. It is not a survey-accurate reconstruction and should not be used to infer real-world diving access or safety.

### Zones

1. **Spawn promenade:** Safe starting area, player orientation and short tutorial prompts.
2. **Waterfront social strip:** Placeholder building masses and vendor/NPC staging points.
3. **Dive platform:** Clearly marked game-only interaction zone; press E to begin.
4. **Game water zone:** Invisible trigger volume used to detect a virtual entry and complete the attempt.
5. **Discovery point:** Optional collectible to test pickup, reward and HUD flow.
6. **Return point:** Player reset location after each attempt.

## Visual reference plan

Before final modeling, gather authorized reference photography for:
- Forodhani waterfront promenade and sea wall.
- Old Fort / Ngome Kongwe exterior and public-facing context.
- Stone Town street widths, doors, balconies, coral-stone surfaces and rooflines.
- Waterfront food stalls, signage, seating and evening lighting.
- Indian Ocean water colour, wave direction, foam and reflections.
- Local clothing, public activity and daily rhythms.

## Greybox dimensions

The runtime C++ scene is intentionally approximate and uses Unreal basic shapes. The coordinates and dimensions are only for testing character scale, camera framing and the dive loop. They are not geographic measurements.

## Later expansion map

- Stone Town exploration district.
- Cultural landmark and museum visit.
- Ferry arrival sequence.
- Nungwi/Kendwa-inspired beach chapter.
- Optional island discovery locations.

## Art replacement strategy

Replace primitives in stages: promenade and sea wall -> buildings -> props and signage -> foliage -> water material and shoreline -> NPCs -> lighting and soundscape. Maintain collision and navigation tests while replacing meshes.
