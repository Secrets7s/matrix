# META Coding

This tool is used to implement metaprogramming by C compiler. The `Makefile` called by TOP Makefile.

Useage: Need arguments from TOP Makefile
    $(PROJPATH) - The full path of project
    $(METAPATH) - The full path of meta file (must be a subset of $(PROJPATH))
    $(INCPATH)  - The full path of configuration C Header
    $(BUILD)    - The full path of the BUILD (must be a subset of $(PROJPATH))
    $(CC)       - C compiler, pass by commandline (default: gcc)
    $(SUFFIX)   - The suffix of meta files (default: meta.S)
