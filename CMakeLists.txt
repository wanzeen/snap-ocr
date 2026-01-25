cmake_minimum_required(VERSION 3.5)

project(SnapOCR VERSION 0.1 LANGUAGES CXX)

 message(STATUS "project-name:${PROJECT_NAME}")
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# set(CMAKE_PREFIX_PATH "C:/Qt/6.10.1/mingw_64")  # Windows 示例

#find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
#find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR}
    COMPONENTS
        Core
        Gui
        Widgets
)
qt_standard_project_setup()

#################### 链接 Python库  #####################
# 设置编译器标志
# set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
# set(CMAKE_CXX_FLAGS_RELEASE "-O3")

if(NOT DEFINED ENV{VCPKG_HOME})
    set(ENV{VCPKG_HOME} "D:/vcpkg")
endif()



# 添加调试相关的配置
add_definitions(-DDEBUG_MODE)


 # set(VCPKG_HOME "D:/export-tesseract")
 # 先把环境变量转换成 CMake 风格路径
 # 如果通过 -D 传递了 CMake 变量，就用它，否则 fallback 到环境变量
 if(NOT DEFINED VCPKG_HOME OR VCPKG_HOME STREQUAL "")
     if(DEFINED ENV{VCPKG_HOME})
         message(status "VCPKG_HOME set!")
         set(VCPKG_HOME "$ENV{VCPKG_HOME}")
     else()
         message(FATAL_ERROR "VCPKG_HOME not set!")
     endif()
 endif()

 set(VCPKG_INSTALLED_DIR "${VCPKG_HOME}/vcpkg_installed")
 set(OpenJPEG_DIR "${VCPKG_INSTALLED_DIR}/x64-windows/share/openjpeg")
 message(STATUS "vcpkg home: ${VCPKG_HOME}")

# set(VCPKG_HOME "D:/vcpkg")

#################### 链接 tesseract库 #####################


# 拷 vcpkg DLL 到 exe 目录

function(copy_vcpkg_dll target dll_name)
    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        
        set(dll_debug "${VCPKG_INSTALLED_DIR}/x64-windows/debug/bin/${dll_name}d.dll")
        set(dll_debug_fallback "${VCPKG_INSTALLED_DIR}/x64-windows/debug/bin/${dll_name}.dll")

        if(EXISTS ${dll_debug})
            set(dll_to_copy ${dll_debug})
        elseif(EXISTS ${dll_debug_fallback})
            set(dll_to_copy ${dll_debug_fallback})
        elseif(EXISTS "${VCPKG_INSTALLED_DIR}/x64-windows/bin/${dll_name}.dll")
            set(dll_to_copy "${VCPKG_INSTALLED_DIR}/x64-windows/bin/${dll_name}.dll")
        else()
            message(FATAL_ERROR "DLL not found for Debug: ${dll_name}")
        endif()
    else()
        set(dll_release "${VCPKG_INSTALLED_DIR}/x64-windows/bin/${dll_name}.dll")
        if(EXISTS ${dll_release})
            set(dll_to_copy ${dll_release})
        else()
            message(FATAL_ERROR "DLL not found for Release: ${dll_name}")
        endif()
    endif()
        add_custom_command(TARGET ${target} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E echo "Copying ${dll_to_copy} to $<TARGET_FILE_DIR:${target}>"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${dll_to_copy}"
                $<TARGET_FILE_DIR:${target}>
        )
        # add_custom_command(TARGET ${target} POST_BUILD
        #     COMMAND ${CMAKE_COMMAND} -E copy_if_different
        #         "${VCPKG_INSTALLED_DIR}/x64-windows/bin/${dll_name}.dll"
        #         $<TARGET_FILE_DIR:${target}>
        # )

endfunction()





# find_package(OpenJPEG REQUIRED)

find_package(OpenJPEG CONFIG REQUIRED)


 # find_package(OpenJPEG CONFIG REQUIRED)

set(WebP_DIR "${VCPKG_INSTALLED_DIR}/x64-windows/share/WebP")

set(CURL_INCLUDE_DIR "${VCPKG_HOME}/packages/curl_x64-windows/include")

set(LibArchive_INCLUDE_DIR "${VCPKG_HOME}/packages/libarchive_x64-windows/include")
set(LibArchive_LIBRARY "${VCPKG_HOME}/packages/libarchive_x64-windows/lib/archive.lib")

set(Leptonica_DIR "${VCPKG_INSTALLED_DIR}/x64-windows/share/leptonica")
find_package(Leptonica CONFIG REQUIRED)
message(STATUS "building leptonica")

set(Tesseract_DIR "${VCPKG_INSTALLED_DIR}/x64-windows/share/tesseract")
set(Tesseract_INCLUDE_DIR "${VCPKG_HOME}/packages/tesseract_x64-windows/include")
find_package(Tesseract CONFIG REQUIRED)
message(STATUS "building tesseract")

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        customgraphicsview.cpp
        customgraphicsview.h
        globalsignals.cpp
        globalsignals.h
        ocrtexttask.cpp
        ocrtexttask.h
        screencapture.cpp
        screencapture.h
        winhookwidget.cpp
        winhookwidget.h
        imagetool.h
        imagetool.cpp
        logspace.h
        logspace.cpp
        resources.qrc
        configmanager.h
        configmanager.cpp
        configitem.h
        apppaths.h
        apppaths.cpp
        preferencedialog.h
        preferencedialog.cpp
#        screenoverlay.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(${PROJECT_NAME}
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET FutureOCR APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(${PROJECT_NAME} SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(${PROJECT_NAME}
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_sources(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}.rc)

# target_link_libraries(${PROJECT_NAME} PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

target_link_libraries(${PROJECT_NAME}
    PUBLIC
        Qt::Core
        Qt::Gui
        Qt::Widgets
)


target_link_libraries(${PROJECT_NAME} PRIVATE Tesseract::libtesseract)
copy_vcpkg_dll(${PROJECT_NAME} tesseract53)

target_link_libraries(${PROJECT_NAME} PRIVATE leptonica)

copy_vcpkg_dll(${PROJECT_NAME} leptonica-1.84.1)
copy_vcpkg_dll(${PROJECT_NAME} archive)
copy_vcpkg_dll(${PROJECT_NAME} openjp2)
copy_vcpkg_dll(${PROJECT_NAME} gif)
copy_vcpkg_dll(${PROJECT_NAME} jpeg62)
copy_vcpkg_dll(${PROJECT_NAME} libpng16)
copy_vcpkg_dll(${PROJECT_NAME} tiff)
copy_vcpkg_dll(${PROJECT_NAME} libwebpmux)
copy_vcpkg_dll(${PROJECT_NAME} libwebp)
copy_vcpkg_dll(${PROJECT_NAME} bz2)
copy_vcpkg_dll(${PROJECT_NAME} liblzma)
copy_vcpkg_dll(${PROJECT_NAME} lz4)
copy_vcpkg_dll(${PROJECT_NAME} zstd)
copy_vcpkg_dll(${PROJECT_NAME} libsharpyuv)
copy_vcpkg_dll(${PROJECT_NAME} zlib1)
copy_vcpkg_dll(${PROJECT_NAME} libcurl)
copy_vcpkg_dll(${PROJECT_NAME} libcrypto-3-x64)



# if(CMAKE_BUILD_TYPE STREQUAL "Debug")
# 复制 tessdata 目录到可执行文件所在目录
# add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
#     COMMAND ${CMAKE_COMMAND} -E copy_directory
#     "${CMAKE_SOURCE_DIR}/tessdata"
#     "$<TARGET_FILE_DIR:${PROJECT_NAME}>/tessdata"
#     COMMENT "复制训练数据文件..."
# )
# endif()

message(STATUS "tessdata: ${CMAKE_SOURCE_DIR}/tessdata")


# 使用 file(COPY) 更安全，支持更多选项
if(EXISTS "${CMAKE_SOURCE_DIR}/tessdata")
    # 确保目标目录存在
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/tessdata"
    )
    
    # 复制文件
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/tessdata"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/tessdata"
        COMMENT "复制 Tesseract OCR 训练数据..."
    )
endif()

set(QT_BIN_DIR "C:/Qt/6.8.3/msvc2022_64/bin")
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND "${QT_BIN_DIR}/windeployqt.exe"
            "$<TARGET_FILE:${PROJECT_NAME}>"
            $<$<CONFIG:Debug>:--debug>
            $<$<CONFIG:Release>:--release>
)

# MSVC 运行时库复制（放在 add_executable 之后）
if(MSVC AND CMAKE_SIZEOF_VOID_P EQUAL 8)  # 64位程序
    # MSVC Redist 目录路径
    set(REDIST_DIR "C:/Program Files/Microsoft Visual Studio/2022/Community/VC/Tools/MSVC/14.44.35207/bin/Hostx64/x64")
    message(STATUS "REDIST_DIR：${REDIST_DIR}")

    # 复制3个必要的DLL
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy "${REDIST_DIR}/VCRUNTIME140.dll" "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMAND ${CMAKE_COMMAND} -E copy "${REDIST_DIR}/MSVCP140.dll" "$<TARGET_FILE_DIR:${PROJECT_NAME}>"  
        COMMAND ${CMAKE_COMMAND} -E copy "${REDIST_DIR}/VCRUNTIME140_1.dll" "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        COMMENT "部署 MSVC 运行时库"
        VERBATIM
    )
endif()

# 拷贝 icons 到 release
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/icons $<TARGET_FILE_DIR:${PROJECT_NAME}>/icons
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy
    ${CMAKE_SOURCE_DIR}/LICENSE.txt $<TARGET_FILE_DIR:${PROJECT_NAME}>/LICENSE.txt
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.FutureOCR)
endif()
set_target_properties(${PROJECT_NAME} PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS ${PROJECT_NAME}
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(${PROJECT_NAME})
endif()

