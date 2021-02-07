/*
 * SPDX-FileCopyrightText: 2013 Albert Vaca <albertvaka@gmail.com>
 *
 * SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL
 */

#include "uploadjob.h"

#include <KLocalizedString>

#include "lanlinkprovider.h"
#include "kdeconnectconfig.h"
#include "core_debug.h"
#include <daemon.h>

UploadJob::UploadJob(const NetworkPacket& networkPacket)
    : KJob()
    , m_networkPacket(networkPacket)
    , m_input(networkPacket.payload())
    , m_socket(nullptr)
{
}

void UploadJob::setSocket(QSslSocket* socket)
{
    m_socket = socket;
    m_socket->setParent(this);
}

void UploadJob::start()
{
     if (!m_input->open(QIODevice::ReadOnly)) {
        qCWarning(KDECONNECT_CORE) << "error when opening the input to upload";
        return; //TODO: Handle error, clean up...
    }
    
    if (!m_socket) {
        qCWarning(KDECONNECT_CORE) << "you must call setSocket() before calling start()";
        return;
    }

    bytesUploaded = 0;
    setProcessedAmount(Bytes, bytesUploaded);
    
    connect(m_socket, &QSslSocket::encryptedBytesWritten, this, &UploadJob::encryptedBytesWritten);
    connect(m_socket, &QSslSocket::disconnected, this, &UploadJob::disconnected);
        
    uploadNextPacket();
}

void UploadJob::uploadNextPacket()
{
    qint64 bytesAvailable = m_input->bytesAvailable();
    if (bytesAvailable > 0) {
        qint64 bytesToSend = qMin(bytesAvailable, (qint64)4096);
        bytesUploading = m_socket->write(m_input->read(bytesToSend));

        if (bytesUploading < 0) {
            disconnect(m_socket, &QSslSocket::encryptedBytesWritten, this, &UploadJob::encryptedBytesWritten);
        }
    }
}

void UploadJob::encryptedBytesWritten(qint64 bytes)
{
    Q_UNUSED(bytes);
        
    if (m_socket->encryptedBytesToWrite() == 0) {
        bytesUploaded += bytesUploading;
        setProcessedAmount(Bytes, bytesUploaded);
    
        if (m_input->bytesAvailable()) {
            uploadNextPacket();
        } else {
            m_socket->disconnectFromHost();
        }
    }
}

void UploadJob::disconnected()
{
    emitResult();
}

bool UploadJob::stop() {
    m_socket->disconnectFromHost();
    return true;
}

const NetworkPacket UploadJob::getNetworkPacket()
{
    return m_networkPacket;
}
