#ifndef __ANDROID_VAMEM_H__
#define __ANDROID_VAMEM_H__

#include <sys/cdefs.h>
#include <sys/types.h>

__BEGIN_DECLS

int init_vamem_monitor();

int register_vamem_monitor(int epollfd, int fd, void* data);

int unregister_vamem_monitor(int epollfd, int fd);

void destroy_vamem_monitor(int fd);

__END_DECLS

#endif  // __ANDROID_VAMEM_H__