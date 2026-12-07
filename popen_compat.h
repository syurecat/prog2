#ifndef GNUPLOT_COMPAT_H
#define GNUPLOT_COMPAT_H

#ifdef _WIN32
#define popen  _popen
#define pclose _pclose
#endif

#endif