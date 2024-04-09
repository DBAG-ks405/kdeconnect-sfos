kdeconnect_add_plugin(kdeconnect_mmtelephony SOURCES mmtelephonyplugin.cpp)
target_link_libraries(kdeconnect_mmtelephony
    kdeconnectcore
    Qt5::DBus
    KF5::ModemManagerQt
    KF5::I18n
)
