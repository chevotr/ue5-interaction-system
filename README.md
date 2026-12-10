<div align="center">

# 🎮 UE5 Interaction System

**Orbit Studios**

A source-based Unreal Engine 5 plugin for camera traces, interaction prompts, and Blueprint callbacks.

![Unreal Engine 5](https://img.shields.io/badge/Unreal%20Engine%205-313131?style=for-the-badge&logo=unrealengine&logoColor=white) ![C++](https://img.shields.io/badge/C%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white) ![Blueprint](https://img.shields.io/badge/Blueprint-5D36AA?style=for-the-badge) [![License: MIT](https://img.shields.io/badge/License%3A%20MIT-2D794C?style=for-the-badge)](LICENSE)

</div>

---

## 📦 Requirements and installation

Use a UE5 C++ project and the compiler supported by its engine version. Copy this folder to `YourProject/Plugins/OrbitInteraction` so that `OrbitInteraction.uplugin` sits directly in that folder. Regenerate the project files, build the Editor target, and enable **Orbit Interaction** under **Edit → Plugins** if needed.

## 🎮 Set up an interaction

1. Add **Orbit Interaction Component** to a player-controlled Pawn or Character.
2. In the target Actor Blueprint, add **Orbit Interactable** under **Class Settings → Implemented Interfaces**.
3. Implement **Get Interaction Prompt** and **Interact**. For example, return “Open door” and toggle the door state when the event runs.
4. Give the target a collision component that blocks the component’s trace channel. The default is **Visibility**, with a 350 cm range.
5. Bind your input action to **Try Interact**. Bind **On Focus Changed** to update a prompt widget; clear the widget when **Target** is null.

The component traces from the local player camera, ignores its owning Pawn, and traces again when input fires. The first blocking hit determines the target. The plugin targets local gameplay. Networked projects need their own server-side interaction validation and replication.

## 🧪 Integration check

Use Play In Editor to verify that looking at a target displays the prompt, looking away clears it, a blocking wall hides it, and input invokes the target only while it is in reach. Also check target destruction while focused and prompt text changes for an already-focused target.

## ✅ Verification

The plugin descriptor passed JSON validation. UnrealBuildTool, Unreal Header Tool, C++ compilation, Blueprint integration, Play In Editor, and packaging were not tested because Unreal Engine was unavailable.

## 📜 License

[MIT](LICENSE)

---

<div align="center">

[CHEVO on GitHub](https://github.com/chevotr) · [CHEVO Portfolio](https://github.com/chevotr/chevo-portfolio) · [Orbit Studios](https://github.com/chevotr/orbit-studios-website)

</div>
