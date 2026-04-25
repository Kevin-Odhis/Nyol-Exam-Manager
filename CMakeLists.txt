cmake_minimum_required(VERSION 3.30)
#if(DEFINED CMAKE_TOOLCHAIN_FILE)
#message(STATUS "Using vcpkg toolchain:${CMAKE_TOOLCHAIN_FILE}")
#endif()
project(nyolapp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_CXX_FLAGS_RELEASE
    "${CMAKE_CXX_FLAGS_RELEASE} -g"
)
set(CMAKE_FIND_PACKAGE_PREFER_CONFIG TRUE)
set(CMAKE_FIND_PACKAGE_WARN_NO_MODULE TRUE)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui Concurrent)
find_package(expat CONFIG REQUIRED)
find_package(gRPC CONFIG REQUIRED)
find_package(Protobuf CONFIG REQUIRED)

qt_standard_project_setup()

add_executable(nyolapp 
        SchoolApp.cpp SchoolApp.h ScoreRow.h TeacherModel.h TeacherModel.cpp
        GradeModel.h GradeModel.cpp MeritListModel.cpp MeritListModel.h UserContext.h UserSchool.h
        ExamListModel.h ExamListModel.cpp SubjectModel.h SubjectModel.cpp SubjectBreakdown.h
        Tutor.h Tutor.cpp 
        School.grpc.pb.h School.pb.h School.grpc.pb.cc School.pb.cc
        Student.h Student.cpp
        SchoolClient.h SchoolClient.cpp Studentmerit.h Studentmerit.cpp
        StudentModel.h StudentModel.cpp
        Billing.h
        )
qt_add_resources(APP_RESOURCES resources.qrc)

target_include_directories(nyolapp PRIVATE 
    "/home/kevin-ouma/vcpkg/QXlsx/QXlsx/header"
       "/home/kevin-ouma/vcpkg/installed/x64-linux/include/Qt6/QtCore/6.9.3/QtCore/private"
     )
file(GLOB QXLSX_HEADERS "/home/kevin-ouma/QXlsx/QXlsx/header/*.h")
file(GLOB QXLSX_SOURCES "/home/kevin-ouma/QXlsx/QXlsx/source/*.cpp")
target_sources(nyolapp PRIVATE ${QXLSX_HEADERS} 
   ${QXLSX_SOURCES} ${APP_RESOURCES})

target_link_libraries(nyolapp PRIVATE 
    
    gRPC::grpc++
    protobuf::libprotobuf
    Qt6::Core
    Qt6::Widgets
    Qt6::Concurrent
    Qt6::Gui
    Qt6::CorePrivate

   -Wl,--whole-archive
   /home/kevin-ouma/vcpkg/installed/x64-linux/lib/libexpat.a
   -Wl,--no-whole-archive
)
if(win32)
       target_sources(nyolapp PRIVATE app.rc)
endif()

#install binary
install(TARGETS nyolapp
   RUNTIME DESTINATION bin
)
#install icon
install(FILES assets/appicon.png
   DESTINATION share/icons/hicolor/256x256/apps
   RENAME nyolapp.png
)
#install desktop entry
install(FILES nyolapp.desktop
    DESTINATION share/applications
)

set(CPACK_PACKAGE_NAME "Nyol")
set(CPACK_PACKAGE_VENDOR "Kevin Ouma")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_CONTACT "kevinodhiambo891@gmail.com")

set(CPACK_GENERATOR "DEB;TGZ")

set(CPACK_DEBIAN_PACKAGE_MAINTAINER "Kevin Ouma")
set(CPACK_DEBIAN_PACKAGE_DEPENDS
    "libqt6core6, libqt6gui6, libqt6widgets6"
)
include(CPack)