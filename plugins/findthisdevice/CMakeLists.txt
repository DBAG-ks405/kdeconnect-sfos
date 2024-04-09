kdeconnect_add_plugin(kdeconnect_findthisdevice SOURCES findthisdeviceplugin.cpp)

target_link_libraries(kdeconnect_findthisdevice
    kdeconnectcore
    Qt5::Core
    Qt5::Multimedia
    Qt5::DBus
)

if (NOT WIN32)
    target_link_libraries(kdeconnect_findthisdevice
        KF5::PulseAudioQt
    )
endif()


if(NOT SAILFISHOS)
    kdeconnect_add_kcm(kdeconnect_findthisdevice_config SOURCES findthisdevice_config.cpp)

    ki18n_wrap_ui(kdeconnect_findthisdevice_config findthisdevice_config.ui)
    target_link_libraries(kdeconnect_findthisdevice_config
        kdeconnectpluginkcm
        Qt5::Multimedia
        KF5::I18n
        KF5::CoreAddons
        KF5::ConfigWidgets
        KF5::KIOWidgets # KUrlRequester
    )
endif()