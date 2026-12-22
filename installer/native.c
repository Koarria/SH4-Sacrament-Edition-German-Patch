#include <stddef.h>
#include "core.h"
typedef void *H;
typedef unsigned long long U64;
typedef unsigned short W;
#define BAD ((H)(-1LL))
#define INVALID 0xffffffffU
#define R 0x80000000U
#define WRT 0x40000000U
#define NONREG 0x410U
#define MAXP 260
__attribute__((section(".iat"),used,aligned(8))) volatile U64 win_iat[53]={1};
#define API(i,n,ret,args) typedef ret (*F##n) args
API(0,GetStdHandle,H,(u32)); API(1,WriteConsoleW,int,(H,const void*,u32,u32*,void*));
API(2,ReadConsoleW,int,(H,void*,u32,u32*,void*)); API(3,ExitProcess,void,(u32));
API(4,GetFullPathNameW,u32,(const wchar_t*,u32,wchar_t*,wchar_t**));
API(5,GetFileAttributesW,u32,(const wchar_t*)); API(6,CreateDirectoryW,int,(const wchar_t*,void*));
API(7,CreateFileW,H,(const wchar_t*,u32,u32,void*,u32,u32,H));
API(8,GetFileInformationByHandle,int,(H,u32*)); API(9,ReadFile,int,(H,void*,u32,u32*,void*));
API(10,WriteFile,int,(H,const void*,u32,u32*,void*)); API(11,CloseHandle,int,(H));
API(12,FlushFileBuffers,int,(H)); API(13,MoveFileExW,int,(const wchar_t*,const wchar_t*,u32));
API(14,DeleteFileW,int,(const wchar_t*)); API(15,CompareStringOrdinal,int,(const wchar_t*,int,const wchar_t*,int,int));
API(16,GetLastError,u32,(void)); API(17,GetDriveTypeW,u32,(const wchar_t*));
API(19,BCryptOpenAlgorithmProvider,int,(H*,const wchar_t*,const wchar_t*,u32));
API(20,BCryptHash,int,(H,void*,u32,const byte*,u32,byte*,u32));
API(21,BCryptCloseAlgorithmProvider,int,(H,u32));
#define CALL(i,n) ((F##n)win_iat[i])
static H in,out,alg,lock=BAD;
static wchar_t game[MAXP],backup[MAXP],input[MAXP],gp[MAXP],bp[MAXP],tmp[MAXP],scratch[MAXP],manifest[512];
static byte src[MAX_FILE],dest[MAX_FILE],cur[MAX_FILE];
static int initial[NFILES],changed[NFILES];
static u32 slen(const wchar_t *s){u32 n=0;while(s[n])n++;return n;}
static void scopy(wchar_t*d,const wchar_t*s){while((*d++=*s++));}
static void scat(wchar_t*d,const wchar_t*s){scopy(d+slen(d),s);}
static void join(wchar_t*d,const wchar_t*r,const wchar_t*n){scopy(d,r);scat(d,L"\\");scat(d,n);}
#ifdef GUI
static void say(const wchar_t*s);
#else
static void say(const wchar_t*s){u32 n;CALL(1,WriteConsoleW)(out,s,slen(s),&n,0);}
#endif
static void line(const wchar_t*s){say(s);say(L"\r\n");}
static int read_line(void){u32 n=0;input[0]=0;if(!CALL(2,ReadConsoleW)(in,input,MAXP-1,&n,0)||n>=MAXP-1)return 0;while(n&&(input[n-1]==10||input[n-1]==13))n--;input[n]=0;return 1;}
static int digest(const byte*b,u32 n,byte*h){return CALL(20,BCryptHash)(alg,0,0,b,n,h,32)==0;}
static int dir(const wchar_t*p){u32 a=CALL(5,GetFileAttributesW)(p);return a!=INVALID&&(a&NONREG)==0x10;}
static int path_dirs(const wchar_t*p,int last){u32 n=slen(p);if(n<3||n>=MAXP)return 0;scopy(scratch,p);for(u32 i=3;i<n;i++)if(scratch[i]=='\\'){scratch[i]=0;int ok=dir(scratch);scratch[i]='\\';if(!ok)return 0;}return !last||dir(scratch);}
static int normalize(wchar_t*d){wchar_t *p=input;u32 n=slen(p);if(n>=2&&p[0]=='"'&&p[n-1]=='"'){p[n-1]=0;p++;}if(!p[0]||p[1]!=':'||p[2]!='\\')return 0;for(u32 i=3;p[i];i++)if(p[i]==':'||p[i]=='/'||p[i]=='*'||p[i]=='?'||p[i]=='"'||p[i]=='<'||p[i]=='>'||p[i]=='|')return 0;
 n=CALL(4,GetFullPathNameW)(p,MAXP,d,0);if(n<4||n>185)return 0;if(d[n-1]=='\\')d[--n]=0;
 for(u32 i=3;i<=n;i++)if((d[i]=='\\'||!d[i])&&(d[i-1]==' '||d[i-1]=='.'))return 0;
 wchar_t drive[4]={d[0],':','\\',0};return CALL(17,GetDriveTypeW)(drive)==3;
}
static int within(const wchar_t*a,const wchar_t*b){u32 n=slen(a);return slen(b)>=n&&CALL(15,CompareStringOrdinal)(a,n,b,n,1)==2&&(b[n]==0||b[n]=='\\');}
static int handle_ok(H h,u32 *size){u32 f[13];if(!CALL(8,GetFileInformationByHandle)(h,f)||f[0]&NONREG||f[8]||f[10]!=1||f[9]>MAX_FILE)return 0;*size=f[9];return 1;}
static int readfile(const wchar_t*p,byte*b,u32*n){if(!path_dirs(p,0))return 0;H h=CALL(7,CreateFileW)(p,R,1,0,3,0x00200000,0);if(h==BAD)return 0;u32 actual=0;int ok=handle_ok(h,n)&&CALL(9,ReadFile)(h,b,*n,&actual,0)&&actual==*n;CALL(11,CloseHandle)(h);return ok;}
static int createfile(const wchar_t*p,const byte*b,u32 n){if(!path_dirs(p,0))return 0;H h=CALL(7,CreateFileW)(p,WRT,0,0,1,0x80,0);if(h==BAD)return 0;u32 actual=0;int ok=CALL(10,WriteFile)(h,b,n,&actual,0)&&actual==n&&CALL(12,FlushFileBuffers)(h);CALL(11,CloseHandle)(h);if(!ok)CALL(14,DeleteFileW)(p);return ok;}
static int state(int i,const wchar_t*p){u32 n;const Recipe*r=&recipes[i];if(!readfile(p,cur,&n))return -1;if(identity(cur,n,r->source_size,r->source_sha))return 0;if(identity(cur,n,r->target_size,r->target_sha))return 1;return -1;}
static void paths(int i){join(gp,game,recipes[i].name);join(bp,backup,recipes[i].name);}
static int verify_backup(int i){u32 n;return readfile(bp,src,&n)&&identity(src,n,recipes[i].source_size,recipes[i].source_sha);}
static int prepare(int i,int to){if(!verify_backup(i))return 0;return !to||apply_recipe(&recipes[i],src,recipes[i].source_size,dest);}
static int replace(int i,int from,int to){
 const Recipe*r=&recipes[i];if(!prepare(i,to))return 0;
 if(state(i,gp)!=from)return 0;
 scopy(tmp,gp);scat(tmp,L".sh4-de-0264.tmp");
 const byte*b=to?dest:src;u32 n=to?r->target_size:r->source_size;
 if(!createfile(tmp,b,n))return 0;
 if(state(i,tmp)!=to||state(i,gp)!=from){CALL(14,DeleteFileW)(tmp);return 0;}
 if(!CALL(13,MoveFileExW)(tmp,gp,9)){CALL(14,DeleteFileW)(tmp);return 0;}
 changed[i]=1;return state(i,gp)==to;
}
static int report(const wchar_t*m,const wchar_t*p){say(m);line(p);return 0;}
static int operation(int mode){
 if(!path_dirs(game,1))return report(L"Ungültiger Spielordner: ",game);
 if(mode!=1){
  if(within(game,backup)||within(backup,game)||!path_dirs(backup,mode==3))return report(L"Ungültiger Sicherungsordner: ",backup);
  join(gp,game,L".sh4-de-0264.lock");lock=CALL(7,CreateFileW)(gp,WRT,0,0,4,0x00200000,0);
  u32 n;if(lock==BAD||!handle_ok(lock,&n))return report(L"Installationssperre nicht verfügbar: ",gp);
 }
 line(L"Prüfe alle 44 Dateien ...");
 int allSource=1,allTarget=1;
 for(int i=0;i<NFILES;i++){paths(i);initial[i]=state(i,gp);if(initial[i]<0)return report(L"Datei fehlt oder Version stimmt nicht: ",gp);if(initial[i])allSource=0;else allTarget=0;if(mode==2&&initial[i]==0&&!apply_recipe(&recipes[i],cur,recipes[i].source_size,dest))return report(L"Patchprüfung gescheitert: ",gp);}
 if(mode==1){line(allSource?L"44/44 Originaldateien passend. Installation möglich.":allTarget?L"44/44 Dateien bereits übersetzt.":L"Gemischter Zustand (Original/Übersetzung). Bitte wiederherstellen.");return 1;}
 if(mode==2&&!allSource){line(L"Installation nur mit unveränderten Mod-Dateien. Erst alte Übersetzung wiederherstellen.");return 0;}
 scopy(manifest,L"SH4-DE-0264\r\n" RECIPE_HASH L"\r\n");scat(manifest,game);
 join(bp,backup,L"SH4_DE_0264.manifest");
 u32 msize=(slen(manifest)+1)*2,n;
 if(mode==2){
  if(!CALL(6,CreateDirectoryW)(backup,0))return report(L"Sicherung muss ein neuer Ordner sein: ",backup);
  join(bp,backup,L"SH4Lab_Items");if(!CALL(6,CreateDirectoryW)(bp,0))return 0;
  join(bp,backup,L"data");if(!CALL(6,CreateDirectoryW)(bp,0))return 0;
  line(L"Sichere alle Originaldateien ...");
  for(int i=0;i<NFILES;i++){paths(i);if(state(i,gp)!=0||!createfile(bp,cur,recipes[i].source_size))return report(L"Sicherung fehlgeschlagen: ",bp);}
  for(int i=0;i<NFILES;i++){paths(i);if(!verify_backup(i))return report(L"Sicherung defekt: ",bp);}
  join(bp,backup,L"SH4_DE_0264.manifest");if(!createfile(bp,(byte*)manifest,msize))return report(L"Sicherungsmanifest fehlgeschlagen: ",bp);
 } else if(!readfile(bp,cur,&n)||n!=msize||!equal_bytes(cur,(byte*)manifest,n))return report(L"Falsche Sicherung oder anderer Spielpfad: ",bp);
 for(int i=0;i<NFILES;i++){paths(i);if(!verify_backup(i))return report(L"Sicherung fehlt oder ist verändert: ",bp);}
 int to=mode==2;
 line(to?L"Installiere Übersetzung ...":L"Stelle Originale wieder her ...");
 for(int i=0;i<NFILES;i++){if(initial[i]==to)continue;paths(i);if(!replace(i,initial[i],to)){
  report(L"Fehler beim Schreiben: ",gp);line(L"Versuche Rücknahme der bisherigen Änderungen ...");
  int good=1;for(int j=i;j>=0;j--)if(changed[j]){paths(j);if(!replace(j,to,initial[j])){report(L"Rücknahme NICHT möglich: ",gp);good=0;}}
  line(good?L"Änderungen zurückgenommen. Sicherung behalten.":L"Rücknahme unvollständig! Sicherung behalten, Spiel nicht starten.");return 0;
 }}
 for(int i=0;i<NFILES;i++){paths(i);if(state(i,gp)!=to)return report(L"Abschlussprüfung fehlgeschlagen: ",gp);}
 line(to?L"44/44 Dateien geprüft. Installation erfolgreich!":L"44/44 Originale wiederhergestellt.");
 if(to)line(L"Im Spiel Deutsch auswählen. Dies ist eine Testversion.");
 return 1;
}
#ifdef GUI
#include "gui.h"
#else
void entry(void){
 in=CALL(0,GetStdHandle)((u32)-10);out=CALL(0,GetStdHandle)((u32)-11);
 line(L"SH4 Sacrament Edition - Deutsch 0.265.0 (TEST)");
 line(L"Spiel und Mod-Launcher vor der Installation schließen.");
 line(L"1 = Prüfen (ohne Änderungen)\r\n2 = Installieren\r\n3 = Wiederherstellen");
 int ok=0,mode=0;
 if(!read_line()||slen(input)!=1||input[0]<'1'||input[0]>'3')goto done;
 mode=input[0]-'0';
 line(L"Vollständiger Pfad zum Spielordner (mit d3d8.dll und SH4Lab_Items):");
 if(!read_line()||!normalize(game)){line(L"Pfad ungültig (lokales Laufwerk, maximal 185 Zeichen).");goto done;}
 if(mode!=1){
  scopy(backup,game);scat(backup,L"_Deutsch_Backup_0264");
  say(L"Sicherungsordner: ");line(backup);
  line(L"Enter = diesen Pfad verwenden, oder anderen absoluten Pfad eingeben:");
  if(!read_line())goto done;if(input[0]&&!normalize(backup)){line(L"Ungültiger Sicherungspfad.");goto done;}
  line(L"Fortfahren? J = Ja, alles andere = Abbrechen.");
  if(!read_line()||slen(input)!=1||(input[0]!='J'&&input[0]!='j'))goto done;
 }
 if(CALL(19,BCryptOpenAlgorithmProvider)(&alg,L"SHA256",0,0)!=0){line(L"SHA-256 nicht verfügbar.");goto done;}
 ok=operation(mode);CALL(21,BCryptCloseAlgorithmProvider)(alg,0);
 done:
 if(lock!=BAD)CALL(11,CloseHandle)(lock);
 if(!ok)line(L"Nicht erfolgreich abgeschlossen. Hinweise oben beachten.");
 line(L"Enter zum Schließen.");read_line();CALL(3,ExitProcess)(ok?0:1);
}

#endif
