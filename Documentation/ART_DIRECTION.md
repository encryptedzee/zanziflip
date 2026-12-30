# ZanziFlip - Art Direction and Realism Standard

## Overall direction

Photorealistic, grounded, cinematic realism. ZanziFlip should feel like a believable place and a believable human experience, not a cartoon, toy-like mobile game or generic tropical template. The ambition is a high-quality third-person PC experience, while the first prototype remains a small technical vertical slice.

## Character standard

- Distinct, original Zanzibari and visiting characters with natural human proportions.
- Realistic skin shading, eyes, hair, facial expressions and clothing materials.
- Natural gait, weight transfer, foot contact, turning, stopping, idle variation and gestures.
- Close-up dialogue performance with eye focus, lip sync and subtle facial movement.
- Use MetaHuman or custom rigs where appropriate; use optimized crowd representations at distance.
- Do not copy a real person's face or voice without documented permission.

## Environment standard

- Research Forodhani and Stone Town reference material before modeling.
- Use physically based materials for coral stone, plaster, timber, metal, fabric, paving and water.
- Preserve recognizable local proportions and details: doors, balconies, rooflines, signage, stalls and waterfront edges.
- Use layered ambience: waves, gulls, footsteps, crowd conversations, vendors, distant traffic and local music where licensed.
- Daylight and evening lighting should be designed around Zanzibar's coastal atmosphere.

## Water and diving standard

- Water must have convincing surface response, reflections, wave motion, foam and entry splashes.
- The dive animation needs believable anticipation, takeoff, aerial pose, rotation, entry and recovery.
- The first C++ scaffold uses an invisible trigger and a flat primitive plane only; it is not representative of final water rendering or animation quality.
- Keep real-world safety separate from the game fantasy: the player uses a clearly designated fictional game platform and game water volume.

## Rendering and performance

- UE 5.9 is the current target engine for the scaffold.
- Evaluate Lumen, Nanite and high-quality shadows on the actual development GPU before locking settings.
- Use scalable quality presets and profile the level as crowd and foliage density increase.
- Keep the first map compact; do not introduce World Partition until the playable space warrants it.
- Prefer stable frame pacing and responsive controls over expensive effects that do not improve the player's experience.

## Prototype versus final quality

The initial project contains only engine primitive geometry and a simple placeholder body/head silhouette. These are functional greybox assets for testing scale, movement and the dive loop. They must be replaced before public playtesting with authored or properly licensed Zanzibar environment assets, a rigged character, animations, sound and a designed UI.
