# Lattice Bloom

空間系リバーブVST3プラグイン。3エンジン構成。

## Engines

| Engine | 概要 | 主要パラメータ |
|--------|------|---------------|
| **Bloom** | アルゴリズミックリバーブ | Vastness, Bloom, Fade, Tone, Blend |
| **Swarm** | 群体ディレイ/巨大空間 | Orbit, Weave, Cluster, Return, Drift, Motion, Blend |
| **Ascend** | ピッチシフト再帰Shimmerリバーブ | Lift, Path, Bloom, Vastness, Return, Air, Shade, Blend |

### Ascend — Path modes
- **Rise**: +Lift semitones (上昇)
- **Fall**: -Lift semitones (下降)
- **Twin**: 上下同時 (+Lift と -Lift)
- **Ghost**: 位相反転グレインによるスペクトル幻影感
- **Clear**: ピッチシフトなし (純粋な再帰リバーブ)

## Build

```bash
# 1. JUCEをサブモジュールとして取得
git submodule add https://github.com/juce-framework/JUCE.git third_party/JUCE
cd third_party/JUCE && git checkout 8.0.4 && cd ../..

# 2. CMakeで構成 (Visual Studio 2022 / x64)
cmake -S . -B build -G "Visual Studio 17 2022" -A x64

# 3. ビルド
cmake --build build --config Release

# ビルド後: build/LatticeBloom_artefacts/Release/VST3/Lattice Bloom.vst3
```

### 開発時VST3自動コピー
```bash
cmake -S . -B build -DLATTICE_BLOOM_DEV_COPY_VST3=ON
cmake --build build --config Release
```

## Requirements
- CMake 3.24+
- Visual Studio 2022 (Windows) / Xcode 14+ (macOS)
- C++17

## Phase Roadmap
- **Phase 1** (current): Bloom + Ascend engines, minimal UI, VST3
- **Phase 2**: Swarm full implementation, Advanced panel, Freeze, Quality modes
- **Phase 3**: AU support, PresetManager, MIDI Learn, Ducking
