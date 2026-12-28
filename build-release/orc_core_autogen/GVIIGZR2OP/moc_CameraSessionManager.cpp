/****************************************************************************
** Meta object code from reading C++ file 'CameraSessionManager.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.8.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/application/CameraSessionManager.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'CameraSessionManager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.8.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN3orc20CameraSessionManagerE_t {};
} // unnamed namespace


#ifdef QT_MOC_HAS_STRINGDATA
static constexpr auto qt_meta_stringdata_ZN3orc20CameraSessionManagerE = QtMocHelpers::stringData(
    "orc::CameraSessionManager",
    "stateChanged",
    "",
    "orc::ConnectionState",
    "newState",
    "liveViewStateChanged",
    "active",
    "busyStateChanged",
    "busy",
    "camerasDetected",
    "QList<orc::CameraDeviceInfo>",
    "cameras",
    "activeDeviceChanged",
    "orc::CameraDeviceInfo",
    "device",
    "liveViewFrameReady",
    "frame",
    "parametersUpdated",
    "QList<orc::CameraParameter>",
    "parameters",
    "transferProgressChanged",
    "percent",
    "statusText",
    "imageCaptured",
    "orc::CaptureResult",
    "capture",
    "captureSaved",
    "savedPath",
    "thumbnail",
    "captureSaveFailed",
    "errorMessage",
    "errorOccurred",
    "message",
    "logMessage",
    "entry",
    "detectCameras",
    "connectToCamera",
    "port",
    "disconnectCamera",
    "startLiveView",
    "stopLiveView",
    "refreshParameters",
    "setParameter",
    "key",
    "value",
    "triggerAutofocus",
    "triggerShutter",
    "destinationDirectory",
    "setCaptureDirectory"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA

Q_CONSTINIT static const uint qt_meta_data_ZN3orc20CameraSessionManagerE[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      25,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      13,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,  164,    2, 0x06,    1 /* Public */,
       5,    1,  167,    2, 0x06,    3 /* Public */,
       7,    1,  170,    2, 0x06,    5 /* Public */,
       9,    1,  173,    2, 0x06,    7 /* Public */,
      12,    1,  176,    2, 0x06,    9 /* Public */,
      15,    1,  179,    2, 0x06,   11 /* Public */,
      17,    1,  182,    2, 0x06,   13 /* Public */,
      20,    2,  185,    2, 0x06,   15 /* Public */,
      23,    1,  190,    2, 0x06,   18 /* Public */,
      26,    2,  193,    2, 0x06,   20 /* Public */,
      29,    1,  198,    2, 0x06,   23 /* Public */,
      31,    1,  201,    2, 0x06,   25 /* Public */,
      33,    1,  204,    2, 0x06,   27 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
      35,    0,  207,    2, 0x0a,   29 /* Public */,
      36,    1,  208,    2, 0x0a,   30 /* Public */,
      36,    0,  211,    2, 0x2a,   32 /* Public | MethodCloned */,
      38,    0,  212,    2, 0x0a,   33 /* Public */,
      39,    0,  213,    2, 0x0a,   34 /* Public */,
      40,    0,  214,    2, 0x0a,   35 /* Public */,
      41,    0,  215,    2, 0x0a,   36 /* Public */,
      42,    2,  216,    2, 0x0a,   37 /* Public */,
      45,    0,  221,    2, 0x0a,   40 /* Public */,
      46,    1,  222,    2, 0x0a,   41 /* Public */,
      46,    0,  225,    2, 0x2a,   43 /* Public | MethodCloned */,
      48,    1,  226,    2, 0x0a,   44 /* Public */,

 // signals: parameters
    QMetaType::Void, 0x80000000 | 3,    4,
    QMetaType::Void, QMetaType::Bool,    6,
    QMetaType::Void, QMetaType::Bool,    8,
    QMetaType::Void, 0x80000000 | 10,   11,
    QMetaType::Void, 0x80000000 | 13,   14,
    QMetaType::Void, QMetaType::QImage,   16,
    QMetaType::Void, 0x80000000 | 18,   19,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,   21,   22,
    QMetaType::Void, 0x80000000 | 24,   25,
    QMetaType::Void, QMetaType::QString, QMetaType::QImage,   27,   28,
    QMetaType::Void, QMetaType::QString,   30,
    QMetaType::Void, QMetaType::QString,   32,
    QMetaType::Void, QMetaType::QString,   34,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   37,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   43,   44,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   47,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   47,

       0        // eod
};

Q_CONSTINIT const QMetaObject orc::CameraSessionManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_ZN3orc20CameraSessionManagerE.offsetsAndSizes,
    qt_meta_data_ZN3orc20CameraSessionManagerE,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_tag_ZN3orc20CameraSessionManagerE_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<CameraSessionManager, std::true_type>,
        // method 'stateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<orc::ConnectionState, std::false_type>,
        // method 'liveViewStateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'busyStateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'camerasDetected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QList<orc::CameraDeviceInfo> &, std::false_type>,
        // method 'activeDeviceChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const orc::CameraDeviceInfo &, std::false_type>,
        // method 'liveViewFrameReady'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QImage &, std::false_type>,
        // method 'parametersUpdated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QList<orc::CameraParameter> &, std::false_type>,
        // method 'transferProgressChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'imageCaptured'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const orc::CaptureResult &, std::false_type>,
        // method 'captureSaved'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QImage &, std::false_type>,
        // method 'captureSaveFailed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'errorOccurred'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'logMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'detectCameras'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'connectToCamera'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'connectToCamera'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'disconnectCamera'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'startLiveView'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'stopLiveView'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'refreshParameters'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'setParameter'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'triggerAutofocus'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'triggerShutter'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'triggerShutter'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'setCaptureDirectory'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>
    >,
    nullptr
} };

void orc::CameraSessionManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<CameraSessionManager *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->stateChanged((*reinterpret_cast< std::add_pointer_t<orc::ConnectionState>>(_a[1]))); break;
        case 1: _t->liveViewStateChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 2: _t->busyStateChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->camerasDetected((*reinterpret_cast< std::add_pointer_t<QList<orc::CameraDeviceInfo>>>(_a[1]))); break;
        case 4: _t->activeDeviceChanged((*reinterpret_cast< std::add_pointer_t<orc::CameraDeviceInfo>>(_a[1]))); break;
        case 5: _t->liveViewFrameReady((*reinterpret_cast< std::add_pointer_t<QImage>>(_a[1]))); break;
        case 6: _t->parametersUpdated((*reinterpret_cast< std::add_pointer_t<QList<orc::CameraParameter>>>(_a[1]))); break;
        case 7: _t->transferProgressChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 8: _t->imageCaptured((*reinterpret_cast< std::add_pointer_t<orc::CaptureResult>>(_a[1]))); break;
        case 9: _t->captureSaved((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QImage>>(_a[2]))); break;
        case 10: _t->captureSaveFailed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 11: _t->errorOccurred((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 12: _t->logMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 13: _t->detectCameras(); break;
        case 14: _t->connectToCamera((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 15: _t->connectToCamera(); break;
        case 16: _t->disconnectCamera(); break;
        case 17: _t->startLiveView(); break;
        case 18: _t->stopLiveView(); break;
        case 19: _t->refreshParameters(); break;
        case 20: _t->setParameter((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 21: _t->triggerAutofocus(); break;
        case 22: _t->triggerShutter((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 23: _t->triggerShutter(); break;
        case 24: _t->setCaptureDirectory((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 0:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< orc::ConnectionState >(); break;
            }
            break;
        case 3:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<orc::CameraDeviceInfo> >(); break;
            }
            break;
        case 4:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< orc::CameraDeviceInfo >(); break;
            }
            break;
        case 6:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<orc::CameraParameter> >(); break;
            }
            break;
        case 8:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< orc::CaptureResult >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _q_method_type = void (CameraSessionManager::*)(orc::ConnectionState );
            if (_q_method_type _q_method = &CameraSessionManager::stateChanged; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(bool );
            if (_q_method_type _q_method = &CameraSessionManager::liveViewStateChanged; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 1;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(bool );
            if (_q_method_type _q_method = &CameraSessionManager::busyStateChanged; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 2;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(const QList<orc::CameraDeviceInfo> & );
            if (_q_method_type _q_method = &CameraSessionManager::camerasDetected; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 3;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(const orc::CameraDeviceInfo & );
            if (_q_method_type _q_method = &CameraSessionManager::activeDeviceChanged; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 4;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(const QImage & );
            if (_q_method_type _q_method = &CameraSessionManager::liveViewFrameReady; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 5;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(const QList<orc::CameraParameter> & );
            if (_q_method_type _q_method = &CameraSessionManager::parametersUpdated; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 6;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(int , const QString & );
            if (_q_method_type _q_method = &CameraSessionManager::transferProgressChanged; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 7;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(const orc::CaptureResult & );
            if (_q_method_type _q_method = &CameraSessionManager::imageCaptured; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 8;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(const QString & , const QImage & );
            if (_q_method_type _q_method = &CameraSessionManager::captureSaved; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 9;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(const QString & );
            if (_q_method_type _q_method = &CameraSessionManager::captureSaveFailed; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 10;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(const QString & );
            if (_q_method_type _q_method = &CameraSessionManager::errorOccurred; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 11;
                return;
            }
        }
        {
            using _q_method_type = void (CameraSessionManager::*)(const QString & );
            if (_q_method_type _q_method = &CameraSessionManager::logMessage; *reinterpret_cast<_q_method_type *>(_a[1]) == _q_method) {
                *result = 12;
                return;
            }
        }
    }
}

const QMetaObject *orc::CameraSessionManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *orc::CameraSessionManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ZN3orc20CameraSessionManagerE.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int orc::CameraSessionManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 25)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 25;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 25)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 25;
    }
    return _id;
}

// SIGNAL 0
void orc::CameraSessionManager::stateChanged(orc::ConnectionState _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}

// SIGNAL 1
void orc::CameraSessionManager::liveViewStateChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void orc::CameraSessionManager::busyStateChanged(bool _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}

// SIGNAL 3
void orc::CameraSessionManager::camerasDetected(const QList<orc::CameraDeviceInfo> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 3, _a);
}

// SIGNAL 4
void orc::CameraSessionManager::activeDeviceChanged(const orc::CameraDeviceInfo & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 4, _a);
}

// SIGNAL 5
void orc::CameraSessionManager::liveViewFrameReady(const QImage & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 5, _a);
}

// SIGNAL 6
void orc::CameraSessionManager::parametersUpdated(const QList<orc::CameraParameter> & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 6, _a);
}

// SIGNAL 7
void orc::CameraSessionManager::transferProgressChanged(int _t1, const QString & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 7, _a);
}

// SIGNAL 8
void orc::CameraSessionManager::imageCaptured(const orc::CaptureResult & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 8, _a);
}

// SIGNAL 9
void orc::CameraSessionManager::captureSaved(const QString & _t1, const QImage & _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))), const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t2))) };
    QMetaObject::activate(this, &staticMetaObject, 9, _a);
}

// SIGNAL 10
void orc::CameraSessionManager::captureSaveFailed(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void orc::CameraSessionManager::errorOccurred(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// SIGNAL 12
void orc::CameraSessionManager::logMessage(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 12, _a);
}
QT_WARNING_POP
