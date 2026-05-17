cmake_minimum_required(VERSION 3.16)

project(MngSwitches VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets LinguistTools Sql)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets LinguistTools Sql)

qt_standard_project_setup(I18N_TRANSLATED_LANGUAGES ru)


# set(TS_FILES MngSwitches_ru_RU.ts)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        ${TS_FILES}
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(MngSwitches
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        adduserform.h adduserform.cpp adduserform.ui
        dbcomms.h dbcomms.cpp
        allconnswidget.h allconnswidget.cpp
        switchconnstablemodel.h switchconnstablemodel.cpp
        importwidget.h importwidget.cpp importwidget.ui
        switchSpecific/eltexmes1124.h switchSpecific/eltexmes1124.cpp
        switchSpecific/AbstractSwitchDriver.h
        switchSpecific/snr_s2985g.h switchSpecific/snr_s2985g.cpp
        util/addnewuserdialog.h util/addnewuserdialog.cpp util/addnewuserdialog.ui
        util/userform.h util/userform.cpp util/userform.ui
        util/userhardwareform.h util/userhardwareform.cpp util/userhardwareform.ui
        util/streetcombobox.h util/streetcombobox.cpp

        userswidget.h userswidget.cpp userswidget.ui
        util/userstablemodel.h util/userstablemodel.cpp
        util/switchcombobox.h util/switchcombobox.cpp
        switcheswidget.h switcheswidget.cpp switcheswidget.ui
        util/switchestable.h util/switchestable.cpp
        util/addswitchdialog.h util/addswitchdialog.cpp util/addswitchdialog.ui
        util/switchmodellistmodel.h util/switchmodellistmodel.cpp
        util/addreditor.h util/addreditor.cpp
        util/switcheslistmodel.h util/switcheslistmodel.cpp
        util/exportdescdialog.h util/exportdescdialog.cpp util/exportdescdialog.ui
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET MngSwitches APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation

    qt_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
    qt_add_lupdate(
        SOURCE_TARGETS MngSwitches
        TS_FILES MngSwitches_ru_RU.ts)
    # qt_add_translations(MngSwitches TS_FILES ${TS_FILES})
else()
    if(ANDROID)
        add_library(MngSwitches SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(MngSwitches
            ${PROJECT_SOURCES}
        )
    endif()

    qt5_create_translation(QM_FILES ${CMAKE_SOURCE_DIR} ${TS_FILES})
endif()

target_link_libraries(MngSwitches PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
target_link_libraries(MngSwitches PRIVATE Qt6::Sql)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.MngSwitches)
endif()
set_target_properties(MngSwitches PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS MngSwitches
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(MngSwitches)
endif()
