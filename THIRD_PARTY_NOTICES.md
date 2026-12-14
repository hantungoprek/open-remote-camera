# Third-Party Notices

Open Remote Camera is licensed under the Apache License, Version 2.0 (see `LICENSE`).
This project links against the following open-source libraries at build/runtime:

## Qt 6 (QtCore, QtGui, QtWidgets, QtTest)
- **Version tested:** 6.8.3
- **License:** GNU Lesser General Public License v3.0 (LGPLv3) / GPLv3 (open-source edition)
- **Usage:** Dynamically linked. Users may replace or relink the Qt 6 shared libraries in packaged distributions in accordance with LGPLv3 requirements.
- **Project:** https://www.qt.io/

## libgphoto2
- **Version tested:** 2.5.34
- **License:** GNU Lesser General Public License v2.1 or later (LGPL-2.1-or-later)
- **Usage:** Dynamically linked via `pkg-config` (`libgphoto2`, `libgphoto2_port`).
- **Project:** http://www.gphoto.org/

## libusb / libusb-compat / libexif (transitive dependencies of libgphoto2)
- **License:** LGPL-2.1-or-later
- **Usage:** Dynamically linked by `libgphoto2` on target systems.

## Trademark Notice
Canon and EOS are trademarks of Canon Inc. Open Remote Camera is an independent open-source project and is not affiliated with, endorsed by, or sponsored by Canon Inc.
