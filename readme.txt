
- This package is not an end-user distribution. It is intended only for
  developers. There are no executables, docs, etc. It contains only the source
  and project files necessary to build the JauntePE executables and runtimes,
  and to setup the JauntePE end-user web site.

- VC++ 6.0 build external libraries usage -
  - STLport 5.1.5 is used as a replacement for all of VC's STL functionality
  - The Include directory list order is as follows (first to last)
    - stlport directory for STLport
    - include directory for August 2004 MS Platform SDK (aka Windows XP SP2 SDK)
    - include directory for May 2002 MS Platform SDK
    - the normal VC++ 6.0 include directories
  - The Lib directory list order is as follows (first to last)
    - lib directory for May 2002 MS Platform SDK
    - lib directory for August 2004 MS Platform SDK
    - the normal VC++ 6.0 lib directories
