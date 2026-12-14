#pragma once

#include <QByteArray>
#include <QMetaType>
#include <QString>
#include <QStringList>

namespace orc {

enum class ConnectionState {
    Disconnected,
    Connecting,
    Connected,
    Error
};

enum class CameraErrorCode {
    None,
    DeviceNotFound,
    UsbClaimFailed,
    Busy,
    NotSupported,
    TransferFailed,
    Unknown
};

struct CameraDeviceInfo {
    QString model;
    QString port;

    bool operator==(const CameraDeviceInfo& other) const = default;
};

struct CameraParameter {
    QString key;
    QString label;
    QString currentValue;
    QStringList choices;
    bool readOnly = false;
    bool supported = false;
};

struct CaptureResult {
    QByteArray imageData;
    QString suggestedFilename;
    QString mimeType;
};

struct CameraResult {
    bool ok = false;
    CameraErrorCode errorCode = CameraErrorCode::None;
    QString message;

    static CameraResult success() { return {true, CameraErrorCode::None, {}}; }
    static CameraResult failure(CameraErrorCode code, const QString& msg) {
        return {false, code, msg};
    }
};

} // namespace orc

Q_DECLARE_METATYPE(orc::ConnectionState)
Q_DECLARE_METATYPE(orc::CameraDeviceInfo)
Q_DECLARE_METATYPE(orc::CameraParameter)
Q_DECLARE_METATYPE(orc::CaptureResult)
Q_DECLARE_METATYPE(orc::CameraResult)
