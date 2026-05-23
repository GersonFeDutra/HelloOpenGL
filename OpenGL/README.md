# Open GL series exercises

This project is based on the [Cherno OpenGL series on YouTube](https://www.youtube.com/playlist?list=PLlrATfBNZ98foTJPJ_Ev03o2oq3-GGOS2).

## Installation

Currently the project was ported to Linux -
I was not able to replicate the setup for the old Visual Studio 2022 version.
You can try setup and compile it yourself. I do recommend you use CMake
cross-compile to better compatibility and automation.

### Dependencies

Below are the packages I've used. You can use this as reference to install them in your platform.

> Example **[Arch Linux]**:

```bash
sudo pacman -S \
    cmake \
    gcc \
    glfw \
    glew \
    glm \
    mesa \
    mesa-utils
sudo pacman -S libx11 libxrandr libxinerama libxcursor libxi
```

## Run:

> Example **[Building with debug]**

```bash
cmake -B build \
    -G "Unix Makefiles" \
    -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j$(nproc)
```
