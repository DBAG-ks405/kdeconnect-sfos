kdeconnect_add_plugin(kdeconnect_connectivity_report SOURCES connectivity_reportplugin.cpp)
target_link_libraries(kdeconnect_connectivity_report
    kdeconnectcore
    Qt5::DBus
    KF5::Solid
    KF5::I18n
)
