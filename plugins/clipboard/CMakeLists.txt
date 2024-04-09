kdeconnect_add_plugin(kdeconnect_clipboard SOURCES clipboardplugin.cpp clipboardlistener.cpp)

target_link_libraries(kdeconnect_clipboard kdeconnectcore
    Qt5::DBus
    KF5::GuiAddons
    ${kdeconnect_clipboard_WL_LINK_LIBS}
)

if(NOT SAILFISHOS)
    kdeconnect_add_kcm(kdeconnect_clipboard_config SOURCES clipboard_config.cpp)
    target_link_libraries(kdeconnect_clipboard_config
        kdeconnectcore
        kdeconnectpluginkcm
        KF5::I18n
        KF5::KCMUtils
    )
endif()
