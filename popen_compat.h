#ifndef POPEN_COMPAT_H
#define POPEN_COMPAT_H

#ifdef _WIN32
#define popen  _popen
#define pclose _pclose
#endif

#endif