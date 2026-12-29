# What the level files hold

Basis of the module loaders (decision 9 in `PLAN.md`). Found by a walk from the engine's roots (`PLD_fn_vLoadFix`, `PLD_fn_vLoadLevel`) along the
typed pointers. It reaches every pointer of the `.ptr` tables: Rayman M 1,129,885 in 30 levels, 14,123 in the three fixed areas, 208 in the 16 family
files. Rayman Arena: every pointer of its 30 levels and fixed areas too, with two changes only, the 3D data and the geometric object of `ARENA.md`.
No other structure with pointers has another layout there.

A file is an image of memory: numbers, then the structures one after another. A structure without pointers is the same on a 64-bit system and only
needs its bytes turned on a big-endian one.

## Structures by module

| module | structures with pointers |
|---|---|
| `HIE`, `PO`, `IPO`, `PCS` | super object, physical object, its instance, physical collision set |
| `GEO` | geometric object; elements: triangles, sprites, spheres, aligned boxes, deformation (type 13); sprite; visual set |
| `COL` | collide object; elements: triangles, spheres, aligned boxes; octree and its nodes |
| `GMT`, `GLI`, `ISI` | game material, visual material, animated texture node, texture, light, light list of an instance |
| `SCT`, `WP` | sector and its seven kinds of lists; graph, node, arc, way point |
| `GAM` | engine object and its twelve parts, families, states, transitions, tables of objects, animations and events, zones, always objects, types, cameras |
| `MEC`, `CINE` | dynamics, manager of the cutscenes |
| `AI` | mind, model, intelligence, behaviours, trees, nodes, macros, variables (`tdstDsgVar`, `tdstDsgMem`), table of actions |
| `SAI`, `IPT`, `FON`, `VID` | list of saved values, entry actions, languages and texts, names of the videos |

By number the script nodes are the most (2.5 million in all levels), then vectors, table elements of families and octree nodes.

## What the declarations do not say

| where | what it is |
|---|---|
| super object, linked object | by the type: 2 engine object, 4 sector, 0x20 and 0x40 instance of a physical object; 1 (the worlds) and 0 have none |
| super object, bounding volumes | visual: `GEO_tdstBoundingSphere`; collision: `COL_tdstBoundingSphere` |
| `tdstIntelligence.ulNoComportInit`, `tdstScriptAI.ulNoComportInitDefault` | not numbers, as the name says: pointers to a behaviour (`tdstComport`) |
| geometric object, `d_dfVertexTransparency` | eight pointers to lists of `float`, one value for each point |
| triangles of `COL`, `d_stListOfFacesEdges` | as many entries as edges, though the game reads one for each face (`BUGS.md`) |
| indexed sphere of `GEO`, `hMaterial` | declared as a game material, a visual one in the files: only the picture of a light has such spheres |
| instance: `hReceivedLightIntensity`, `a_hRadiosity`; visual set: `d_hRLI` | `ISI_tdstISI`; a list of pointers to it |
| super object of an actor, `hLocalMatrix` | leads to `stGLIObjectMatrix` inside its 3D data; all others have a matrix of their own |
| `tdstDynam.p_stDynamics` | 0x14C, 0x1D4 or 0x328 bytes, by the size flags in `ulEndFlags` |
| `tdstState.h_LinkedMechanicsIdCard` | by its first number: 0 the card of the camera (0x10 bytes: linear speed, angular speed, speeding up), 1 the base card |
| family in the fixed area, `hFatherDyn` | a list in the fixed area to which nothing else leads, not the one of the level |
| table element, `h_Target` | by its type: 0 and 4 physical object, 5 event |
| light of an actor: `p_stVisuLight`, `hLightInSector` | geometric object, node of the sector's list of lights |
| script node, value | pointer by the type: 14 entry action, 20 text, 21 lips table, 22 family, 23 actor, 24 state, 25 super object, 27 way point, 29 behaviour, 32 table of objects, 33 game material, 34 visual material, 35 particle generator, 37 model, 38 light, 40 graph, 41 macro |
| script variables | at the offsets of the model's list, by their type; an actor is a pointer to its super object, not to the engine object. A list is two numbers and a pointer to its table (`tdstList`); in the files every list is empty, and all actors of a model have the same table. Outside its variables a memory is 0 |
| `tdstIntelligence.p_p_stScriptAI`, `tdstDsgMem.p_p_stDsgVar` | lead to the pointers inside the actor's model (`AI_tdstAIModel`), not to pointers of their own |
| list of always active characters | besides the one in the head of the level a second one to which only its elements lead |
| script tree | nodes until depth 0 |
| key word of an entry action | the value may be a pointer to an entry action |
| `GLI_g_d_vUnknown61529C`, `GLI_g_d_vUnknown6152A4` | lists of geometric objects and of their `ISI_tdstISI` |
| `DAT_007C8FE0`, list of tagged faces, card of a state's mechanics, sound event table | pointers to plain data |

Places that a loader must treat apart:

- **Saved values** (`SAI_tdstListEntry`): `p_vDataPointer` points into the middle of another structure. It is a fixed set of fields, the same in both
  editions: of lights, `tdstMSLight`, `tdstMSSound`, `tdstMSUnk2C`, `tdstCollSet`, `tdstStandardGame`, the main character's node and matrices; never a
  script variable. Their loaders name them (`MNC_fn_vLoadPlace`).
- **Sound events**: numbers in the file, turned into pointers when the banks are loaded. The sound event table names their places as offsets in the
  image: exactly the events in tables of type 0, the script nodes and variables of the type sound event and the elements of such arrays. The loaders
  know them (`SND_g_stLoadBlockEvent`), the table is not needed.
- **Banks of the animations**: 13 lists; `tdstStackInfos.ulStackPos` is the number of elements, `ulMaxPos` only says that the list is there. The list
  of events may lead into other data; nothing reads it.
- `hLastCollidedGoThroughMaterial` holds 0xCDCDCDCD (memory never set) and some `hCollideMaterial` -1: no addresses.
- Levels point into the fixed area; the fixed area points into a level only through the links behind the level's `.ptr` table.
- Bounding volumes of a super object: with flag 0x10 a box, two corners (6 numbers), else a sphere, radius and centre (4).
- An always object has room behind its own mind for the mind of any model, with states, action tables, variables and their start values:
  the clone is built there in one piece. The files hold it, the port makes it when the level is loaded (`fn_vAllocMindForAlways`).
