# GNOME Planner — Haiku OS Port

This is a port of [GNOME Planner](https://gitlab.gnome.org/World/planner) to the [Haiku operating system](https://www.haiku-os.org/).

## Status

Working! The app compiles and runs on Haiku R1/beta5 (x86_64).

Known limitations:
- Settings do not persist between sessions (no dconf on Haiku)
- .planner files do not auto-open from Tracker (no desktop database integration)
- App icon may not appear in the window titlebar

## Dependencies

Install via pkgman:

    pkgman install git meson ninja gcc binutils pkg_config \
        libgtk3_devel libglib2_devel libxml2_devel libxslt_devel \
        libcairo_devel libpango_devel libgdk_pixbuf_devel \
        gettext gettext_tools

## Building

    git clone https://gitlab.gnome.org/World/planner.git
    cd planner
    meson setup build --prefix=/boot/home/config/non-packaged -Dbuildtype=release
    ninja -C build
    ninja -C build install

The post-install script will fail on mime/icon/desktop database steps — this is expected and harmless.

## GSettings Schema

    mkdir -p /boot/system/non-packaged/data/glib-2.0/schemas
    cp /boot/home/config/non-packaged/data/glib-2.0/schemas/app.drey.Planner.gschema.xml \
       /boot/system/non-packaged/data/glib-2.0/schemas/
    glib-compile-schemas /boot/system/non-packaged/data/glib-2.0/schemas/

## Running

Create a launch wrapper:

    cat > /boot/home/config/non-packaged/bin/planner-launch << 'SCRIPT'
    #!/bin/sh
    export XDG_DATA_HOME=/boot/home/config/non-packaged/share
    export XDG_DATA_DIRS=/boot/system/non-packaged/data:/boot/system/data
    export PLANNER_PLUGIN_DIR=/boot/home/config/non-packaged/lib/planner/plugins
    export PLANNER_DATADIR=/boot/home/config/non-packaged/data/planner
    export LD_LIBRARY_PATH=/boot/home/config/non-packaged/lib/planner
    exec /boot/home/config/non-packaged/bin/planner "$@"
    SCRIPT
    chmod +x /boot/home/config/non-packaged/bin/planner-launch
    planner-launch

## About

Planner is a project management tool for the GNOME desktop for planning, scheduling and tracking projects using Gantt charts and Work Breakdown Structure (WBS). Projects are stored in XML files and can be exported to HTML or PDF.

Upstream: https://gitlab.gnome.org/World/planner
License: GPL v2
Ported by: chrisc30
