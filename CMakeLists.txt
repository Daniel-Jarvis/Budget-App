cmake_minimum_required(VERSION 3.16)

project(Budget-App VERSION 0.1 LANGUAGES C CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Charts)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Charts Sql)

# add_library(sqlite3 STATIC
#   ext/sqlite/sqlite3.c
# )

# target_include_directories(sqlite3 PUBLIC
#     ${CMAKE_CURRENT_SOURCE_DIR}/ext/sqlite
# )

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
        categorypane.cpp
        categorypane.h
        categorypane.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(Budget-App
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        categorypane.h categorypane.cpp categorypane.ui
        income/incomepane.h income/incomepane.cpp
        saveabledata.h

        expense/budget.h expense/budgetdialog.cpp expense/budgetdialog.h expense/budgetdialog.ui expense/budgetdialogitem.cpp expense/budgetdialogitem.h expense/budgetdialogitem.ui expense/expensecategorywrapper.h expense/expensepane.cpp expense/expensepane.h expense/recipt.h    expense/reciptdialogitem.cpp expense/reciptdialogitem.h expense/reciptdialogitem.ui
        expense/expensecategorymanager.h expense/expensecategorymanager.cpp
        expense/categoriesdialog.h expense/categoriesdialog.cpp expense/categoriesdialog.ui
        expense/expensecategory.h
        visualization/expenditure.h
        visualization/expenditure.cpp
        visualization/monthlyexpenditurechart.h visualization/monthlyexpenditurechart.cpp visualization/monthlyexpenditurechart.ui
        visualization/monthlydistributionpiechart.h visualization/monthlydistributionpiechart.cpp visualization/monthlydistributionpiechart.ui
        visualization/visdownloader.h
        visualization/visdownloader.cpp
        datamanagement/datamanagement.h datamanagement/datamanagement.cpp
        resources.qrc
        visualization/visdatahelper.h
        visualization/visdatahelper.cpp
        expense/basereciptdisplaywidget.h expense/basereciptdisplaywidget.cpp
        expense/amortized/amortizedreciptdisplaywidget.h expense/amortized/amortizedreciptdisplaywidget.cpp
        expense/amortized/amortizedreciptsdisplaydialog.h expense/amortized/amortizedreciptsdisplaydialog.cpp expense/amortized/amortizedreciptsdisplaydialog.ui
        expense/amortized/amortizedreciptmanager.h expense/amortized/amortizedreciptmanager.cpp
        expense/amortized/amortizedreciptdisplayitem.h expense/amortized/amortizedreciptdisplayitem.cpp
        expense/recurring/recurringreciptmanager.h expense/recurring/recurringreciptmanager.cpp
        expense/recurring/recurringreciptsdisplaydialog.h expense/recurring/recurringreciptsdisplaydialog.cpp expense/recurring/recurringreciptsdisplaydialog.ui
        datamanagement/reciptloader.h
        datamanagement/reciptloader.cpp
        expense/recurring/recurringreciptdisplaywidget.h expense/recurring/recurringreciptdisplaywidget.cpp
        expense/recurring/recurringdisplayitem.h expense/recurring/recurringdisplayitem.cpp
        expandingsidebar.h expandingsidebar.cpp expandingsidebar.ui
        icons.qrc
        home/homepane.h home/homepane.cpp home/homepane.ui

        datadisplaywidgetfactory.h datadisplaywidgetfactory.cpp
        datadisplaywidget.h datadisplaywidget.cpp

        yearwidget.h yearwidget.cpp yearwidget.ui
        monthwidget.h monthwidget.cpp monthwidget.ui
        daywidget.h daywidget.cpp
        dataholder.h

        dataeditdialog.h dataeditdialog.cpp dataeditdialog.ui
        expense/reciptdisplaywidget.h expense/reciptdisplaywidget.cpp expense/reciptdisplaywidget.ui
        datadisplaywidgetholder.h datadisplaywidgetholder.cpp
        expense/budgetdisplaywidget.h expense/budgetdisplaywidget.cpp expense/budgetdisplaywidget.ui
        datamanagement/backupworker.h datamanagement/backupworker.cpp
        expense/amortized/amortizedreciptdisplaywidget.ui
        expense/recurring/recurringreciptdisplaywidget.ui
        income/income.h
        income/incomedisplaywidget.h income/incomedisplaywidget.cpp income/incomedisplaywidget.ui
        datascrollarea.h datascrollarea.cpp
        datamanagement/qtsql.h datamanagement/qtsql.cpp
        datamanagement/sqldatamanagement.h datamanagement/sqldatamanagement.cpp








    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET Budget-App APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(Budget-App SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(Budget-App
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_include_directories(Budget-App PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(Budget-App PRIVATE
  Qt${QT_VERSION_MAJOR}::Widgets
  Qt${QT_VERSION_MAJOR}::Charts
  # sqlite3
  Qt${QT_VERSION_MAJOR}::Sql
)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.Budget-App)
endif()
set_target_properties(Budget-App PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS Budget-App
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(Budget-App)
endif()
