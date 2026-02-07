# Developer Quick Reference

## Adding Gallery Objects

### Example: Adding a Display Pedestal

```cpp
// 1. Choose or create geometry (reuse existing mesh if possible)
Mesh& pedestalMesh = cubeMesh;  // Reuse cube mesh

// 2. Define material properties
Material pedestalMaterial(
    glm::vec3(0.4f, 0.4f, 0.4f),  // Ambient (base color in shadow)
    glm::vec3(0.7f, 0.7f, 0.7f),  // Diffuse (main surface color)
    glm::vec3(0.5f, 0.5f, 0.5f),  // Specular (highlight color)
    32.0f                          // Shininess (1-128, higher = sharper highlights)
);

// 3. Define transform (position, rotation, scale)
Transform pedestalTransform(
    glm::vec3(-5.0f, 0.75f, -5.0f),  // Position (x, y, z)
    glm::vec3(0.0f, 0.0f, 0.0f),      // Rotation (degrees around x, y, z)
    glm::vec3(1.0f, 1.5f, 1.0f)       // Scale (x, y, z)
);

// 4. Create entity and add to scene
auto pedestal = std::make_shared<Entity>(&pedestalMesh, pedestalMaterial, pedestalTransform);
scene.addEntity(pedestal);
```

## Material Guidelines

### Stone/Concrete (Walls, Pedestals)
```cpp
Material stoneMaterial(
    glm::vec3(0.3f, 0.3f, 0.3f),  // Low ambient
    glm::vec3(0.6f, 0.6f, 0.6f),  // Medium diffuse
    glm::vec3(0.2f, 0.2f, 0.2f),  // Low specular
    16.0f                          // Low shininess
);
```

### Wood (Benches, Frames)
```cpp
Material woodMaterial(
    glm::vec3(0.3f, 0.2f, 0.1f),  // Warm brown ambient
    glm::vec3(0.6f, 0.4f, 0.2f),  // Warm brown diffuse
    glm::vec3(0.3f, 0.3f, 0.3f),  // Subtle specular
    16.0f                          // Low-medium shininess
);
```

### Metal (Sculptures, Frames)
```cpp
Material metalMaterial(
    glm::vec3(0.2f, 0.2f, 0.2f),  // Dark ambient
    glm::vec3(0.5f, 0.5f, 0.5f),  // Medium diffuse
    glm::vec3(1.0f, 1.0f, 1.0f),  // Bright specular
    64.0f                          // High shininess
);
```

### Marble (Floor, Pedestals)
```cpp
Material marbleMaterial(
    glm::vec3(0.3f, 0.3f, 0.3f),  // Light ambient
    glm::vec3(0.8f, 0.8f, 0.8f),  // Bright diffuse
    glm::vec3(0.6f, 0.6f, 0.6f),  // Medium-high specular
    32.0f                          // Medium-high shininess
);
```

## Gallery Layout Guide

### Coordinate System
- **X-axis**: Left (-) to Right (+)
- **Y-axis**: Down (-) to Up (+)
- **Z-axis**: Forward (-) to Backward (+)

### Current Gallery Dimensions
- **Floor**: 20x20 units, centered at (0, 0, 0)
- **Ceiling**: 6 units high
- **Walls**: 0.2 units thick
- **Back Wall**: X: -10 to +10, Z: -10
- **Left Wall**: Z: -10 to +10, X: -10
- **Right Wall**: Z: -10 to +10, X: +10

### Placement Guidelines
- Floor level: Y = 0.0
- Eye level (camera): Y = 2.0
- Ceiling: Y = 6.0
- Wall art height: Y = 2.0 - 3.0
- Pedestals: Y = 0.75 - 1.5 (height from floor)
- Keep 2-3 units clearance from walls for navigation

## Common Patterns

### Creating a Wall
```cpp
Transform wallTransform(
    glm::vec3(x, 3.0f, z),              // Center at half ceiling height
    glm::vec3(0.0f, rotation, 0.0f),   // Rotate around Y axis
    glm::vec3(width, 6.0f, 0.2f)       // Width x Full height x Thin
);
```

### Creating a Bench
```cpp
Transform benchTransform(
    glm::vec3(x, 0.5f, z),             // Low to ground
    glm::vec3(0.0f, rotation, 0.0f),   
    glm::vec3(3.0f, 0.5f, 1.0f)        // Long x Low x Deep
);
```

### Creating a Picture Frame
```cpp
Transform frameTransform(
    glm::vec3(x, 2.5f, wallZ + 0.15f), // Eye level, slightly off wall
    glm::vec3(0.0f, 0.0f, 0.0f),       
    glm::vec3(2.0f, 1.5f, 0.1f)        // Width x Height x Thin
);
```

## Lighting Tips

### Positioning Lights
- **Central ceiling**: glm::vec3(0.0f, 5.5f, 0.0f)
- **Spotlight on art**: Position at ceiling, aim at piece
- **Multiple lights**: Spread evenly, reduce intensity

### Light Intensity Guidelines
- **Ambient**: 0.1 - 0.3 (low ambient for drama)
- **Diffuse**: 0.6 - 1.0 (main light source)
- **Specular**: 0.8 - 1.0 (highlights)

### Creating Dramatic Lighting
```cpp
PointLight spotLight(
    x, 5.5f, z,                        // Position near ceiling
    0.05f, 0.05f, 0.05f,              // Very low ambient
    1.0f, 1.0f, 0.9f,                 // Warm white diffuse
    1.0f, 1.0f, 1.0f,                 // Bright specular
    1.0f, 0.09f, 0.032f, 0            // Attenuation
);
```

## Geometry Types

### Cube
- **Center**: Origin (0, 0, 0)
- **Size**: 1x1x1 (before scaling)
- **Faces**: 6, with correct normals
- **Use for**: Walls, pedestals, benches, frames

### Plane
- **Orientation**: Horizontal (facing up)
- **Center**: Origin with Y = 0
- **Size**: 1x1 (before scaling)
- **Use for**: Floor, ceiling, tabletops

### Sphere
- **Center**: Origin
- **Radius**: 0.5 (before scaling)
- **Subdivisions**: 36 sectors x 18 stacks (default)
- **Use for**: Decorative objects, sculptures

## Camera Settings

### Default Camera
```cpp
Camera camera(glm::vec3(0.0f, 2.0f, 10.0f));  // Start position
```

### Adjusting Camera
- **Movement Speed**: Change `SPEED` constant in camera.h (default: 2.5)
- **Mouse Sensitivity**: Change `SENSITIVITY` in camera.h (default: 0.1)
- **FOV**: Change `ZOOM` in camera.h (default: 45.0)

## Performance Tips

1. **Reuse Meshes**: Create geometry once, use multiple entities
2. **Batch Similar Objects**: Reduce state changes
3. **Limit Polygon Count**: Use lower sphere subdivisions if needed
4. **Optimize Materials**: Similar materials = potential for batching later

## Debugging Tips

### Visual Debugging
- Make materials bright colors temporarily
- Use different colors per object type
- Increase ambient light to see geometry clearly

### Common Issues
- **Objects not visible**: Check scale isn't 0, check position is in view
- **Lighting looks wrong**: Check normal vectors, check light position
- **Flickering**: Z-fighting, adjust object positions slightly
- **Objects black**: Check material properties, check light setup

## Shader Switching

Press `1` for Phong (smooth, accurate lighting)
Press `2` for Gouraud (faster, vertex-based lighting)

Compare the difference on curved surfaces (sphere) vs flat surfaces (cube).

## Building Gallery Rooms

### Basic Room Template
```cpp
// Floor
Transform floor(vec3(0, 0, 0), vec3(0), vec3(roomWidth, 1, roomDepth));

// Ceiling  
Transform ceiling(vec3(0, 6, 0), vec3(0), vec3(roomWidth, 1, roomDepth));

// Walls (adjust as needed)
Transform northWall(vec3(0, 3, -roomDepth/2), vec3(0), vec3(roomWidth, 6, 0.2));
Transform southWall(vec3(0, 3, roomDepth/2), vec3(0), vec3(roomWidth, 6, 0.2));
Transform eastWall(vec3(roomWidth/2, 3, 0), vec3(0), vec3(0.2, 6, roomDepth));
Transform westWall(vec3(-roomWidth/2, 3, 0), vec3(0), vec3(0.2, 6, roomDepth));
```

### Creating a Corridor
```cpp
// Long narrow room
float corridorLength = 30.0f;
float corridorWidth = 4.0f;

Transform corridorFloor(
    vec3(0, 0, 0), 
    vec3(0), 
    vec3(corridorWidth, 1, corridorLength)
);

// Add lighting every 8-10 units along corridor
```

## Next Steps

Ready to expand? Consider adding:
1. More rooms with doorways
2. Varied ceiling heights
3. Alcoves for special exhibits
4. Central atrium
5. Staircases or ramps
6. Different lighting in each room
7. Themed galleries (modern, classical, sculpture, etc.)
