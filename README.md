A "JOGL" gallery project.

The implementation is split into basics, scenegraph and resources.

Resources represent what must be loaded on the GPU. These are managed by the `ResourceManager` class which handles generation and all filesystem operations for loading. Each individual resource type handles it's lifespan on the GPU

Basics include everything needed to render something. A material consists of a shader along with whatever textures and uniforms are needed to configure it. A model associates a material with a mesh. A light and camera represents a light and camera. The renderer takes in the lights, model and camera to actually do the drawing, and only the renderer changes the state. Finally the input handler deals with inputs.

The scenegraph does scenegraph stuff with SGRoot creating the list of models and lights.