#pragma once

#include "base/dbus.h"

#include <cstdint>
#include <string>

class SettingsPortal
{
public:
    // `servicesConfig` is dot-services' settings file, read once for
    // the dark mode until the live value arrives.
    SettingsPortal(dot::base::dbus::Connection *bus, const std::string &servicesConfig);

    bool publish();

    uint32_t version() const { return 1; }

private:
    void readAll(dot::base::dbus::MethodCall &call) const;
    void read(dot::base::dbus::MethodCall &call) const;
    void setDarkMode(bool darkMode);
    void refreshAppearance();

    dot::base::dbus::Connection *m_bus;
    dot::base::dbus::Object m_object;
    dot::base::dbus::Proxy m_appearance;
    dot::base::dbus::Match m_darkModeChanged;
    dot::base::dbus::NameWatch m_appearanceOwner;
    dot::base::dbus::PendingCall m_refresh;
    uint32_t m_colorScheme = 2;
};
