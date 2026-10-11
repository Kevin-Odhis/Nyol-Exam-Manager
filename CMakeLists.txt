cmake_minimum_required(VERSION 3.30)
project(nyolapp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#set(CMAKE_CXX_FLAGS_RELEASE
#    "${CMAKE_CXX_FLAGS_RELEASE} -g"
#)
set(CMAKE_FIND_PACKAGE_PREFER_CONFIG TRUE)
set(CMAKE_FIND_PACKAGE_WARN_NO_MODULE TRUE)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Gui Concurrent CorePrivate)
find_package(expat CONFIG REQUIRED)
find_package(gRPC CONFIG REQUIRED)
find_package(Protobuf CONFIG REQUIRED)

qt_standard_project_setup()

add_executable(nyolapp WIN32
        SchoolApp.cpp SchoolApp.h ScoreRow.h TeacherModel.h TeacherModel.cpp
        GradeModel.h GradeModel.cpp MeritListModel.cpp MeritListModel.h UserContext.h UserSchool.h
        ExamListModel.h ExamListModel.cpp SubjectModel.h SubjectModel.cpp SubjectBreakdown.h
        Tutor.h Tutor.cpp TermDate.h
        School.grpc.pb.h School.pb.h School.grpc.pb.cc School.pb.cc
        Student.h Student.cpp
        SchoolClient.h SchoolClient.cpp Studentmerit.h Studentmerit.cpp
        StudentModel.h StudentModel.cpp
        Billing.h SchoolModel.h SchoolModel.cpp
        )
qt_add_resources(APP_RESOURCES resources.qrc)

#target_include_directories(nyolapp PRIVATE 
  #  "/home/kevin-ouma/vcpkg/QXlsx/QXlsx/header"
  #     "/home/kevin-ouma/vcpkg/installed/x64-linux/include/Qt6/QtCore/6.9.3/QtCore/private"
  #   )
#file(GLOB QXLSX_HEADERS "/home/kevin-ouma/QXlsx/QXlsx/header/*.h")
#file(GLOB QXLSX_SOURCES "/home/kevin-ouma/QXlsx/QXlsx/source/*.cpp")
#target_sources(nyolapp PRIVATE ${QXLSX_HEADERS} 
   #${QXLSX_SOURCES} ${APP_RESOURCES})


target_include_directories(nyolapp PRIVATE 
    "D:/dev/vcpkg/QXlsx/QXlsx/header")

file(GLOB QXLSX_HEADERS "D:/dev/vcpkg/QXlsx/QXlsx/header/*.h")
file(GLOB QXLSX_SOURCES "D:/dev/vcpkg/QXlsx/QXlsx/source/*.cpp")

target_sources(nyolapp PRIVATE ${QXLSX_HEADERS} ${QXLSX_SOURCES} ${APP_RESOURCES})

target_link_libraries(nyolapp PRIVATE 
    
    Qt6::Core
    Qt6::Widgets
    Qt6::Concurrent
    Qt6::Gui
    Qt6::CorePrivate
    #Qt6::GuiPrivate

    gRPC::grpc++
    protobuf::libprotobuf
    expat::expat

   #-Wl,--whole-archive
   #/home/kevin-ouma/vcpkg/installed/x64-linux/lib/libexpat.a
   #-Wl,--no-whole-archive
)

if(WIN32)
    target_sources(nyolapp PRIVATE app.rc)
endif()

# INSTALL / DEPLOY SECTION

include(GNUInstallDirs)
include(InstallRequiredSystemLibraries)

set(CMAKE_INSTALL_UCRT_LIBRARIES TRUE)

install(TARGETS nyolapp
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Runtime DLLs from dependencies
install(FILES $<TARGET_RUNTIME_DLLS:nyolapp>
    DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# Copy ALL vcpkg runtime DLLs
install(DIRECTORY "D:/dev/vcpkg/installed/x64-windows/bin/"
    DESTINATION ${CMAKE_INSTALL_BINDIR}
    FILES_MATCHING PATTERN "*.dll"
)

# Qt deployment
qt_generate_deploy_app_script(
    TARGET nyolapp
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})

# App icon
install(FILES assets/appicon.ico
    DESTINATION .
)
# CPACK / NSIS
set(CPACK_GENERATOR "NSIS")

set(CPACK_PACKAGE_NAME "Nyol")
set(CPACK_PACKAGE_VENDOR "Kevin Ouma")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_PACKAGE_CONTACT "kevinodhiambo891@gmail.com")

set(CPACK_PACKAGE_INSTALL_DIRECTORY "Nyol")

set(CPACK_PACKAGE_EXECUTABLES
    "nyolapp" "Nyol"
)
set(CPACK_CREATE_DESKTOP_LINKS
    "nyolapp"
)
set(CPACK_NSIS_DISPLAY_NAME "Nyol")
set(CPACK_NSIS_PACKAGE_NAME "Nyol")
set(CPACK_NSIS_CONTACT
    "kevinodhiambo891@gmail.com"
)
set(CPACK_NSIS_MUI_ICON
    "${CMAKE_SOURCE_DIR}/assets/appicon.ico"
)
set(CPACK_NSIS_MUI_UNIICON
    "${CMAKE_SOURCE_DIR}/assets/appicon.ico"
)
include(CPack)