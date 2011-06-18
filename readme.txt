--------------------------------------------------------------------------------
--------------------------------------------------------------------------------
This package is not an end-user distribution. It is intended only for C/C++
developers. There are no executables, docs, etc. It contains only the source
and project files necessary to build the JauntePE executables and runtimes,
and to set up the JauntePE end-user web site.

No testing of any kind was done on any of the builds other than those produced
with VC++ 6.0. The only testing done for those builds was with the executables
included in the JPE 0.6.0 "nightly" distros. No guarantees of any kind are made
for any of the builds.

--------------------------------------------------------------------------------
- VC++ 6.0 usage
  - use the JauntePE MS VC++ 6 Workspace found in JauntePE\Projects\VC06
  - STLport 5.1.5 is used as a replacement for all of VC's STL functionality
  - the Include directory list order is as follows (first to last)
    - stlport directory for STLport
    - include directory for August 2004 MS Platform SDK (aka Windows XP SP2 SDK)
    - include directory for May 2002 MS Platform SDK
    - the normal VC++ 6.0 include directories
  - the Lib directory list order is as follows (first to last)
    - lib directory for May 2002 MS Platform SDK
    - lib directory for August 2004 MS Platform SDK
    - the normal VC++ 6.0 lib directories
  - gringoloco has indicated that it's also possible to just use the Microsoft
    Platform SDK for Windows Server 2003 R2, which is still available from
    Microsoft as of this writing, instead of the above 2 mentioned SDKs

--------------------------------------------------------------------------------
- Visual C++ 2008 Express SP1 usage
  - use the JauntePE MS Visual Studio solution found in JauntePE\Projects\VC08
  - STLport 5.1.5 maybe be optionally used as a replacement for all of VC's STL
    functionality, but is not required, except as noted below
  - the linker output 6 unresolved external symbol __imp___CrtDbgReportW errors
    for the JauntePE - DebugU build - there are 14 .cpp sources - no other build
    generated this error - I have no clue why the reference is unresolved other
    than it is associated with the use of the MS supplied STL, since including
    the STLport\stlport directory (first) does not generate the errors

--------------------------------------------------------------------------------
- Visual C++ 2010 Express usage
  - use the JauntePE MS Visual Studio solution found in JauntePE\Projects\VC10
  - STLport 5.1.5 maybe be optionally used as a replacement for all of VC's STL
    functionality, but is not required, except as noted below
  - the linker output 6 unresolved external symbol __imp___CrtDbgReportW errors
    for the JauntePE - DebugU build - there are 14 .cpp sources - no other build
    generated this error - I have no clue why the reference is unresolved other
    than it is associated with the use of the MS supplied STL, since including
    the STLport\stlport directory (first) does not generate the errors

NOTE: The VC10 project is no longer up-to-date with regards to the list of files
      that need to be compiled. I can no longer modify the project since I do
      not wish to register with MS just to get use back for an IDE that I do not
      use outside of this project. The VC08 project is up-to-date, however, so
      you should be able to use it to come up with the list of required files.

--------------------------------------------------------------------------------
- Code::Block 10.05 usage
  - only tested using the distributed mingw32 files and gcc build tools
  - use the JauntePE Code::Block workspace found in JauntePE\Projects\CB10
  - STLport 5.1.5 should be used as a replacement for gcc's STL implementation
  - only the diStorm3, JauntePE, jauntePErt, and JPEPortable projects are usable
  - All built executables are considerably larger than their VC++ counterparts
  - Using STLport will produce the smallest executables, but will generate a
    number of "might be used uninitialized in this function" warnings
  - the built JauntePE executable requires the unzip32.dll in its directory
    in order to load and run (the ld tool has no delay loading capability)
