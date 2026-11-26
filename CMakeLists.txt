cmake_minimum_required(VERSION 3.20)
project(DesPix VERSION 1.0 LANGUAGES CXX)

# Ustawienie standardu C++23 (tak jak miałeś w oryginale)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)

# 1. Znajdź biblioteki systemowe (zainstalowane przez pacman -S sdl3 sdl3_image sdl3_ttf)
find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)
find_package(SDL3_ttf REQUIRED)

# 2. Zdefiniuj pliki źródłowe (Twoja lista plików)
set(SOURCES 
    "DesPix.cpp" 
    "DesPix.h" 
    "LTexture.cpp" 
    "LTexture.h" 
    "FunCpption.cpp" 
    "FunCpption.h"
    "GameWindow.cpp"
    "GameWindow.h"
    "Objects/ObjectRender.cpp"
    "Objects/ObjectRender.h"
    "Objects/Button.cpp"
    "Objects/Button.h"
    "Objects/TextInputField.cpp"
    "Objects/TextInputField.h"
    "Objects/ViewBlock.cpp"
    "Objects/ViewBlock.h"
    "Diagram/DiagramTemplate.cpp"
    "Diagram/DiagramTemplate.h"
    "Diagram/axis.cpp"
    "Diagram/axis.h"
    "Diagram/FunctionDraw.cpp"
    "Diagram/FunctionDraw.h"
    "Diagram/Grid.cpp"
    "Diagram/Grid.h"
    "ContainerEntry.cpp"
    "ContainerEntry.h"
)

# 3. Dodaj plik wykonywalny
add_executable(DesPix ${SOURCES})

# 4. Połącz biblioteki (modern CMake)
# Nie musisz ręcznie podawać ścieżek include ani bibliotek .so
# Targety SDL3:: zajmą się tym automatycznie
target_link_libraries(DesPix PRIVATE 
    SDL3::SDL3 
    SDL3_image::SDL3_image 
    SDL3_ttf::SDL3_ttf
)

# Na Linuxie NIE kopiujemy plików .dll (ani .so). 
# System sam znajdzie biblioteki w /usr/lib.
