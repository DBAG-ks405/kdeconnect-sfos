find_package(Qt5 ${QT_MIN_VERSION} REQUIRED COMPONENTS Test)

set(kdeconnect_libraries
    kdeconnectcore
    kdeconnectinterfaces
    kdeconnectsmshelper
    kdeconnectversion
    KF5::I18n
    KF5::KIOWidgets
    Qt5::DBus
    Qt5::Network
    KF5::People
    Qt5::Qml
    Qt5::Test
)

ecm_add_test(protocolv8test.cpp LINK_LIBRARIES kdeconnectcore Qt5::Test Qt5::Network)
ecm_add_test(pluginloadtest.cpp LINK_LIBRARIES ${kdeconnect_libraries})
ecm_add_test(sendfiletest.cpp LINK_LIBRARIES ${kdeconnect_libraries})
ecm_add_test(smshelpertest.cpp LINK_LIBRARIES ${kdeconnect_libraries})

if(MDNS_ENABLED)
    ecm_add_test(mdnstest.cpp LINK_LIBRARIES ${kdeconnect_libraries})
endif()
