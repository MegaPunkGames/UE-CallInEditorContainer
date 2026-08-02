# UE-CallInEditorContainer
Helper Struct to have CallInEditor buttons nested within subcategories in the Details panel.

Unreal doesn't allow having nested CallInEditor in subcategories, hiding the buttons or reordering them in the Details panel. This plugin adds those features by forwarding the buttons to a "Container".

Get this plugin on Fab: https://www.fab.com/listings/dcc4e9bb-9097-48c0-a9cf-30168b003463

# Installation
## From Fab
- Open Fab in the Epic Game Launcher
- Find the plugin from the catalog
- Click the install plugin button
- Select the desired engine version and Install
- Open your game project
- Go to the Plugins page and find CallInEditorContainer
- Enable the plugin

## From Source
- Get the source from this repository.
- Copy the Plugins/CallInEditorContainer folder into your own game project's Plugin folder.
- Generate project files
- Compile in Visual studio
- Open your game project
- Go to the Plugins page and find CallInEditorContainer
- Enable the plugin

# Instructions
To manage your CallInEditor buttons, you must first add a UPROPERTY of class `FCallInEditorContainer`. You will use this UPROPERTY to manage your buttons using attributes and meta tags (Category, DisplayAfter, EditCondition, etc.).
**Make sure to put this property within `WITH_EDITORONLY_DATA` preprocessor directives or your packaged game will not build.**

You then simply need to mark your UFUNCTIONs with the `meta=(CallInEditorContainer=[PROPERTYNAME])` meta tag to place them within the container declared above.

Example:
<img width="2267" height="762" alt="Capture d’écran 2026-06-14 111438" src="https://github.com/user-attachments/assets/2bbdccee-fe86-4397-8d37-924c7695d5cc" />

## Special thanks
Thanks to the authors of the [MDMetaDataEditor plugin](https://github.com/DoubleDeez/MDMetaDataEditor) for their work on blueprint metadata editing. Using their code as a reference was very useful in adding our own version so the plugin can be standalone in it's Blueprint support.