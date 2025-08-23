#ifndef APPCTRL_H
#define APPCTRL_H

#include <stdio.h>
#include <vector>
#include <algorithm>

namespace appctrl {

#define HELP_APPCTRL "usage: appctrl [start] [install] [uninstall] [clear]\n\
       appctrl start PACKAGE_NAME ACTIVITY_NAME\n\
       appctrl install PACKAGE_NAME\n\
       appctrl uninstall PACKAGE_NAME\n\
       appctrl applyConfig CONFIG_PACKAGE_NAME\n\
       appctrl clear\n\n\
       This appctrl offer commands to control shareApp and configPackage\n\n"

#define SHARE_APP_INSTALLED 1

int clear();

int uninstall(const char *package_name);

int preinstall(const char *package_name, const char *bind_data);

int install(const char *package_name);

int clean(const char *package_name_old, const char *package_name_new);

int applyConfig(const char *package_name);

} // end namespace appctrl

#endif