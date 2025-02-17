/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: prepare filesystem
 */

#include <fstream>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include "prepare_filesystem.h"

namespace android {
namespace init {

void prepare_filesystem() {
    struct stat buffer;
    if (lstat("/etc", &buffer) == 0 && (!S_ISLNK(buffer.st_mode))) {
        unlink("/etc/mtab");
        remove("/etc");
        symlink("/system/etc", "/etc");
    }
}

}  // namespace init
}  // namespace android