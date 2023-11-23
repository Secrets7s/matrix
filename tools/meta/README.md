# META Coding

This tool is used to implement metaprogramming by C compiler. The `Makefile` called by TOP Makefile.

Useage: Need arguments from TOP Makefile
    $(META_PROJPATH)	- The full path of project
    $(META_FILEPATH)	- The full path of meta file (must be a subset of $(META_PROJPATH))
    $(META_INCPATH)		- The full path of configuration C Header
    $(META_BUILD)		- The full path of the BUILD (must be a subset of $(META_PROJPATH))
    $(CC)				- C compiler, pass by commandline (default: gcc)
    $(META_SUFFIX)		- The suffix of meta files (default: meta.S)
