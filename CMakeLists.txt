cmake_minimum_required(VERSION 3.19)
project(ListenFreely LANGUAGES CXX)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)
find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets Multimedia Sql)
qt_standard_project_setup()
include_directories(${CMAKE_CURRENT_SOURCE_DIR})
qt_add_executable(ListenFreely
    WIN32 MACOSX_BUNDLE
    main.cpp
    music.cpp
    music.h
    music.ui
    btform.h 
   btform.cpp 
   btform.ui
   recbox.h 
  recbox.cpp 
  recbox.ui
  recboxitem.h recboxitem.cpp recboxitem.ui
  commonpage.h commonpage.cpp commonpage.ui
  listitembox.h listitembox.cpp listitembox.ui
  musicslider.h musicslider.cpp musicslider.ui
  volumetool.h volumetool.cpp volumetool.ui
  musiclist.h musiclist.cpp
  qtmusic.h qtmusic.cpp
  playlistmanager.h
  playlistmanager.cpp
  lrcpage.h lrcpage.cpp lrcpage.ui
      )
qt_add_resources(ListenFreely "resources"
    PREFIX "/"
    FILES
    A1/001.png
    A1/002.png
    A1/003.png
    A1/004.png
    A1/005.png
    A1/006.png
    A1/007.png
    A1/008.png
    A1/009.png
    A1/010.png
    A1/011.png
    A1/012.png
    A1/013.png
    A1/014.png
    A1/015.png
    A1/016.png
    A1/017.png
    A1/018.png
    A1/019.png
    A1/020.png
    A1/addLocal.png
    A1/audio.png
    A1/btDown.png
    A1/btUp.png
    A1/like.png
    A1/local.png
    A1/Loop.jpg
    A1/max.png
    A1/min.png
    A1/music.png
    A1/Pause.png
    A1/picture.png
    A1/play.png
    A1/playdown.png
    A1/playup.png
    A1/quit.png
    A1/R-C.png
    A1/Rec.png
    A1/recent.png
    A1/Recommend.png
    A1/SingleLoop.jpg
    A1/skin.png
    A1/volume.png
)
target_link_libraries(ListenFreely
    PRIVATE
        Qt::Core
        Qt::Widgets
        Qt::Multimedia
        Qt::Sql
)

install(TARGETS ListenFreely
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET ListenFreely
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
