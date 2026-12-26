# bug6

I feel like there are multiple bug going on here. problem statement still vague.

```sh
mkdir -p libstatic
clang -c use_itoa.c -o use_itoa.o
ar r libstatic/libuse_itoa.a use_itoa.o

# if shared, all cool
mkdir -p libshared
clang -shared use_itoa.o -o libshared/use_itoa.dll
```

```sh
# just checkin
llvm-nm -g use_itoa.o
```

```sh
# FAIL
jank --module-path . -I . run-main bug6
# FAIL
jank --module-path . -I . compile bug6

# FAIL
jank --module-path . -I alt run-main bug6
# FAIL
jank --module-path . -I alt compile bug6

# FAIL
jank --module-path . -I . -L libstatic -luse_itoa --name cljnbug6 run-main bug6
# OK...!?
jank --module-path . -I . -L libstatic -luse_itoa --name cljnbug6 compile bug6
# the second time/if cache exist = FAIL
jank --module-path . -I . -L libstatic -luse_itoa --name cljnbug6 compile bug6

# OK
clang++ -I . use_itoa.o bug6.cpp -o target/bug6cpp 
# OK
clang++ -I. -Llibstatic -luse_itoa bug6.cpp -o target/statbug6cpp 
# OK
clang++ -I. -Llibstatic -luse_itoa bug6.cpp -o target/dynbug6cpp
```

```c
// oh wait, repro'd in clang-repl!
clang-repl> 

#include "use_itoa.c"

use_itoa();
// JIT session error: Symbols not found: [ itoa ]
// error: Failed to materialize symbols: { (main, { __orc_init_func.incr_module_2 }) }
```

misc 
```
rm -rf target
```

# conclusion if our true goal is to repl with SDL3 static libs, making commons SDL3 works out of the box

too hard to solve the underlying issue, cant form proper problem statement. seems like

1. oldnames is old news, clang somehow already solve this somehow
2. related to Weak Reference which clang-repl/LLVM ORC JIT does not support yet?
3. cljn cant AOT compile, but if cache of previous compilation prevent, it will hit the JIT issues of linking to oldnames

the easiest workaround is
1. for repl, use shared lib
2. for aot, use either. but need to remove cache first.
