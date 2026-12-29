# The 7-Zip engine

Builds `lib7-Zip-JBinding.so` for Android. The Java half comes unchanged from Maven Central
(`net.sf.sevenzipjbinding:sevenzipjbinding:26.06-2.4`).

`src/main/cpp/upstream` is a copy of https://github.com/borisbrodski/sevenzipjbinding at commit `95ea0ce`
(7-Zip 26.06). What differs from the original:

- `jbinding-cpp/JBindingTools.h`, line 132: `(void**) &threadContext._env` became `&threadContext._env`, because
  Android's JNI header declares this parameter with another type.
- Left out, because nothing here compiles it: the Java sources, tests other than `test/CTests`, `7zip/Asm`, `7zip/C/Util`,
  `7zip/CPP/7zip/Bundles`, the Windows programs in `7zip/CPP/7zip/UI`, and makefiles.

`src/main/cpp/jni` has the headers that `javac -h` makes from the Java half. After an update, make them again.

`options.cpp` and `ArchiveOptions.java` are ours. They pass options to the engine that the Java half leaves out: the
method, AES for ZIP, and a memory limit. Unit tests build that one file for the computer they run on, with `g++`.

Licences: LGPL-2.1 or later for both halves, with the unRAR restriction for the RAR code: it may not be used to make
a program that creates RAR files. See `upstream/License.txt` and `upstream/7zip/DOC`.
