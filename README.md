# Plugin System Demo (C++)

This is just a small and curiosity-driven experiment to test some ideas about creating plugin systems in C++.

It's not a tutorial or step-by-step HOWTO—just a sandbox where I played around with dynamic loading, plugin interfaces, etc.

**Please note:**
- This is *not* production code, nor a reference for best practices!
- It's *not* an instruction manual! There are rough edges, missing error handling, and no effort to polish or generalize things.
- The point is to explore and tinker, not to create anything reusable or formal.

## What's here?
- Host app: Loads plugin .so files and executes some types defined by plugins.
- Plugin example: Defines a type and some capabilities exposed to the host.
- C++ concepts, placement new, dynamic loading (dlopen/dlsym), and more.
- Experimental use of concepts to construct a hacky ABI interface ideas.

## How to build and run

This project uses a Makefile. To build everything (host and plugin), and run the demo:

```sh
make
./build/run
```

This builds the host executable (build/run) and the plugin shared object (plugin.so). The host will load the plugin, create objects, and print some experimental output.

If you run into issues, try a clean build with:

```sh
make clean
make
./build/run
```

You need a recent C++ compiler (C++23) and standard POSIX environment (macOS/Linux).
