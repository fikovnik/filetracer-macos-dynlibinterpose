# macOS File Tracer

A proof-of-concept file tracer for macOS that monitors file system operations in real-time using the dynamic library interposition.

It contains a library and a driver which spawns a new process interposing some system calls using the `DYLD_INSERT_LIBRARIES` environment variable.

## Limitations

It does not work for hardened binaries when SIP is enabled.

```
$ DYLD_PRINT_LIBRARIES=1 ./filetracer ./test 2>&1 | grep libfile
dyld[3912]: <9FCEBA8D-9494-305F-A0C3-13061D259254> /Users/krikava/Sync/Research/Projects/r4r/macos-tracer/t2/libfiletracer.dylib
dyld[3912]: has interposing tuples so cannot be delayed: libfiletracer.dylib

$ DYLD_PRINT_LIBRARIES=1 ./filetracer ls -l 2>&1 | grep libfile
-rw-r--r--@ 1 krikava  staff    3433 Aug 13 18:24 libfiletracer.c
-rwxr-xr-x@ 1 krikava  staff  185696 Aug 13 18:24 libfiletracer.dylib
drwxr-xr-x@ 3 krikava  staff      96 Aug 13 18:24 libfiletracer.dylib.dSYM
```

The `./test` binary is a simple program that is compiled without any hardening.
