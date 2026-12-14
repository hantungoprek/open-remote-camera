/****************************************************************************
** Meta object code from reading C++ file 'MainWindow.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.8.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/ui/MainWindow.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'MainWindow.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN3orc10MainWindowE_t {};
} // unnamed namespace


#ifdef QT_MOC_HAS_STRINGDATA
static constexpr auto qt_meta_stringdata_ZN3orc10MainWindowE = QtMocHelpers::stringData(
    "orc::MainWindow",
    "onDetectClicked",
    "",
    "onConnectToggleClicked",
    "onLiveViewToggleClicked",
    "onZoomComboChanged",
    "index",
    "onMagnifierToggled",
    "checked",
    "onFullscreenToggleRequested",
    "onExitFullscreenRequested",
    "onBrowseFolderClicked",
    "onOpenFolderClicked",
    "onToggleControlRail",
    "onToggleLogClicked",
    "onShutterClicked",
    "onAutofocusClicked",
    "onRefreshParamsClicked",
    "onParameterComboChanged",
    "key",
    "QComboBox*",
    "combo",
    "onCamerasDetected",
    "QList<orc::CameraDeviceInfo>",
    "cameras",
    "onStateChanged",
    "orc::ConnectionState",
    "state",
    "onLiveViewStateChanged",
    "active",
    "onBusyStateChanged",
    "busy",
    "onActiveDeviceChanged",
    "orc::CameraDeviceInfo",
    "device",
    "onParametersUpdated",
    "QList<orc::CameraParameter>",
    "parameters",
    "onTransferProgressChanged",
    "percent",
    "statusText",
    "onCaptureSaved",
    "savedPath",
    "thumbnail",
    "onCaptureSaveFailed",
    "errorMessage",
    "onErrorOccurred",
    "message",
    "onLogMessage",
    "entry"
);
#else  // !QT_MOC_HAS_STRINGDATA
#error "qtmochelpers.h not found or too old."
#endif // !QT_MOC_HAS_STRINGDATA

Q_CONSTINIT static const uint qt_meta_data_ZN3orc10MainWindowE[] = {

 // content:
      12,       // revision
       0,       // classname
       0,    0, // classinfo
      26,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,  170,    2, 0x08,    1 /* Private */,
       3,    0,  171,    2, 0x08,    2 /* Private */,
       4,    0,  172,    2, 0x08,    3 /* Private */,
       5,    1,  173,    2, 0x08,    4 /* Private */,
       7,    1,  176,    2, 0x08,    6 /* Private */,
       9,    0,  179,    2, 0x08,    8 /* Private */,
      10,    0,  180,    2, 0x08,    9 /* Private */,
      11,    0,  181,    2, 0x08,   10 /* Private */,
      12,    0,  182,    2, 0x08,   11 /* Private */,
      13,    0,  183,    2, 0x08,   12 /* Private */,
      14,    0,  184,    2, 0x08,   13 /* Private */,
      15,    0,  185,    2, 0x08,   14 /* Private */,
      16,    0,  186,    2, 0x08,   15 /* Private */,
      17,    0,  187,    2, 0x08,   16 /* Private */,
      18,    2,  188,    2, 0x08,   17 /* Private */,
      22,    1,  193,    2, 0x08,   20 /* Private */,
      25,    1,  196,    2, 0x08,   22 /* Private */,
      28,    1,  199,    2, 0x08,   24 /* Private */,
      30,    1,  202,    2, 0x08,   26 /* Private */,
      32,    1,  205,    2, 0x08,   28 /* Private */,
      35,    1,  208,    2, 0x08,   30 /* Private */,
      38,    2,  211,    2, 0x08,   32 /* Private */,
      41,    2,  216,    2, 0x08,   35 /* Private */,
      44,    1,  221,    2, 0x08,   38 /* Private */,
      46,    1,  224,    2, 0x08,   40 /* Private */,
      48,    1,  227,    2, 0x08,   42 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,    6,
    QMetaType::Void, QMetaType::Bool,    8,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, 0x80000000 | 20,   19,   21,
    QMetaType::Void, 0x80000000 | 23,   24,
    QMetaType::Void, 0x80000000 | 26,   27,
    QMetaType::Void, QMetaType::Bool,   29,
    QMetaType::Void, QMetaType::Bool,   31,
    QMetaType::Void, 0x80000000 | 33,   34,
    QMetaType::Void, 0x80000000 | 36,   37,
    QMetaType::Void, QMetaType::Int, QMetaType::QString,   39,   40,
    QMetaType::Void, QMetaType::QString, QMetaType::QImage,   42,   43,
    QMetaType::Void, QMetaType::QString,   45,
    QMetaType::Void, QMetaType::QString,   47,
    QMetaType::Void, QMetaType::QString,   49,

       0        // eod
};

Q_CONSTINIT const QMetaObject orc::MainWindow::staticMetaObject = { {
    QMetaObject::SuperData::link<QMainWindow::staticMetaObject>(),
    qt_meta_stringdata_ZN3orc10MainWindowE.offsetsAndSizes,
    qt_meta_data_ZN3orc10MainWindowE,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_tag_ZN3orc10MainWindowE_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<MainWindow, std::true_type>,
        // method 'onDetectClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onConnectToggleClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onLiveViewToggleClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onZoomComboChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'onMagnifierToggled'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'onFullscreenToggleRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onExitFullscreenRequested'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onBrowseFolderClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onOpenFolderClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onToggleControlRail'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onToggleLogClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onShutterClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAutofocusClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRefreshParamsClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onParameterComboChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<QComboBox *, std::false_type>,
        // method 'onCamerasDetected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QList<orc::CameraDeviceInfo> &, std::false_type>,
        // method 'onStateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<orc::ConnectionState, std::false_type>,
        // method 'onLiveViewStateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'onBusyStateChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<bool, std::false_type>,
        // method 'onActiveDeviceChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const orc::CameraDeviceInfo &, std::false_type>,
        // method 'onParametersUpdated'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QList<orc::CameraParameter> &, std::false_type>,
        // method 'onTransferProgressChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onCaptureSaved'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QImage &, std::false_type>,
        // method 'onCaptureSaveFailed'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onErrorOccurred'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onLogMessage'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>
    >,
    nullptr
} };

void orc::MainWindow::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<MainWindow *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->onDetectClicked(); break;
        case 1: _t->onConnectToggleClicked(); break;
        case 2: _t->onLiveViewToggleClicked(); break;
        case 3: _t->onZoomComboChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 4: _t->onMagnifierToggled((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 5: _t->onFullscreenToggleRequested(); break;
        case 6: _t->onExitFullscreenRequested(); break;
        case 7: _t->onBrowseFolderClicked(); break;
        case 8: _t->onOpenFolderClicked(); break;
        case 9: _t->onToggleControlRail(); break;
        case 10: _t->onToggleLogClicked(); break;
        case 11: _t->onShutterClicked(); break;
        case 12: _t->onAutofocusClicked(); break;
        case 13: _t->onRefreshParamsClicked(); break;
        case 14: _t->onParameterComboChanged((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QComboBox*>>(_a[2]))); break;
        case 15: _t->onCamerasDetected((*reinterpret_cast< std::add_pointer_t<QList<orc::CameraDeviceInfo>>>(_a[1]))); break;
        case 16: _t->onStateChanged((*reinterpret_cast< std::add_pointer_t<orc::ConnectionState>>(_a[1]))); break;
        case 17: _t->onLiveViewStateChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 18: _t->onBusyStateChanged((*reinterpret_cast< std::add_pointer_t<bool>>(_a[1]))); break;
        case 19: _t->onActiveDeviceChanged((*reinterpret_cast< std::add_pointer_t<orc::CameraDeviceInfo>>(_a[1]))); break;
        case 20: _t->onParametersUpdated((*reinterpret_cast< std::add_pointer_t<QList<orc::CameraParameter>>>(_a[1]))); break;
        case 21: _t->onTransferProgressChanged((*reinterpret_cast< std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QString>>(_a[2]))); break;
        case 22: _t->onCaptureSaved((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast< std::add_pointer_t<QImage>>(_a[2]))); break;
        case 23: _t->onCaptureSaveFailed((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 24: _t->onErrorOccurred((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 25: _t->onLogMessage((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 15:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<orc::CameraDeviceInfo> >(); break;
            }
            break;
        case 16:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< orc::ConnectionState >(); break;
            }
            break;
        case 19:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< orc::CameraDeviceInfo >(); break;
            }
            break;
        case 20:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<orc::CameraParameter> >(); break;
            }
            break;
        }
    }
}

const QMetaObject *orc::MainWindow::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *orc::MainWindow::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_ZN3orc10MainWindowE.stringdata0))
        return static_cast<void*>(this);
    return QMainWindow::qt_metacast(_clname);
}

int orc::MainWindow::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QMainWindow::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 26)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 26;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 26)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 26;
    }
    return _id;
}
QT_WARNING_POP
