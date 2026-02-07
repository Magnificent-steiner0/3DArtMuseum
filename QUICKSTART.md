# Quick Start Guide

## Getting Started in 5 Minutes

### 1. Build and Run
1. Open `ArtMuseum.sln` in Visual Studio
2. Press `F5` to build and run
3. The gallery window will open

### 2. Navigation
- **Move**: W/A/S/D keys
- **Look**: Move mouse
- **Zoom**: Scroll wheel
- **Shading**: Press 1 (Phong) or 2 (Gouraud)
- **Exit**: ESC key

### 3. What You'll See
- A 20x20 unit gallery room
- Walls on three sides (open entrance)
- Gray floor and ceiling
- A wooden bench in the center
- Two pedestals near the back wall
- A blue cube and red sphere as sample objects
- One central ceiling light

### 4. Try This
1. **Walk forward** (W key) to enter the gallery
2. **Turn around** (move mouse) to look at different objects
3. **Press 1** to see smooth Phong shading
4. **Press 2** to see faster Gouraud shading
5. **Look at the sphere** - notice the difference in lighting between shading models
6. **Walk around** the objects to see how lighting changes

### 5. Understanding the Shading
- **Phong** (key 1): Calculates lighting per pixel - smoother, more realistic
- **Gouraud** (key 2): Calculates lighting per vertex - faster, less detailed
- Compare on the **sphere** for the most visible difference

## Adding Your First Object

Open `src/main.cpp` and add before the main loop:

```cpp
// Create a new display object
Material newMaterial(
    glm::vec3(0.2f, 0.5f, 0.2f),  // Green
    glm::vec3(0.3f, 0.8f, 0.3f),
    glm::vec3(1.0f, 1.0f, 1.0f),
    32.0f
);
Transform newTransform(
    glm::vec3(0.0f, 1.0f, 0.0f),  // Center of room
    glm::vec3(0.0f, 0.0f, 0.0f),
    glm::vec3(1.0f, 1.0f, 1.0f)
);
auto newObject = std::make_shared<Entity>(&sphereMesh, newMaterial, newTransform);
scene.addEntity(newObject);
```

Rebuild (F5) and you'll see a green sphere in the center!

## Next Steps

### Want to Build a Corridor?
See the examples in `DEVELOPER_GUIDE.md`

### Want to Change Colors?
Edit the Material values (RGB, each 0.0-1.0)

### Want More Lights?
Duplicate the PointLight creation code with different positions

### Want to Learn More?
- Read `README.md` for full documentation
- Check `DEVELOPER_GUIDE.md` for detailed examples
- Review `PROJECT_STATUS.md` for what's implemented

## Troubleshooting

**Black screen?**
- Check that shaders/ folder is in the same directory as the .exe
- Make sure you have OpenGL 3.3+ support

**Can't move?**
- Click inside the window to capture mouse
- Check that GLFW is properly linked

**Objects not visible?**
- They might be behind you - turn around!
- Check the position values in the Transform

## Project Structure at a Glance

```
ArtMuseum/
??? src/
?   ??? main.cpp          ? Start here
?   ??? core/             ? Camera, Input, Shaders
?   ??? render/           ? Geometry, Materials, Lights
?   ??? scene/            ? Entities, Transforms, Scene
??? shaders/
?   ??? phong/            ? Smooth lighting
?   ??? gouraud/          ? Fast lighting
??? README.md             ? Full documentation
??? DEVELOPER_GUIDE.md    ? Code examples
??? PROJECT_STATUS.md     ? What's complete

```

## Have Fun!

You now have a complete, working 3D gallery. Experiment, break things, learn, and build something amazing!

The architecture is designed to be extended - all systems are modular and well-documented.

**Happy Coding! ??**
