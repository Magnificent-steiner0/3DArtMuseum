# Room and Corridor Builder System

## Overview

The Art Museum now includes a powerful modular system for creating rooms, corridors, and doorways. This guide explains how to use these functions to expand your gallery.

---

## ??? System Components

### 1. **createRoom()** - Build Complete Rooms

Creates a rectangular room with floor, ceiling, and optional walls.

```cpp
void createRoom(Scene& scene, Mesh& cubeMesh, Mesh& planeMesh,
    Material& floorMat, Material& ceilingMat, Material& wallMat,
    glm::vec3 center, float width, float depth, float height,
    int wallFlags = WALL_ALL)
```

**Parameters:**
- `scene` - The scene to add room to
- `cubeMesh` - Mesh for walls (cube geometry)
- `planeMesh` - Mesh for floor/ceiling (plane geometry)
- `floorMat`, `ceilingMat`, `wallMat` - Materials for each surface
- `center` - Room center position (X, Y, Z)
- `width` - Room width (X-axis)
- `depth` - Room depth (Z-axis)
- `height` - Room height (Y-axis)
- `wallFlags` - Which walls to create (optional, default: all walls)

**Wall Flags:**
```cpp
WALL_NONE   // No walls
WALL_NORTH  // Back wall (-Z)
WALL_SOUTH  // Front wall (+Z)
WALL_EAST   // Right wall (+X)
WALL_WEST   // Left wall (-X)
WALL_ALL    // All four walls
```

Combine flags with `|`:
```cpp
WALL_NORTH | WALL_SOUTH  // Only north and south walls
WALL_EAST | WALL_WEST    // Only east and west walls
```

### 2. **createCorridor()** - Connect Rooms

Creates a corridor between two points.

```cpp
void createCorridor(Scene& scene, Mesh& cubeMesh, Mesh& planeMesh,
    Material& floorMat, Material& ceilingMat, Material& wallMat,
    glm::vec3 start, glm::vec3 end, float width, float height)
```

**Parameters:**
- `start` - Starting position (X, Y, Z)
- `end` - Ending position (X, Y, Z)
- `width` - Corridor width
- `height` - Corridor height

**Notes:**
- Automatically calculates rotation to connect start and end points
- Creates floor, ceiling, and both side walls
- Y-coordinate should be 0.0f for both start and end

### 3. **createDoorway()** - Add Door Openings

Creates a doorway by building wall segments around an opening.

```cpp
void createDoorway(Scene& scene, Mesh& cubeMesh, Material& wallMat,
    glm::vec3 wallCenter, float wallWidth, float wallHeight, float wallThickness,
    float doorWidth, float doorHeight, bool isHorizontal)
```

**Parameters:**
- `wallCenter` - Center position of the wall
- `wallWidth` - Total width/depth of the wall
- `wallHeight` - Height of the wall
- `wallThickness` - Thickness of the wall (usually 0.2f)
- `doorWidth` - Width of the door opening
- `doorHeight` - Height of the door opening
- `isHorizontal` - `true` for walls along X-axis, `false` for walls along Z-axis

---

## ?? Current Gallery Layout

### **Main Central Hall**
- **Size**: 40x40 units (very large)
- **Height**: 8 units
- **Position**: Center at (0, 0, 0)
- **Walls**: All four walls
- **Objects**: 
  - 4 pedestals in corners
  - 1 bench in center
  - 1 blue cube (upper left)
  - 1 red sphere (upper right)

### **Corridor**
- **Connects**: Main hall to side gallery
- **Start**: (20, 0, 0) - Right side of main hall
- **End**: (35, 0, 0)
- **Width**: 5 units
- **Height**: 8 units

### **Side Gallery**
- **Size**: 20x20 units (smaller)
- **Height**: 8 units
- **Position**: Center at (45, 0, 0)
- **Walls**: All four walls

### **Doorways**
- Two doorways at corridor connection points
- **Size**: 4 units wide x 6 units tall

---

## ?? Example Usage

### Example 1: Create a Small Exhibition Room

```cpp
// Create a small room on the left side of main hall
createRoom(scene, cubeMesh, planeMesh, 
    floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(-30.0f, 0.0f, 0.0f),  // Position
    15.0f, 15.0f, 8.0f,              // Size (15x15x8)
    WALL_ALL);                       // All walls
```

### Example 2: Connect with a Corridor

```cpp
// Create corridor from main hall to new room
createCorridor(scene, cubeMesh, planeMesh, 
    floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(-20.0f, 0.0f, 0.0f),  // Start at main hall edge
    glm::vec3(-22.5f, 0.0f, 0.0f),  // End at new room edge
    4.0f, 8.0f);                     // 4 units wide, 8 units tall
```

### Example 3: Add Doorways

```cpp
// Doorway on the west wall of main hall
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(-20.0f, 4.0f, 0.0f),  // Wall center position
    0.2f, 8.0f, 0.2f,                // Wall dimensions
    4.0f, 6.0f,                      // Door size (4 wide, 6 tall)
    false);                          // Not horizontal (vertical wall)

// Doorway on the east wall of new room
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(-22.5f, 4.0f, 0.0f),  // Wall center position
    0.2f, 8.0f, 0.2f,                // Wall dimensions
    4.0f, 6.0f,                      // Door size
    false);                          // Not horizontal
```

### Example 4: Create a Room with Opening

```cpp
// Create room without east wall (open to another space)
createRoom(scene, cubeMesh, planeMesh,
    floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(0.0f, 0.0f, -30.0f),
    20.0f, 20.0f, 8.0f,
    WALL_NORTH | WALL_SOUTH | WALL_WEST);  // No east wall
```

### Example 5: Create an L-Shaped Gallery

```cpp
// First room (horizontal section)
createRoom(scene, cubeMesh, planeMesh, 
    floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(0.0f, 0.0f, 0.0f), 
    30.0f, 15.0f, 8.0f, 
    WALL_NORTH | WALL_SOUTH | WALL_WEST);  // Open on east

// Second room (vertical section)
createRoom(scene, cubeMesh, planeMesh, 
    floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(15.0f, 0.0f, 20.0f), 
    15.0f, 30.0f, 8.0f, 
    WALL_SOUTH | WALL_EAST | WALL_WEST);   // Open on north

// They connect at the corner!
```

---

## ??? Coordinate System Reference

```
                    -Z (North)
                       ?
                       |
    -X (West) ?--------+-------? +X (East)
                       |
                       ?
                    +Z (South)
```

**Height (Y-axis):**
- Floor level: Y = 0.0
- Eye level: Y = 2.0
- Standard ceiling: Y = 6.0-8.0

---

## ?? Design Tips

### Room Sizing Guidelines

**Small Room (Intimate Space):**
- 10x10 to 15x15 units
- Good for: Small exhibits, private collections

**Medium Room (Standard Gallery):**
- 20x20 to 25x25 units
- Good for: Regular exhibitions, art displays

**Large Room (Grand Hall):**
- 30x30 to 50x50 units
- Good for: Central atriums, sculpture gardens

**Corridor Width:**
- Narrow: 3-4 units
- Standard: 5-6 units
- Wide: 7-8 units

### Ceiling Heights

**Standard Gallery:** 6-8 units
**Grand Hall:** 8-12 units
**Intimate Room:** 5-6 units

### Doorway Dimensions

**Standard Door:**
- Width: 3-4 units
- Height: 5-6 units

**Wide Opening:**
- Width: 5-8 units
- Height: 6-7 units

**Archway:**
- Width: 6-10 units
- Height: 7-8 units

---

## ?? Common Patterns

### Pattern 1: Linear Gallery (Multiple Rooms in a Row)

```cpp
// Room 1
createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(0.0f, 0.0f, 0.0f), 20.0f, 20.0f, 8.0f, WALL_ALL);

// Corridor 1
createCorridor(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(10.0f, 0.0f, 0.0f), glm::vec3(20.0f, 0.0f, 0.0f), 5.0f, 8.0f);

// Room 2
createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(30.0f, 0.0f, 0.0f), 20.0f, 20.0f, 8.0f, WALL_ALL);

// Add doorways at connection points
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(10.0f, 4.0f, 0.0f), 0.2f, 8.0f, 0.2f, 4.0f, 6.0f, false);
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(20.0f, 4.0f, 0.0f), 0.2f, 8.0f, 0.2f, 4.0f, 6.0f, false);
```

### Pattern 2: Central Hub with Side Rooms

```cpp
// Central hub
createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(0.0f, 0.0f, 0.0f), 30.0f, 30.0f, 10.0f, WALL_NONE);

// North room
createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(0.0f, 0.0f, -30.0f), 20.0f, 20.0f, 8.0f, 
    WALL_NORTH | WALL_EAST | WALL_WEST);

// South room
createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(0.0f, 0.0f, 30.0f), 20.0f, 20.0f, 8.0f, 
    WALL_SOUTH | WALL_EAST | WALL_WEST);

// East room
createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(30.0f, 0.0f, 0.0f), 20.0f, 20.0f, 8.0f, 
    WALL_NORTH | WALL_SOUTH | WALL_EAST);

// West room
createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(-30.0f, 0.0f, 0.0f), 20.0f, 20.0f, 8.0f, 
    WALL_NORTH | WALL_SOUTH | WALL_WEST);
```

### Pattern 3: Winding Corridor Gallery

```cpp
// Start room
createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(0.0f, 0.0f, 0.0f), 15.0f, 15.0f, 8.0f, WALL_ALL);

// Corridor segment 1 (going east)
createCorridor(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(7.5f, 0.0f, 0.0f), glm::vec3(20.0f, 0.0f, 0.0f), 4.0f, 8.0f);

// Corridor segment 2 (turning north)
createCorridor(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(20.0f, 0.0f, 0.0f), glm::vec3(20.0f, 0.0f, -15.0f), 4.0f, 8.0f);

// End room
createRoom(scene, cubeMesh, planeMesh, floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(20.0f, 0.0f, -25.0f), 15.0f, 15.0f, 8.0f, WALL_ALL);

// Add doorways
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(7.5f, 4.0f, 0.0f), 0.2f, 8.0f, 0.2f, 3.5f, 6.0f, false);
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(20.0f, 4.0f, -17.5f), 8.0f, 0.2f, 0.2f, 3.5f, 6.0f, true);
```

---

## ?? Quick Reference

### Creating a Basic Room
```cpp
createRoom(scene, cubeMesh, planeMesh, 
    floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(x, 0, z), width, depth, height, WALL_ALL);
```

### Creating a Corridor
```cpp
createCorridor(scene, cubeMesh, planeMesh, 
    floorMaterial, ceilingMaterial, wallMaterial,
    glm::vec3(startX, 0, startZ), glm::vec3(endX, 0, endZ), 
    width, height);
```

### Creating a Doorway (Vertical Wall)
```cpp
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(wallX, height/2, wallZ), 0.2f, height, 0.2f,
    doorWidth, doorHeight, false);
```

### Creating a Doorway (Horizontal Wall)
```cpp
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(wallX, height/2, wallZ), wallWidth, height, 0.2f,
    doorWidth, doorHeight, true);
```

---

## ?? Next Steps

Now you can:
1. ? Expand the gallery with multiple rooms
2. ? Connect rooms with corridors
3. ? Add doorways at connection points
4. ? Create complex layouts (T-shaped, L-shaped, grid)
5. ? Design themed galleries for different art types

**Pro Tip:** Sketch your gallery layout on paper first, marking positions and dimensions before coding!

---

## ?? Current Implementation Summary

Your gallery now has:
- **1 Large Central Hall** (40x40 units)
- **1 Corridor** (15 units long, 5 units wide)
- **1 Side Gallery** (20x20 units)
- **2 Doorways** connecting the spaces
- **Expandable architecture** ready for more rooms!

Happy building! ????
