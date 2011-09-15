
TestCmdUse is made up of a bat and a cmd script file to test whether JPE
launched bat and cmd script files can be portablized correctly.

This test may also be used to verify that on 64 bit Windows versions, the
bitness of the subsequently created cmd.exe process depends upon the bitness of
the JPE launcher used to execute the script.

- Testing bat and cmd script use portablization -

o using the attached 067 "nightly" archive's contents
o start JauntePE
o select "Edit->Package Settings" from the main menu
o switch to the "Special Folders" tab
o locate the "Windows System" entry(s) and see what the "System Path" is
  - on 32 bit Windows, this path should be similar to C:\Windows\system32
  - on 64 bit Windows, this path should be similar to C:\Windows\sysWow64
o "Cancel" out of that window

o switch to the "Package Contents" tab
o right click and select "Add Desktop"
o use the contents window's combo box to switch to the "User Desktop" folder
o drag-n-drop the testBat.bat and testCmd.cmd files from your file manager's
  contents window into the JauntePE gui's "User Desktop" contents window (these
  files are located in the JauntePE main folder's Samples\TestCmdUse" folder)

o right click on the "testBat.bat" file icon and select "Add Launcher"
o switch to the "Package" tab if the content tree list is currently displayed
o left click on the "Windows Command Processor Portable" "Available Launchers"
  icon to portably run the testBat.bat script
  o 2 command (cmd) windows should popup
  o in the one labeled "Username Test4"
    o verify that its current directory is your current Windows user's normal
      "Desktop" folder path
    o verify that it just executed a copy command from that folder to your
      current Window's normal "Program Files" folder path
    o type "dir" (w/o the quotes) and press Enter
      o you should see a list of all of the folders and files in your current
        Windows user's normal "Desktop" folder path, plus 2 additional entries
        for the JPE package's portable Desktop's testBat.bat and testCmd.cmd
        files
    o type "exit" (w/o the quotes) and press Enter to close down that cmd window
  o in the remaining cmd window
    o press Enter to close down that cmd window
o switch back to the JauntePE gui window's "Package Contents" tab
o use the contents window's combo box to switch to the "Program Files" folder
o verify that it contains 5 testBatX.bat files, numbered from 1 through 5

o use the contents window's combo box to switch to the "User Desktop" folder
o perform the same sequence of steps as above, but this time for testCmd.cmd
