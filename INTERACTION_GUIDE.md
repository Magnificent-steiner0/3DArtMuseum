# Interactive Objects & Door System Guide

## Overview

The Art Museum now has a complete interaction system that allows you to interact with objects (like doors) when facing them. Press **E** to interact with the object directly in front of you.

---

## ?? How It Works

### Interaction System Components

#### 1. **Interactable Class** (`src/scene/interactable.h`)

Every interactive object in the scene is wrapped in an `Interactable` that tracks:
- The entity (visual representation)
- Position in the world
- Name (for identification)
- State (open/closed for doors)
- Interaction behavior

#### 2. **Detection System**

When you press **E**, the system:
1. Checks all interactable objects
2. Filters by distance (within 5 units)
3. Checks if object is in front of camera (using dot product)
4. Interacts with the closest matching object

#### 3. **Door Functionality**

Doors automatically:
- Rotate 90° when opened
- Rotate back to 0° when closed
- Toggle between states on each press of **E**

---

## ?? Current Setup

### Central Hall ? Corridor
- **No door** (open passage)
- Free movement between spaces

### Corridor ? Side Gallery
- **Has door** at position (32, 2.5, 0)
- Press **E** when facing it to open/close
- Door rotates on Y-axis

---

## ?? Adding New Interactive Objects

### Example 1: Add a Simple Door

```cpp
// After creating the doorway opening
auto door1 = createDoor(scene, cubeMesh, doorMaterial,
    glm::vec3(x, height/2, z),  // Door position
    3.6f,                        // Width
    5.0f,                        // Height
    0.15f,                       // Thickness
    true);                       // isVertical (true for doors along Z-axis)

// Make it interactable
interactables.push_back(Interactable(door1, glm::vec3(x, height/2, z), "Room Name Door"));
interactables.back().setDoorProperties(90.0f, 0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
```

### Example 2: Add a Door with Custom Behavior

```cpp
auto customDoor = createDoor(scene, cubeMesh, doorMaterial,
    glm::vec3(10.0f, 2.5f, -15.0f), 3.6f, 5.0f, 0.15f, false);

interactables.push_back(Interactable(customDoor, glm::vec3(10.0f, 2.5f, -15.0f), "Secret Room"));

// Custom interaction (instead of default door toggle)
interactables.back().onInteract = []() {
    std::cout << "You found a secret!" << std::endl;
    // Add your custom logic here
};
```

### Example 3: Add Other Interactive Objects

```cpp
// Interactive pedestal
auto specialPedestal = std::make_shared<Entity>(&cubeMesh, pedestalMaterial, transform);
scene.addEntity(specialPedestal);

interactables.push_back(Interactable(specialPedestal, position, "Ancient Artifact"));
interactables.back().onInteract = []() {
    std::cout << "You examined the ancient artifact..." << std::endl;
    // Display information, play sound, etc.
};
```

---

## ?? Door Positioning Guide

### For Vertical Walls (North/South)

Doors along X-axis (perpendicular to Z-axis):
```cpp
// Wall at Z = -15
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(centerX, 3.0f, -15.0f),  // Wall center
    wallWidth, 6.0f, 0.2f,              // Wall dimensions
    4.0f, 5.0f,                         // Door opening size
    true);                               // Horizontal wall

// Door entity (slightly offset from wall)
auto door = createDoor(scene, cubeMesh, doorMaterial,
    glm::vec3(centerX, 2.5f, -14.9f),  // Slightly in front of wall
    3.6f, 5.0f, 0.15f,                  // Door dimensions
    false);                              // Door along X-axis (not vertical)
```

### For Horizontal Walls (East/West)

Doors along Z-axis (perpendicular to X-axis):
```cpp
// Wall at X = 20
createDoorway(scene, cubeMesh, wallMaterial,
    glm::vec3(20.0f, 3.0f, centerZ),   // Wall center
    0.2f, 6.0f, wallDepth,              // Wall dimensions
    4.0f, 5.0f,                         // Door opening size
    false);                              // Vertical wall

// Door entity
auto door = createDoor(scene, cubeMesh, doorMaterial,
    glm::vec3(19.9f, 2.5f, centerZ),   // Slightly in front of wall
    3.6f, 5.0f, 0.15f,                  // Door dimensions
    true);                               // Door along Z-axis (vertical)
```

---

## ?? Detection Parameters

### Distance Check
```cpp
bool isInRange(const glm::vec3& cameraPos, float maxDistance = 5.0f)
```
- **Default**: 5 units
- **Adjustable**: Change in function call
- Objects beyond this distance won't be detected

### Direction Check
```cpp
bool isInFront(const glm::vec3& cameraPos, const glm::vec3& cameraFront, 
               float dotThreshold = 0.7f)
```
- **dotThreshold = 0.7f**: Object must be roughly in front (within ~45° cone)
- **dotThreshold = 0.9f**: More strict (narrower cone)
- **dotThreshold = 0.5f**: More lenient (wider cone)

---

## ??? Customizing Interactions

### Change Door Rotation

```cpp
// Default: Opens 90° on Y-axis
interactables.back().setDoorProperties(90.0f, 0.0f, glm::vec3(0.0f, 1.0f, 0.0f));

// Slide door (move along X-axis instead)
interactables.back().onInteract = [door]() {
    static bool open = false;
    open = !open;
    door->transform.position.x += open ? 2.0f : -2.0f;
};

// Double doors
auto leftDoor = createDoor(...);
auto rightDoor = createDoor(...);
interactables.push_back(Interactable(leftDoor, pos, "Double Door Left"));
interactables.back().setDoorProperties(-90.0f, 0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
interactables.push_back(Interactable(rightDoor, pos, "Double Door Right"));
interactables.back().setDoorProperties(90.0f, 0.0f, glm::vec3(0.0f, 1.0f, 0.0f));
```

### Add Sound Effects (Pseudocode)

```cpp
interactables.back().onInteract = [door]() {
    door->toggleDoor();
    if (door->isOpen)
        playSound("door_open.wav");
    else
        playSound("door_close.wav");
};
```

### Add Locked Doors

```cpp
struct LockedDoor : public Interactable {
    bool hasKey = false;
    
    void interact() override {
        if (hasKey) {
            toggleDoor();
            std::cout << "Door unlocked and opened!" << std::endl;
        } else {
            std::cout << "The door is locked. You need a key." << std::endl;
        }
    }
};
```

---

## ?? Current Gallery Layout

```
    Side Gallery (20x20)
    [Has Door] ? Press E to open/close
         |
      Corridor
    (12 units long)
         |
    [Open Passage] ? No door
         |
    Main Central Hall
    (40x30 units)
```

---

## ?? Controls Summary

| Key | Action |
|-----|--------|
| **E** | Interact with object in front of you |
| **W/A/S/D** | Move around |
| **Mouse** | Look around |
| **1/2** | Switch shading modes |

---

## ?? Debugging Interactions

### Check if Object is Detectable

Add this temporarily to see what's being detected:
```cpp
// In main loop
Interactable* target = findInteractableInFront(camera);
if (target) {
    std::cout << "Looking at: " << target->name 
              << " (Distance: " << glm::length(camera.Position - target->position) 
              << ")" << std::endl;
}
```

### Visualize Detection Range

Add a debug sphere at interactable positions:
```cpp
// During setup
for (auto& interactable : interactables) {
    // Create small debug sphere at interaction point
    auto debugSphere = std::make_shared<Entity>(&sphereMesh, debugMaterial,
        Transform(interactable.position, glm::vec3(0), glm::vec3(0.2f)));
    scene.addEntity(debugSphere);
}
```

---

## ?? Best Practices

### 1. **Consistent Naming**
Use descriptive names for interactables:
```cpp
"Main Entrance Door"
"Storage Room Door"
"Display Case A"
```

### 2. **Appropriate Interaction Distance**
- Doors: 5 units (default)
- Small objects (switches, buttons): 3 units
- Large objects (exhibits): 7 units

### 3. **Position Accuracy**
Place interactable position at the **actual center** of the object for accurate detection:
```cpp
// Door at (32, 2.5, 0) with height 5
// Position should be: (32, 2.5, 0) - center of door
// NOT: (32, 0, 0) or (32, 5, 0)
```

### 4. **Feedback**
Always provide feedback when interacting:
```cpp
std::cout << "Action performed: " << description << std::endl;
```

---

## ?? Future Enhancements

### Planned Features:
1. **Smooth Door Animation** (instead of instant rotation)
2. **Multiple Interaction Types** (examine, use, take)
3. **Key System** (locked doors require keys)
4. **UI Prompts** ("Press E to open door")
5. **Range Indicators** (highlight when in range)
6. **Sound Effects** (door creaks, lock clicks)

### Extension Ideas:
- **Elevator buttons**
- **Light switches**
- **Display cases** (open/close)
- **Moving platforms**
- **Rotating exhibits**
- **Interactive paintings** (zoom/information)

---

## ?? Code Files

### New Files Created:
- `src/scene/roomBuilder.h` - Room, corridor, and door creation functions
- `src/scene/interactable.h` - Interaction system

### Modified Files:
- `src/main.cpp` - Integrated interaction system, fixed object positions

### Key Functions:
- `findInteractableInFront()` - Finds object in front of camera
- `Interactable::interact()` - Performs interaction
- `Interactable::toggleDoor()` - Opens/closes doors
- `createDoor()` - Creates door entity

---

## ? Summary

? **Modular room builder** - Moved to separate file
? **40x30 central hall** - Correct dimensions
? **Fixed object positions** - No more floating
? **Door system** - Fully functional with rotation
? **Interaction detection** - Distance + direction based
? **Extensible architecture** - Easy to add new interactions

**You can now:**
- Walk up to doors and press E to open/close them
- Only interact with objects in front of you
- Add new interactive objects easily
- Customize interaction behaviors

Happy exploring! ????
