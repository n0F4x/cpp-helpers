#pragma once

#ifndef __has_cpp_attribute
  #define nfh_lifetimebound
#elif __has_cpp_attribute(lifetimebound)
  #define nfh_lifetimebound [[lifetimebound]]
#elif __has_cpp_attribute(msvc::lifetimebound)
  #define nfh_lifetimebound [[msvc::lifetimebound]]
#elif __has_cpp_attribute(clang::lifetimebound)
  #define nfh_lifetimebound [[clang::lifetimebound]]
#else
  #define nfh_lifetimebound
#endif
