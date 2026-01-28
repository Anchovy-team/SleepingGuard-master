cmake_minimum_required(VERSION 3.16)

project(Sleeping-Guard-Password-Manager VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

find_package(Protobuf CONFIG REQUIRED)
find_package(gRPC CONFIG REQUIRED)
find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)

set(PROTO_FILE proto/guard.proto)

set(GENERATED_SRC
  ${CMAKE_CURRENT_BINARY_DIR}/guard.pb.cc
  ${CMAKE_CURRENT_BINARY_DIR}/guard.grpc.pb.cc
)

set(GENERATED_HDR
  ${CMAKE_CURRENT_BINARY_DIR}/guard.pb.h
  ${CMAKE_CURRENT_BINARY_DIR}/guard.grpc.pb.h
)

find_program(GRPC_CPP_PLUGIN grpc_cpp_plugin REQUIRED)

add_custom_command(
  OUTPUT ${GENERATED_SRC} ${GENERATED_HDR}
  COMMAND protobuf::protoc
  ARGS
    --grpc_out=${CMAKE_CURRENT_BINARY_DIR}
    --cpp_out=${CMAKE_CURRENT_BINARY_DIR}
    --plugin=protoc-gen-grpc=$<TARGET_FILE:gRPC::grpc_cpp_plugin>
    -I ${CMAKE_CURRENT_SOURCE_DIR}/proto
    ${CMAKE_CURRENT_SOURCE_DIR}/${PROTO_FILE}
  DEPENDS ${PROTO_FILE}
)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        Credentials.h
        Credentials.cpp
        resources.qrc
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Sleeping-Guard-Password-Manager
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        CredentialsListModel.h CredentialsListModel.cpp
        sguardkeyservice.h sguardkeyservice.cpp


    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET Sleeping-Guard-Password-Manager APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(Sleeping-Guard-Password-Manager SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(Sleeping-Guard-Password-Manager
            ${PROJECT_SOURCES}
        )
    endif()
endif()

add_library(proto_lib ${GENERATED_SRC})

target_include_directories(proto_lib
  PUBLIC
    ${CMAKE_CURRENT_BINARY_DIR}
)

target_link_libraries(proto_lib
  PUBLIC
    protobuf::libprotobuf
    gRPC::grpc++
    OpenSSL::SSL
    OpenSSL::Crypto
    Threads::Threads
)

target_link_libraries(Sleeping-Guard-Password-Manager PRIVATE Qt${QT_VERSION_MAJOR}::Widgets proto_lib)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Sleeping-Guard-Password-Manager)
endif()
set_target_properties(Sleeping-Guard-Password-Manager PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Sleeping-Guard-Password-Manager
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Sleeping-Guard-Password-Manager)
endif()
