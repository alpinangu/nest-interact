# NEST Interact

## What is NEST Interact
NEST Interact is middleware that enables synchronized data exchange between simulators during runtime. 
It supports the exchange of spike events and continuous-valued data and provides a flexible encoding and decoding API 
for user-defined conversions and transformations between data representations.

<p align="center">
  <img src="doc/developer_space/img/Interact_data_flow.png" alt="NEST Interact Data Flow" width="800">
</p>

## What can you do with NEST Interact
### Closed-loop experiments:
Connect your spiking neural network agents running in [NEST](https://www.nest-simulator.org/) to external environments, 
such as reinforcement learning environments built with Gymnasium or robotic simulations using MuJoCo.

NEST Interact enables bidirectional communication between your neural network and its environment during runtime. 
Your network can receive observations and feedback from the environment and produce actions that influence it, creating a closed-loop interaction.

With the flexible encoding and decoding API, you can define custom functions to translate environment observations into neuronal spikes 
and convert network activity into actions or other data representations. See the [Pong encoder example](https://github.com/alpinangu/nest-interact/blob/main/examples/Pong/Encoder.py).

## Installation
NEST Interact can be installed with its Python API or as a standalone C++ library.

### Prerequisites
Building NEST Interact requires:
*  A C++17-compatible compiler.
*  CMake 3.19 or newer.
*  An MPI implementation with C++ development support.

For the Python API, Python 3.10 or newer is required. Its Python build dependencies are installed by pip during the source installation.

### Install the Python API
The Python installation builds the underlying C++ library and installs the Python bindings

```
python -m pip install .
```
There is no need to install the C++ library separately when using the Python package.

### Install Only the C++ Library

If you only need the C++ API without the Python bindings, build and install the library using CMake.

```
cmake -S . -B build -DCMAKE_INSTALL_PREFIX="$VIRTUAL_ENV"
cmake --build build
cmake --install build
```

## Using NEST Interact in a C++ Project
NEST Interact installs its shared library, C++ headers, and CMake package configuration files. In the consuming project's CMakeLists.txt, use:

```
find_package(NESTInteract REQUIRED CONFIG)

target_link_libraries(<your_target>
    PRIVATE NESTInteract::NESTInteract
)
```
### Locating a pip Installation
The pip package includes the CMake configuration files and provides Python helpers to locate them.

You can set `NESTInteract_DIR` directly:
```
cmake -S . -B build -DNESTInteract_DIR="$(python -c 'import interact; print(interact.cmake_package_dir)')"
```

Or add the package to `CMAKE_PREFIX_PATH`:
```
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(python -c 'import interact; print(interact.cmake_prefix_path)')"
```