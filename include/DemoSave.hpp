#pragma once
namespace ezbasic {
inline constexpr char DemoSaveCommand[] = R"cmd(PRGEDIT 0:C$="":FOR I=0 TO PRGSIZE(0)-1:C$=C$+PRGGET$() :NEXT:SAVEV "TXT:NS2",C$)cmd";
}
