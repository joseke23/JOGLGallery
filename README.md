A "JOGL" gallery project.
# Running
I do not have a mac so I cannot test mac.
## Linux
In the source directory
```
cmake -S . -B build
cmake --build build
./build/Robbie
```
or 
```
./run.sh
```
## Windows
```
cmake -S . -B build
cmake --build build
./build/Robbie.exe
```
or 
```
run.bat
```
# Usage
## Controls
`1`, `2` and `3` change the sun and skybox.
`p` to pause the robot, `o` to start it.
`z` to turn on disco mode, `x` to end it.
`up` and `down` to change spot intensity

WASD camera controls
`C` to zoom in
`Shift` to go down
`Space` to go up

## Points of Interest
- Skybox
- Moving clouds
- Randomly generated foliage
- Dog in the hills
- Procedurally generated wood
- Eyes look at objects
## Video
https://youtu.be/56Tta409z7M
# Implementation details
The implementation is split into basics, scenegraph and resources.

Resources represent what must be loaded on the GPU. These are managed by the `ResourceManager` class which handles generation and all filesystem operations for loading. Each individual resource type handles it's lifespan on the GPU along with how to use it. The functions to use the resources are protected and accessible through the friended Renderer.

Basics include everything needed to render something. 
- Model associates a Material with a Mesh. 
- Light and Canera are self-explanitory. 
- Renderer handles all changes to the state machine
- InputHandler deals with inputs.

The scenegraph does scenegraph stuff with SGRoot creating the list of Models and Lights.

# Declaration of Own Work
All code not explicitly stated to be adapted/inspired is my own work
Author: Jose Gomes, Email: jgomes2@sheffield.ac.uk