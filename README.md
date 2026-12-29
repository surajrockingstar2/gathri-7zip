# gathri-7zip

The source of the 7-Zip engine in Gathri, an Android file
manager and archiver. It is 7-Zip-JBinding with one small change and one added file, published here because its licence,
the GNU LGPL, gives users the right to its source.

- What was changed: [sevenzip/README.md](sevenzip/README.md)
- Licences: LGPL 2.1 or later, with the unRAR restriction for the RAR code, and BSD for some files. See
  [License.txt](sevenzip/src/main/cpp/upstream/License.txt), [LGPL](sevenzip/src/main/cpp/upstream/LGPL) and
  [LGPL-Java-Exception.txt](sevenzip/src/main/cpp/upstream/LGPL-Java-Exception.txt). The files added for Gathri are under
  LGPL 2.1 or later too.

## Build

Needs JDK 17 or later and the Android SDK with NDK 29.0.14206865 and CMake 3.31.6.

    ./gradlew :sevenzip:assembleRelease

The result is `sevenzip/build/outputs/aar/sevenzip-release.aar`. It holds `lib7-Zip-JBinding.so` for each processor type,
which can replace the file of the same name in Gathri's APK. The changed APK must then be signed again.
