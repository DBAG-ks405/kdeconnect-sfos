kdeconnect_add_plugin(kdeconnect_sendnotifications)

target_sources(kdeconnect_sendnotifications PRIVATE
    sendnotificationsplugin.cpp
    notificationslistener.cpp
    notifyingapplication.cpp
)

target_link_libraries(kdeconnect_sendnotifications
    kdeconnectcore
    KF5::I18n
    Qt5::Gui
    KF5::IconThemes
    KF5::ConfigCore
)


if(WIN32)
target_sources(kdeconnect_sendnotifications PRIVATE windowsnotificationslistener.cpp)
target_link_libraries(kdeconnect_sendnotifications runtimeobject windowsapp)
else()
target_sources(kdeconnect_sendnotifications PRIVATE dbusnotificationslistener.cpp)
target_link_libraries(kdeconnect_sendnotifications PkgConfig::DBus)
endif()

# Config
if(NOT SAILFISHOS)
    kdeconnect_add_kcm(kdeconnect_sendnotifications_config)

    ki18n_wrap_ui(kdeconnect_sendnotifications_config sendnotifications_config.ui)
    target_sources(kdeconnect_sendnotifications_config PRIVATE
        sendnotifications_config.cpp
        notifyingapplication.cpp
        notifyingapplicationmodel.cpp
    )

    target_link_libraries(kdeconnect_sendnotifications_config
        kdeconnectcore
        kdeconnectpluginkcm
        KF5::I18n
        KF5::KCMUtils
    )
endif()