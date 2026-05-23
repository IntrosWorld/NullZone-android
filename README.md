# NullZone Android Port

This branch contains an Android port of NullZone. The original C++/raylib game code is built as an Android `NativeActivity` through Gradle, CMake, the Android NDK, and a prebuilt Android raylib library.

The desktop code path is still present, but this branch adds Android-specific build files, touch controls, mobile HUD changes, Android shaders, packaged assets, and Android audio support.

## Requirements

Install the following tools before building:

- Android SDK Platform 35 or newer
- Android NDK 25.2.9519653
- CMake 3.22.1
- Gradle 8.10.2 or a compatible Gradle installation
- Raylib 4.2.0 built for Android

The Android build expects raylib to contain Android static libraries in this form:

```text
<raylib-dir>/src/lib/arm64-v8a/libraylib.a
<raylib-dir>/src/lib/x86_64/libraylib.a
```

The default raylib path in the project is:

```text
F:/Android/raylib/raylib-4.2.0
```

You can use any drive or directory. Set your own local paths as described below.

## Project Layout

Important Android files:

```text
app/build.gradle
app/src/main/AndroidManifest.xml
app/src/main/cpp/CMakeLists.txt
app/src/main/java/com/nullzone/game/AndroidAudio.java
app/src/main/res/drawable/app_icon.png
shaders/android/
src/TouchControls.h
src/raylib_compat.h
```

Asset folders copied into the APK:

```text
img/
audio/
levels/
shaders/
```

The Gradle task `syncGameAssets` copies these folders into generated Android assets before the APK is built.

## Configure Local Paths

Create a file named `local.properties` in the repository root. This file is machine-specific and should not be committed.

Example for a typical Android Studio installation on `C:`

```properties
sdk.dir=C\:\\Users\\YOUR_NAME\\AppData\\Local\\Android\\Sdk
raylib.dir=C\:\\Android\\raylib\\raylib-4.2.0
```

Example for an `F:` drive setup

```properties
sdk.dir=F\:\\Android\\Sdk
raylib.dir=F\:\\Android\\raylib\\raylib-4.2.0
```

`sdk.dir` tells Gradle where the Android SDK is installed. `raylib.dir` tells CMake where the Android raylib build is installed.

## Build From Android Studio

1. Open the repository folder in Android Studio.
2. Make sure `local.properties` points to your Android SDK and raylib paths.
3. Let Android Studio sync the Gradle project.
4. Select the `app` configuration.
5. Build or run the project.

The debug APK is generated at:

```text
app/build/outputs/apk/debug/app-debug.apk
```

## Build From PowerShell

If `gradle` and `adb` are already available in your `PATH`, build with:

```powershell
gradle --no-daemon :app:assembleDebug
```

If they are not available in your `PATH`, add the tool locations for the current PowerShell session.

Example for an `F:` drive setup:

```powershell
$env:ANDROID_HOME="F:\Android\Sdk"
$env:ANDROID_SDK_ROOT="F:\Android\Sdk"
$env:ANDROID_NDK="F:\Android\Sdk\ndk\25.2.9519653"
$env:ANDROID_NDK_HOME="F:\Android\Sdk\ndk\25.2.9519653"
$env:RAYLIB_PATH="F:\Android\raylib\raylib-4.2.0"
$env:GRADLE_USER_HOME="F:\Android\gradle-cache"

$env:Path="F:\Android\Sdk\cmake\3.22.1\bin;F:\Android\Sdk\platform-tools;F:\Android\Sdk\cmdline-tools\latest\bin;F:\Android\Sdk\ndk\25.2.9519653;F:\Android\Gradle\gradle-8.10.2\bin;" + $env:Path
```

Example for a common `C:` drive setup:

```powershell
$env:ANDROID_HOME="C:\Users\$env:USERNAME\AppData\Local\Android\Sdk"
$env:ANDROID_SDK_ROOT=$env:ANDROID_HOME
$env:ANDROID_NDK="$env:ANDROID_HOME\ndk\25.2.9519653"
$env:ANDROID_NDK_HOME=$env:ANDROID_NDK
$env:RAYLIB_PATH="C:\Android\raylib\raylib-4.2.0"
$env:GRADLE_USER_HOME="C:\GradleCache"

$env:Path="$env:ANDROID_HOME\cmake\3.22.1\bin;$env:ANDROID_HOME\platform-tools;$env:ANDROID_HOME\cmdline-tools\latest\bin;$env:ANDROID_NDK;C:\Gradle\gradle-8.10.2\bin;" + $env:Path
```

Then build:

```powershell
gradle --no-daemon :app:assembleDebug
```

The APK will be created at:

```text
app/build/outputs/apk/debug/app-debug.apk
```

## Install And Launch

Connect an Android phone with USB debugging enabled, or start an Android emulator.

Check connected devices:

```powershell
adb devices
```

Install the debug APK:

```powershell
adb install -r app/build/outputs/apk/debug/app-debug.apk
```

Launch the game:

```powershell
adb shell monkey -p com.nullzone.game 1
```

## Build Details

Android configuration:

- Application ID: `com.nullzone.game`
- Minimum SDK: 23
- Target SDK: 35
- Compile SDK: 36
- NDK: 25.2.9519653
- CMake: 3.22.1
- ABIs: `arm64-v8a`, `x86_64`

Native build:

- `main.cpp` is compiled into a shared library named `main`.
- `PLATFORM_ANDROID` and `GRAPHICS_API_OPENGL_ES2` are defined for Android builds.
- The Android build links against prebuilt raylib static libraries.
- Android-specific shader files are loaded from `shaders/android/`.

Audio:

- Android audio uses `SoundPool` through `AndroidAudio.java`.
- C++ sound calls are bridged to Java through JNI in `src/SoundsManager.h`.
- WAV files are not compressed in the APK so `SoundPool` can load them through asset file descriptors.

Controls:

- Touch controls are implemented in `src/TouchControls.h`.
- The pause menu includes a control editor for moving buttons and adjusting size/transparency.
- Touch icons are stored in `img/touch/`.
