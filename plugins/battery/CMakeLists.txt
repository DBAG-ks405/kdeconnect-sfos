kdeconnect_add_plugin(kdeconnect_battery SOURCES batteryplugin.cpp)
target_link_libraries(kdeconnect_battery
    kdeconnectcore
    Qt5::DBus
    KF5::Solid
    KF5::I18n
)
