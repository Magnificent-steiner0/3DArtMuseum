# 3D Art Gallery Museum - OpenGL Project

A comprehensive 3D virtual art gallery built with modern OpenGL 3.3 Core Profile, featuring first-person camera navigation, Phong and Gouraud shading models, and a modular architecture.

## Project Overview

This project implements a walkable 3D indoor gallery environment where users can freely explore using FPS-style controls. The application demonstrates modern OpenGL rendering techniques with clean separation of concerns and scalable architecture.

## Features

### Current Implementation
- **FPS Camera System**: First-person navigation with mouse look and WASD movement
- **Dual Shading Models**: 
  - Phong Shading (per-fragment lighting)
  - Gouraud Shading (per-vertex lighting)
  - Runtime toggle between modes (Press 1 or 2)
- **Gallery Structure**:
  - Floor and ceiling using plane geometry
  - Walls using scaled cube geometry
  - Modular object placement system
- **Lighting System**:
  - Ambient lighting for global illumination
  - Point light source with attenuation
  - Material properties (ambient, diffuse, specular, shininess)
- **Geometric Primitives**:
  - Procedural cube generation
  - Procedural plane generation
  - Procedural sphere generation (with indices)
- **Gallery Objects**:
  - Museum benches
  - Display pedestals
  - Sample geometric objects

### Future Enhancements (Not Yet Implemented)
- Textures for walls and floor
- Framed paintings on walls
- Animations
- Spotlights
- Collision detection
- UI text overlays

## Technology Stack

- **OpenGL 3.3 Core Profile** - Modern graphics pipeline
- **GLFW** - Window creation and input handling
- **GLAD** - OpenGL function loading
- **GLM** - Mathematics library (vectors, matrices, transformations)
- **C++14** - Programming language

## Project Structure

```
ArtMuseum/
?
??? src/
?   ??? main.cpp                    # Application entry point
?   ?
?   ??? core/                       # Core systems
?   ?   ??? shader.h                # Shader compilation and management
?   ?   ??? camera.h                # FPS camera implementation
?   ?   ??? input.h                 # Input handling system
?   ?   ??? time.h                  # Delta time management
?   ?
?   ??? render/                     # Rendering systems
?   ?   ??? mesh.h                  # Mesh data and VAO management
?   ?   ??? geometry.h              # Procedural geometry generation
?   ?   ??? material.h              # Material properties
?   ?   ??? pointLight.h            # Point light implementation
?   ?
?   ??? scene/                      # Scene management
?       ??? transform.h             # Position, rotation, scale
?       ??? entity.h                # Renderable game object
?       ??? scene.h                 # Scene graph and rendering
?
??? shaders/
?   ??? unlit/                      # Basic unlit shaders
?   ?   ??? vertexShader.vs
?   ?   ??? fragmentShader.fs
?   ?
?   ??? phong/                      # Phong shading pipeline
?   ?   ??? vertexShaderForPhongShading.vs
?   ?   ??? fragmentShaderForPhongShading.fs
?   ?
?   ??? gouraud/                    # Gouraud shading pipeline
?       ??? vertexShaderForGouraudShading.vs
?       ??? fragmentShaderForGouraudShading.fs
?
??? ArtMuseum.sln                   # Visual Studio solution
```

## Controls

| Input | Action |
|-------|--------|
| **W** | Move forward |
| **S** | Move backward |
| **A** | Move left |
| **D** | Move right |
| **Mouse** | Look around |
| **Scroll Wheel** | Zoom (adjust FOV) |
| **1** | Switch to Phong Shading |
| **2** | Switch to Gouraud Shading |
| **ESC** | Exit application |

## Architecture Design

### Core Components

#### 1. **Shader System** (`src/core/shader.h`)
- Loads, compiles, and links vertex and fragment shaders
- Provides uniform variable setting methods
- Error checking for compilation and linking

#### 2. **Camera System** (`src/core/camera.h`)
- Implements FPS-style camera
- Euler angle-based orientation (yaw, pitch)
- View matrix calculation using lookAt
- Perspective projection support

#### 3. **Input System** (`src/core/input.h`)
- Centralizes keyboard and mouse input handling
- Static callbacks for GLFW integration
- Delta time-based smooth movement

#### 4. **Time Management** (`src/core/time.h`)
- Tracks delta time between frames
- Ensures frame-rate independent movement

### Rendering Components

#### 5. **Mesh System** (`src/render/mesh.h`)
- Manages VAO, VBO, and EBO
- Supports both indexed and non-indexed rendering
- Vertex format: Position (vec3) + Normal (vec3)

#### 6. **Geometry Generator** (`src/render/geometry.h`)
- Procedural cube generation with correct normals
- Procedural plane generation
- Procedural sphere generation with configurable subdivisions
- All geometry includes vertex positions and normals

#### 7. **Material System** (`src/render/material.h`)
- Encapsulates material properties:
  - Ambient color
  - Diffuse color
  - Specular color
  - Shininess factor
- Sets material uniforms in shaders

#### 8. **Lighting System** (`src/render/pointLight.h`)
- Point light implementation
- Configurable ambient, diffuse, and specular components
- Attenuation factors (constant, linear, quadratic)
- Runtime light control (on/off, component toggle)

### Scene Management

#### 9. **Transform Component** (`src/scene/transform.h`)
- Position, rotation, and scale
- Model matrix calculation
- Euler angle rotations

#### 10. **Entity System** (`src/scene/entity.h`)
- Combines mesh, material, and transform
- Represents a single renderable object
- Encapsulates rendering logic

#### 11. **Scene Graph** (`src/scene/scene.h`)
- Manages collections of entities
- Stores camera and light references
- Centralizes rendering loop
- Sets global uniforms (view, projection, lights)

## Shading Models

### Phong Shading
- **Vertex Shader**: Transforms vertices and normals to world space
- **Fragment Shader**: Performs lighting calculations per pixel
- **Result**: Smooth, high-quality lighting with accurate specular highlights

### Gouraud Shading
- **Vertex Shader**: Performs lighting calculations per vertex
- **Fragment Shader**: Interpolates vertex colors
- **Result**: Faster performance, but less accurate lighting (visible on low-poly models)

### Lighting Equation
Both shaders implement the Phong reflection model:

```
Final Color = Ambient + Diffuse + Specular

Ambient  = Ka * La
Diffuse  = Kd * Ld * max(N · L, 0)
Specular = Ks * Ls * max(V · R, 0)^shininess

Where:
- Ka, Kd, Ks = Material ambient, diffuse, specular
- La, Ld, Ls = Light ambient, diffuse, specular
- N = Surface normal
- L = Light direction
- V = View direction
- R = Reflection vector
```

## Building the Project

### Prerequisites
1. Visual Studio 2022 (or compatible)
2. OpenGL 3.3+ compatible graphics card
3. GLFW library
4. GLAD library
5. GLM library

### Build Instructions
1. Open `ArtMuseum.sln` in Visual Studio
2. Ensure all dependencies are properly linked
3. Build the solution (F7)
4. Run the project (F5)

### Dependency Configuration
Make sure your project settings include:
- **Include Directories**: Paths to GLFW, GLAD, and GLM headers
- **Library Directories**: Path to GLFW library
- **Linker Input**: `glfw3.lib`, `opengl32.lib`

## Code Conventions

- **Header-only architecture**: All classes are header-only for simplicity
- **Modern C++**: Uses C++14 features (auto, smart pointers, etc.)
- **OpenGL Core Profile**: No deprecated fixed-function pipeline
- **Const correctness**: Methods marked const where applicable
- **Smart pointers**: Entities stored as `std::shared_ptr`

## Extending the Project

### Adding New Geometry
```cpp
// In src/render/geometry.h
static std::vector<float> createCustomShape() {
    // Generate vertices with position + normal (6 floats per vertex)
    std::vector<float> vertices;
    // ... add vertex data
    return vertices;
}
```

### Adding New Entities
```cpp
// Create mesh
Mesh customMesh;
customMesh.setupMesh(Geometry::createCustomShape());

// Create material
Material customMaterial(ambient, diffuse, specular, shininess);

// Create transform
Transform customTransform(position, rotation, scale);

// Create and add entity
auto entity = std::make_shared<Entity>(&customMesh, customMaterial, customTransform);
scene.addEntity(entity);
```

### Creating Custom Shaders
1. Create new shader files in `shaders/` directory
2. Load shader in main.cpp:
```cpp
Shader customShader("path/to/vertex.vs", "path/to/fragment.fs");
```
3. Use uniform names compatible with existing Material and PointLight systems

## Performance Considerations

- **Mesh Reuse**: Multiple entities share the same mesh (instancing pattern)
- **Static Geometry**: All geometry is uploaded once to GPU
- **Minimal State Changes**: Shader switching only on user input
- **Efficient Vertex Format**: Interleaved position and normal data

## Known Limitations

- No frustum culling (all objects always rendered)
- No texture support yet
- Single point light only
- No shadow mapping
- Camera can move through walls (no collision detection)

## Future Development Roadmap

1. **Phase 2**: Texture mapping and image loading
2. **Phase 3**: Multiple light sources and spotlight implementation
3. **Phase 4**: Painting system with frames
4. **Phase 5**: Animations and interactive elements
5. **Phase 6**: Collision detection and physics
6. **Phase 7**: UI overlays and information panels

## License

This is an academic project for educational purposes.

## Authors

Developed as part of a Computer Graphics course demonstrating:
- Modern OpenGL rendering techniques
- Software architecture best practices
- Real-time 3D graphics programming
- Lighting and shading models

## Acknowledgments

- Camera system based on LearnOpenGL tutorials
- Sphere generation algorithm based on standard UV-sphere technique
- Phong/Gouraud shading models based on classical computer graphics theory
