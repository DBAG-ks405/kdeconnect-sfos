kdeconnect_add_plugin(kdeconnect_share SOURCES shareplugin.cpp)
target_link_libraries(kdeconnect_share
    kdeconnectcore
    Qt5::DBus
    KF5::Notifications
    KF5::I18n
    KF5::GuiAddons
    KF5::KIOWidgets
    KF5::Service
)

if(NOT SAILFISHOS)
    kdeconnect_add_kcm(kdeconnect_share_config SOURCES share_config.cpp)
    ki18n_wrap_ui(kdeconnect_share_config share_config.ui)
    target_link_libraries(kdeconnect_share_config
        kdeconnectpluginkcm
        KF5::I18n
        KF5::CoreAddons
        KF5::ConfigWidgets
        KF5::KIOWidgets
        KF5::Notifications
    )
endif()