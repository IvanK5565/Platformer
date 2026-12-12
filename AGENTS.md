# Repository Guidelines

## Project Structure

- `Platformer.sln` contains one Windows C++ game project, `Core Project`, built with SDL2.
- `Core Project/src/main.cpp` starts the game loop. `core/` manages game lifecycle, `screens/` contains the menu and map screens, and `entities/` contains the player, enemies, and movement states. Use `physics/` for collision, `graphics/` for rendering, `data/` for loading game data, and `common/` for shared utilities.
- `Core Project/data.xml` and `Core Project/assets/` hold runtime data, including Tiled maps (`.tmx`), tilesets (`.tsx`), images, and fonts. TinyXML2 is vendored under `Core Project/third_party/tinyxml2/`.

## Build and Run

Use Visual Studio 18 with the C++ desktop workload, the MSVC v145 toolset, and a Windows 10 SDK. From a Visual Studio Developer PowerShell at the repository root, run:

```powershell
msbuild Platformer.sln -t:Restore -p:RestorePackagesConfig=true
msbuild Platformer.sln -m -p:Configuration=Debug -p:Platform=x64
```

The first command restores SDL2, SDL2_image, SDL2_ttf, and their runtime packages. The second builds the Debug x64 game. Open the solution, select **Debug | x64**, and press **F5** to run. Use `Core Project/` as the working directory when launching manually so the game can resolve `data.xml` and `assets/`.

## Coding Style

Indent C++ with tabs and follow the surrounding brace style. Use PascalCase for types and matching file names, such as `MainMenu.h` and `MainMenu.cpp`, and lower camel case for functions, such as `loadMainMenu`. Include dependencies directly. Register new source files in the `.vcxproj` and update the `.vcxproj.filters` grouping. The repository provides no formatter or linter configuration.

## Testing

The solution has no automated test target or coverage threshold. Build Debug x64 and test gameplay changes through the main menu. Load an affected map, move with **A/D**, jump with **Space**, check collisions, and return to the menu with **Esc**. For asset and data changes, verify that the affected map, tileset, images, and fonts load.

## Commits and Pull Requests

Use short, action-oriented commit subjects, following examples such as `Retarget solution to Visual Studio 18`. In the PR, summarize the change, link the related issue when available, and list the build configuration and manual checks. Include screenshots or a short clip for visible changes.
