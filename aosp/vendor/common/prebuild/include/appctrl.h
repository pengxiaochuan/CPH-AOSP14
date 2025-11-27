#ifndef APPCTRL_H
#define APPCTRL_H

#include <stdio.h>
#include <vector>
#include <algorithm>

namespace appctrl {

#define HELP_APPCTRL "Usage:\n\
  appctrl <command> [options] [package_name]\n\n\
Available commands:\n\
  appctrl start PACKAGE_NAME                        Launch shareApp directly on the desktop.\n\
  appctrl start PACKAGE_NAME ACTIVITY_NAME          Launch shareApp directly on the desktop with ACTIVITY_NAME.\n\
  appctrl install PACKAGE_NAME                      Install shareApp.\n\
  appctrl install PACKAGE_NAME -v VERSION           Install shareApp of the specified version.\n\
  appctrl uninstall PACKAGE_NAME                    Uninstall shareApp.\n\
  appctrl applyConfig CONFIG_PACKAGE_NAME           Deploy files in the specified directory.\n\
  appctrl list                                      List all installed shareApps.\n\
  appctrl list -v                                   List all installed shareApps and their versions.\n\
  appctrl list -a                                   List all shareApps that can be installed.\n\
  appctrl list PACKAGE_NAME                         List all versions of the specified shareApp.\n\
  appctrl clear                                     Uninstall all (keep pre-installed shareApps).\n\n\
This appctrl offer commands to control shareApp and configPackage.\n\
See the home page (https://support.huaweicloud.com/bestpractice-cph/cph_bp_0041.html) for documentation.\n"

#define SHARE_APP_INSTALLED 1

int clear();

int uninstall(const char *package_name);

int preinstall(const std::vector<std::string> &extendArgs);

int install(const std::vector<std::string> &extendArgs);

int clean(const std::vector<std::string> &extendArgs);

int applyConfig(const char *package_name);

int list(const std::vector<std::string> &extendArgs, const int out);

} // end namespace appctrl

#endif