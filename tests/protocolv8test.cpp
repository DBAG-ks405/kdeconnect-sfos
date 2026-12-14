/**
 * SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL
 */

#include "core/deviceinfo.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QtTest>

class ProtocolV8Test : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void discoveryPacket();
    void connectionPacket();
    void encryptedIdentity();
};

static DeviceInfo testDevice()
{
    return DeviceInfo(QStringLiteral("0123456789abcdef0123456789abcdef"), QSslCertificate(), QStringLiteral("Test phone"), DeviceType::Phone, 8,
                      QSet<QString>{QStringLiteral("kdeconnect.ping")}, QSet<QString>{QStringLiteral("kdeconnect.ping")});
}

void ProtocolV8Test::discoveryPacket()
{
    const NetworkPacket packet = testDevice().toUdpDiscoveryPacket(1716);
    QVERIFY(DeviceInfo::isValidDiscoveryPacket(packet));
    QCOMPARE(packet.get<int>(QStringLiteral("protocolVersion")), 8);
    QCOMPARE(packet.get<int>(QStringLiteral("tcpPort")), 1716);
    QVERIFY(!packet.has(QStringLiteral("incomingCapabilities")));
    QVERIFY(!packet.has(QStringLiteral("outgoingCapabilities")));
    QVERIFY(QJsonDocument::fromJson(packet.serialize()).object().value(QStringLiteral("id")).isDouble());
}

void ProtocolV8Test::connectionPacket()
{
    const QString target = QStringLiteral("abcdef0123456789abcdef0123456789");
    NetworkPacket packet = testDevice().toConnectionPacket(target, 8);
    QVERIFY(DeviceInfo::isValidConnectionPacket(packet));
    QCOMPARE(packet.get<QString>(QStringLiteral("targetDeviceId")), target);
    QCOMPARE(packet.get<int>(QStringLiteral("targetProtocolVersion")), 8);
    QVERIFY(!packet.has(QStringLiteral("incomingCapabilities")));

    packet.set(QStringLiteral("targetDeviceId"), QStringLiteral("bad/id"));
    QVERIFY(!DeviceInfo::isValidConnectionPacket(packet));
}

void ProtocolV8Test::encryptedIdentity()
{
    const NetworkPacket packet = testDevice().toIdentityPacket();
    QVERIFY(DeviceInfo::isValidIdentityPacket(packet));
    QVERIFY(packet.has(QStringLiteral("incomingCapabilities")));
    QVERIFY(packet.has(QStringLiteral("outgoingCapabilities")));

    NetworkPacket decoded;
    QVERIFY(NetworkPacket::unserialize(packet.serialize(), &decoded));
    QVERIFY(DeviceInfo::isValidIdentityPacket(decoded));
    QCOMPARE(decoded.get<QString>(QStringLiteral("deviceId")), testDevice().id);
    QCOMPARE(decoded.get<int>(QStringLiteral("protocolVersion")), 8);

    decoded.set(QStringLiteral("deviceName"), QStringLiteral("!"));
    QVERIFY(!DeviceInfo::isValidIdentityPacket(decoded));
    QCOMPARE(DeviceInfo::filterName(QStringLiteral("Phone: <test>")), QStringLiteral("Phone test"));
}

QTEST_APPLESS_MAIN(ProtocolV8Test)
#include "protocolv8test.moc"
