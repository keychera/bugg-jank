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

misc 
```
rm -rf target
```
