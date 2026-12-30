# UniMPE by Mxzen — source starter

This is a **starter source project**, not a finished MIDISketch replacement.

## What is implemented
- JUCE VST3 instrument project structure.
- MIDI input processing.
- Basic MPE channel-aware handling for pitch wheel, channel pressure and CC74.
- A minimal branded editor.
- A small built-in sine voice so MIDI input can be auditioned.

## What is not implemented yet
- The interactive piano roll and editable expression-curve UI.
- A sequencer that creates/schedules per-note MPE events from the plugin UI.
- Internal third-party VST3 hosting and plugin scanning.
- PolyRack / non-MPE multi-instance instrument hosting.
- Persistent project, note and plugin-state serialization.
- Production-grade voice envelopes, voice stealing and real-time-safe voice management.

Do not describe this starter as a completed MPE MIDI editor or third-party VST host.

## Build (Windows)
1. Install a C++ toolchain with CMake and Windows SDK (Visual Studio Build Tools).
2. Download JUCE.
3. Configure:

```powershell
cmake -S . -B build -DJUCE_DIR="C:/JUCE"
cmake --build build --config Release
```

4. Find `UniMPE.vst3` under the build output and copy it to:
`C:\Program Files\Common Files\VST3`

## Important architecture note
A VST3 instrument generally cannot depend on FL Studio forwarding its generated MIDI to another plugin slot. The intended full product therefore needs a real internal VST3 host, with the hosted instrument's audio rendered inside UniMPE and returned as UniMPE's audio output. That subsystem is not included in this starter.


## Build on GitHub (no local Visual Studio setup)

The repository includes `.github/workflows/build.yml`. Push the project to a
GitHub repository, then open **Actions → Build UniMPE VST3**. The workflow
checks out JUCE 8.0.6, configures CMake on a GitHub-hosted Windows runner,
builds the VST3 target, and uploads `UniMPE-Windows-VST3` as an artifact.

This is still an early starter plugin: the full piano-roll editor and internal
third-party VST instrument host are not implemented yet.
