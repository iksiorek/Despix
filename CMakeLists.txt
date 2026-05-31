# CMakeList.txt: projekt CMake dla elementu DesPix, dołącz źródło i zdefiniuj
# tutaj logikę specyficzną dla projektu.
#

# Dodaj źródło do pliku wykonywalnego tego projektu.
add_executable (DesPix "DesPix.cpp" "DesPix.h" "LTexture.cpp" "LTexture.h" "FunCpption.cpp" "FunCpption.h" "GameWindow.cpp" "GameWindow.h" "Objects/ObjectRender.h" "Objects/ObjectRender.cpp" "Objects/Button.cpp" "Objects/Button.h" "Objects/TextInputField.cpp" "Objects/TextInputField.h" "Diagram/DiagramTemplate.cpp" "Diagram/DiagramTemplate.h" "Diagram/axis.cpp" "Diagram/axis.h" "Diagram/FunctionDraw.cpp" "Diagram/FunctionDraw.h" "Diagram/Grid.cpp" "Diagram/Grid.h" "Objects/ViewBlock.h" "Objects/ViewBlock.cpp" "ContainerEntry.cpp" "ContainerEntry.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET DesPix PROPERTY CXX_STANDARD 23)
endif()

# TODO: Dodaj testy i zainstaluj elementy docelowe w razie potrzeby.


#################################################

set(SDL3_SDK_PATH "${CMAKE_SOURCE_DIR}/sdk/SDL3")
set(SDL3_IMAGE_SDK_PATH "${CMAKE_SOURCE_DIR}/sdk/SDL3_image")
set(SDL3_TTF_SDK_PATH "${CMAKE_SOURCE_DIR}/sdk/SDL3_ttf")

find_library(SDL3_LIB 
             NAMES SDL3 
             PATHS "${SDL3_SDK_PATH}/lib/x64"
             NO_DEFAULT_PATH)
find_library(SDL3_IMAGE_LIB NAMES SDL3_image PATHS "${SDL3_IMAGE_SDK_PATH}/lib/x64" NO_DEFAULT_PATH)
find_library(SDL3_TTF_LIB NAMES SDL3_ttf PATHS "${SDL3_TTF_SDK_PATH}/lib/x64" NO_DEFAULT_PATH)

target_include_directories(DesPix PRIVATE 
    "${SDL3_SDK_PATH}/include"
    "${SDL3_IMAGE_SDK_PATH}/include"
    "${SDL3_TTF_SDK_PATH}/include"
)

target_link_libraries(DesPix PRIVATE 
    ${SDL3_LIB}
    ${SDL3_IMAGE_LIB}
    ${SDL3_TTF_LIB}
)

add_custom_command(TARGET DesPix POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    "${SDL3_SDK_PATH}/lib/x64/SDL3.dll"
    "$<TARGET_FILE_DIR:DesPix>"
    "${SDL3_IMAGE_SDK_PATH}/lib/x64/SDL3_image.dll"
    "$<TARGET_FILE_DIR:DesPix>"
    "${SDL3_TTF_SDK_PATH}/lib/x64/SDL3_ttf.dll"
    "$<TARGET_FILE_DIR:DesPix>"

)