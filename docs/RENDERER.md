# The renderer

`include/GLI/Specif/Render.h` is what the engine calls, without a type of SDL. `src/GLI/Specif/SDL_Render.c` is the renderer behind it, on SDL_GPU; `SDL_Render.hlsl` holds its programs, compiled by `tools/shaders.py` into
`include/GLI/Specif/SDL_Shaders.h` (for Direct3D 12, Vulkan and Metal; needs `dxc` and `spirv-cross` of the Vulkan SDK, only after a change). The engine sets its state in the structures of
`PC_DeviceState.h`; every draw takes it as it is then. A frame is collected and goes to the card as a whole at the present, because
copies to the card cannot be made while something is drawn. On the Wii `WII_Render.c` stands in its place, on GX (`docs/CONSOLES.md`).

# What the game asks of it

The inventory, made when the port still used Direct3D 8. Recorded on 2026-12-29 by a hook at the device's methods that wrote down the complete state at every
draw: the 12 scenario runs and the sweep of all 29 levels (every run still equal to the baseline), 16 million draws. Where the
source can set more than was seen, it says so. Everything is the fixed function pipeline; there are no vertex or pixel programs.

In the busiest frame: 559 draws, 36,236 primitives, 1474 render states, 907 matrices, 275 textures.

## Geometry

Triangle lists and strips, 16-bit indices, indexed and not (`DrawIndexedPrimitive`, `DrawPrimitive`; never the `UP` forms).

| Vertex | Size | Used for |
|---|---|---|
| position, normal, 1 to 4 texture coordinates (FVF 0x112, 0x212, 0x312, 0x412) | 32, 40, 48, 56 | objects |
| the same and a colour from stream 1, 4 bytes per vertex (declaration `DAT_005C02C8`) | + 4 | objects with baked light, one colour buffer per layer |
| position, normal, colour, 3 texture coordinates (FVF 0x352; 0x152 is made too) | 52 | objects with their colours in the vertex |
| position, colour, 1 texture coordinate (FVF 0x142) | 24 | sprites, particles, quads |
| position on the screen with 1/w, colour, 1 texture coordinate (FVF 0x144) | 28 | interface, menus, fades, videos |

One buffer is dynamic (usage 0x208, FVF 0x144), the others are write-only by their flags. All the same the engine reads some
back or changes them in place: `GLI_fn_vDrawIndexedTriangles` (water effect on positions, alpha of the vertices). A copy in memory is needed.

## Blend, depth, cull

16 combinations in all; with the vertex layout and the topology 74.

| Blend | Source, destination | Seen |
|---|---|---|
| none | | with and without alpha test |
| alpha | SRCALPHA, INVSRCALPHA | yes |
| additive | SRCALPHA, ONE | yes |
| modulate 2x | DESTCOLOR, SRCCOLOR | yes, always with the diffuse colour alone: the baked light in a second pass over the textured one |
| operator 0 | DESTCOLOR, ZERO (`20 = 1`) | no, only in the source |

- Alpha test: `alpha >= 192` or off, nothing else.
- Depth: test on or off, write on or off, function LESSEQUAL; EQUAL for further layers over an alpha-tested one; ALWAYS for the full
  screen quad. The format is 32 bits (D32), else 16. No stencil, no depth bias.
- Cull: none and CW. CCW is for mirrored cameras and flipped objects (source only).

## Texture stages

At most two. The operations of a stage are the same few pairs, as (operation, arguments):

| Stage 0 | Stage 1 |
|---|---|
| texture x diffuse (MODULATE); MODULATE2X; texture alone, alpha x diffuse; diffuse alone (no texture) | off |
| texture alone, alpha x diffuse | BLENDCURRENTALPHA of texture and current |
| texture x diffuse | ADD of current and texture, alpha MODULATE |

Source only: "texture alone" for colour and alpha both (layers with operator 0 or 5, and 2 or 8 with a colour operator that is
not 2), a texture in the modulate 2x pass (`p_stLightMapTexture`), and MODULATE in stage 1.

- Coordinates: any of the first four sets, times a 2D matrix (`TEXTURETRANSFORMFLAGS` 2, translation in the third row), one matrix per
  stage. Source only: the normal in camera space as coordinate (operator source 4, chrome).
- Address: wrap or clamp, for each direction. Filter: linear, mip filter linear, point (without `TriLinear`) or none.
- Textures: A8R8G8B8, with and without mip levels, 8 to 512 on a side, not always square; X8R8G8B8 512 x 512 for pictures and videos.
- The settings change little: `TexturesCompressed` makes them DXT1/DXT3, the 16-bit files R5G6B5, A1R5G5B5 and A4R4G4B4, `TriLinear=0` the
  mip filter, `TnL=0` buffer flags only. The draws are the same.

## Light and fog

- Light on or off for each draw. Up to 8 lights in the source, up to 2 seen: directional and point (attenuation 1, 9/range, 0; with a
  range). A spot is in the source only. The colours of a "painting" light go into its ambient part.
- Material: diffuse, ambient, emissive with one alpha. Specular is off. Global ambient colour. `NORMALIZENORMALS` for scaled objects.
- With light on, the colour of the vertex counts as the diffuse colour of the material if the layout has one (D3D's defaults
  `COLORVERTEX` on, `DIFFUSEMATERIALSOURCE` COLOR1). With light off it is the diffuse colour as it stands, white without one.
- Fog: linear, computed per vertex and limited to 0..1 per pixel, by the distance in depth from the camera, also behind it (no range fog), one colour, start and end. Off for additive layers.

## Frame

- `Clear` of colour and depth over the whole target, then viewports: full, two halves side by side (320 x 480, and for
  a few frames in four battle levels 320 x 240 at 0,120 and 320,120). Depth range 0 to 1.
- Projection with w = z, row vectors, left-handed. `Present` copies at
  the vertical blank in a window (swap effect 4) and flips in full screen; the frame limiter `GLI_DRV_vFlipDevice` holds the present.
- Render to a texture (`GLI_fn_vBeginRenderingToTexture`, 512 x 512, the "TV" portals of `SCT/Sectmir.c`) was not used by any level or menu.
- Pictures of the screen: `GetFrontBuffer` for the fade out and the screenshots, the back buffer for the fade in.

## What followed for the port

- One vertex and one fragment program with a few numbers as parameters can do all of it (two shorter fragment programs do the same for nearly all draws, for speed); the pipeline objects of SDL_GPU differ only by
  layout, topology and the 16 combinations. They are made when first needed.
- What Direct3D 8 does and SDL_GPU does not: texel centres half a pixel off for the screen vertices, fog and light per vertex, the
  alpha test, the texture matrices. These go into the programs.
- `TnL`, `TexturesCompressed` and the 16-bit files have no use left: the disc has a 32-bit file beside every 16-bit one.
- The vertices of an element stay on the card from the second frame in which it is drawn unchanged; until then, and after every change, they
  go with those of the frame. Three functions change them after they are made (`GLI_fn_vFillShadowBuffersOfElement`,
  `GLI_fn_vUpdateBuffersOfElement`, the water effect in `GLI_fn_vDrawIndexedTriangles`) and count `ulChange` of the buffers up: a new one has to
  do so too. In the levels 75 to 95 % of the elements' vertices are drawn from the card. The indices still go every frame.
- The front buffer cannot be read with SDL_GPU. The engine draws into a texture of its own, which is copied to the window: fades and
  screenshots take that one.
- The operator 0, the layers with "texture alone", chrome, spot lights, CCW and render to texture were not seen. They have to be written after the source and tried with
  a made scene.
