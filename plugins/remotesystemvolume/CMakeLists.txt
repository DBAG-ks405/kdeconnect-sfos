kdeconnect_add_plugin(kdeconnect_remotesystemvolume SOURCES remotesystemvolumeplugin.cpp)
target_link_libraries(kdeconnect_remotesystemvolume
    kdeconnectcore
    Qt5::DBus
    KF5::I18n
)
