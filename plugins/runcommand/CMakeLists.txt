kdeconnect_add_plugin(kdeconnect_runcommand SOURCES runcommandplugin.cpp)
target_link_libraries(kdeconnect_runcommand
    kdeconnectcore
    Qt5::DBus
    KF5::I18n)

#----------------------
if(NOT SAILFISHOS)
    kdeconnect_add_kcm(kdeconnect_runcommand_config SOURCES runcommand_config.cpp)
    target_link_libraries(kdeconnect_runcommand_config
        kdeconnectcore
        kdeconnectpluginkcm
        KF5::I18n
        KF5::CoreAddons
        KF5::ConfigWidgets
    )
endif()
