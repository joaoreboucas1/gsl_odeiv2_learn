# Learning GSL

Study on GSL numerical ODE integrator using the [RKF45](https://en.wikipedia.org/wiki/Runge%E2%80%93Kutta%E2%80%93Fehlberg_method) algorithm. The program solves the [Lorenz system](https://en.wikipedia.org/wiki/Lorenz_system). Then, it shows a plot of the trajectory projected in the $(x, z)$ plane. The code uses [`cplotlib`](https://github.com/joaoreboucas1/cplotlib) for the plotting.

![Program output](./lorenz.jpg)

## Compiling

We provide a `Makefile` with installation instructions. The program depends on `gsl` and Python libraries.
- `gsl`: you must provide the paths to the headers, to `libgsl.so.X` ) (where `X` is the `gsl` version) and `libgslcblas.so`. By following the instructions to install `gsl` globally (`configure && make && make install`), the compiler should automatically find the headers; the libraries are usually located in `/usr/local/lib`.
- Python libraries: the user must provide the paths to `Python.h` and `libbpythonX.Y.so` (where `X.Y` is your Python version). For the global Python environment, the headers are located in `/usr/include/python3.12/`, while the libraries are automatically found. Conda users may find these files within the Conda installation path.
- `cplotlib`: is provided alongside this code as two header files, `cplotlib.h` and `nob.h`.