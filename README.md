**Components written in different programming languages can be combined into a single process.**

1. In general, each programming language has its own dedicated compiler.

<img src="images/0.png">

2. GCC has four principal phases transforming a source file into a working executable.

<img src="images/1.png">

- **Preprocessing** : In this phase, the source code is prepared by removing comments, expanding macros, resolving conditional compilation and processing `#include` directives.<br>The preprocessor replaces include statements with the full contents of the referenced header files.

<img src="images/2.png">

- **Compiling** : The preprocessed code is then translated into assembly language.

<img src="images/3.png">

- **Assembling** : The assembler converts the assembly code into machine code, producing an object file.

<img src="images/4.png">

- **Linking** : This object file is not yet executable. GCC must still determine the placement of library functions and data within the final binary.

> For example, when printing text to the console, the actual implementation of the `printf` function resides in the C standard library.<br>That library must also undergo the same compilation stages.<br>At the linking stage, multiple object files from user code and from external libraries are combined into a single self-contained executable.

There are two primary linking approaches:

| Method | Description |
|-|-|
|**Static linking**|The machine code for each required library function is copied directly into the final executable.|
|**Dynamic linking**|Libraries are precompiled into special shared objects that lack an entry point.<br>Instead of embedding machine code into the executable, the linker inserts references to the shared library.<br>At runtime, if the program invokes a function from a dynamic library, the operating system loads the relevant code into the program’s address space to be used as if it were part of the binary.<br>Dynamic linking offers greater flexibility, since libraries can be updated without requiring recompilation of all dependent programs.|

<img src="images/5.png">

<img src="images/6.png">

<img src="images/7.png">

---

- By default, compilers such as GCC conceal these intermediate stages, but with appropriate flags, each phase can be exposed.

- Compilation can be started or stopped on any stage. for instance, GCC can be instructed to accept an assembly file and proceed directly with assembling and linking.

<img src="images/8.png">

<img src="images/9.png">

- The ability of different programming languages to coexist within a single executable depends on the Compiler and linker.
- The compilers for these languages do not need to originate from the same suite.

<img src="images/a.png">

<img src="images/b.png">

> However, the mere fact that two high level languages both producing object files and have linking stages does **not guarantee compatibility**.\
> Consider a simple case where a function written in language **B** is called from language **A**.\
> Even if both compilers generate assembly code for the same target architecture, they may adopt different conventions for parameter passing.\

- For instance, **compiler A** may pass the first two parameters in registers **0** and **1**, while **compiler B** may expect them in registers **1**and **2**.

<img src="images/c.png">

- Both outputs are valid machine code, but due to inconsistent calling conventions, the program may exhibit undefined behavior at runtime.

> This is where the **Application Binary Interface (ABI)** becomes critical.\
> Just as an Application Programming Interface (API) defines how software components interact at the source code level, an ABI specifies how compiled binary components interact through the hardware, covering aspects such as calling conventions, register usage, and data layout.

- Therefore, when combining multiple languages, the portion of code that interfaces with the other language-must adhere to the ABI expectations of the counterpart.
- Modern languages provide mechanisms to facilitate this interoperability :
    + In **C**, external functions can be declared using the `extern` keyword.
    + In Rust, the `extern` keyword and the `#[no_mangle]` attribute serve this role.
    + In Fortran, the `bind` attribute is used.
- Though the syntax differs across different languages, the principles are similar.

---