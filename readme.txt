This framework was originally written by Tang Wen Sheng and has been handed down to various lecturers over the years.
This latest iteration features multiple tweaks, such as updating the projects and dependencies to target x64, changes to the project's working directories and includes helper functions specific to the Forces & Motion module.

This iteration of the framework is currently maintained by chinykian. Read the changelog below for the list of changes actively made to the framework.

Change Log:
Updated: 26 Oct 2026
-retargeted solution to use platform toolset v145

Updated: 25 Oct 2025
-Turned off depth testing and removed all depth parameters from the Rendering helper functions

Updated: 9 Dev 2024
-Fixed bug where all textures were actually loaded UPSIDE DOWN
-Backface culling disabled to allow mirrored sprites

Updated: 26 Nov 2024
-Added support for images with bit depth of 24bit(no alpha channel)

Updated: 28 Oct 2024
-BaseScene no longer hardcodes the view dimensions to 4:3, instead aspect ratio is based on initial window size as specified in Application.cpp
-Added support for png loading (using stb_image)
-Added TextureManager
-Added RenderLine function
-Added MoveCamera function
-Fixed extremely silly bug where screen turns blank after user minimizes the window

Updated: 26 Oct 2024
-VSync turned off via GLFW (program is no longer capped at 60fps)
-Added SceneManager to allow users to easily switch and/or stack scenes
-Maximizing window now preserves the original window's aspect ratio (no more stretched display)
-Fixed mouse position bug when window is maximized
-Shifted rendering functions in BaseScene to public
-Added RenderTriangle function
-dt now cannot go above 1/30s
-WIP physics object class

Updated: 20 Oct 2024
-Added RenderCircle function
-Added RenderBox function
-Added IsKeyPressed function
-Added IsMousePressed function
-Fixed State class's destructor not being virtual, resulting in potential for memory leaks
-Updated glew and glfw libraries
-Changed folder structure so that the executable can be more easily distributed