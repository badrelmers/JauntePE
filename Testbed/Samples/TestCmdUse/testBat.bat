for   %%I in (%0) do set myfnm=%%~nI
for   %%I in (%0) do set myext=%%~xI

set   pfdir=%ProgramFiles%

copy  %myfnm%%myext% "%pfdir%\%myfnm%1%myext%"
echo  copy %myfnm%%myext% "%pfdir%\%myfnm%3%myext%" > "%pfdir%\%myfnm%2%myext%"
call  "%pfdir%\%myfnm%2%myext%"
echo  copy %myfnm%%myext% "%pfdir%\%myfnm%5%myext%" > "%pfdir%\%myfnm%4%myext%"
start "Test4" /WAIT "%pfdir%\%myfnm%4%myext%"
pause
