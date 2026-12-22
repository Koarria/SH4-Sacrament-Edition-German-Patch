/* Native Windows GUI. All string buffers UTF-16 (GCC -fshort-wchar). */
typedef long long LRES;
typedef LRES (*WNDPROC)(H,u32,U64,LRES);
typedef struct {u32 style; WNDPROC proc; int clsExtra,winExtra; H instance,icon,cursor,background; const wchar_t *menu,*name;} WndClass;
typedef struct {H hwnd;u32 message;U64 wp;LRES lp;u32 time;int x,y;u32 priv;} Msg;
typedef struct {H owner; const void*root; wchar_t*display; const wchar_t*title;u32 flags;void*callback;LRES param;int image;} Browse;
_Static_assert(sizeof(WndClass)==72 && offsetof(WndClass,proc)==8 && offsetof(WndClass,name)==64,"WNDCLASS");
_Static_assert(sizeof(Msg)==48 && offsetof(Msg,wp)==16 && offsetof(Msg,lp)==24,"MSG");
_Static_assert(sizeof(Browse)==64 && offsetof(Browse,callback)==40,"BROWSEINFO");
API(23,GetModuleHandleW,H,(const wchar_t*));
API(25,RegisterClassW,W,(const WndClass*));
API(26,CreateWindowExW,H,(u32,const wchar_t*,const wchar_t*,u32,int,int,int,int,H,H,H,void*));
API(27,DefWindowProcW,LRES,(H,u32,U64,LRES));
API(28,ShowWindow,int,(H,int)); API(29,UpdateWindow,int,(H));
API(30,GetMessageW,int,(Msg*,H,u32,u32)); API(31,TranslateMessage,int,(const Msg*)); API(32,DispatchMessageW,LRES,(const Msg*));
API(33,PostQuitMessage,void,(int)); API(34,SendMessageW,LRES,(H,u32,U64,LRES));
API(35,SetWindowTextW,int,(H,const wchar_t*));
API(36,MessageBoxW,int,(H,const wchar_t*,const wchar_t*,u32));
API(37,EnableWindow,int,(H,int)); API(38,DestroyWindow,int,(H)); API(39,IsDialogMessageW,int,(H,Msg*)); API(40,GetSystemMetrics,int,(int));
API(42,SHBrowseForFolderW,H,(Browse*)); API(43,SHGetPathFromIDListW,int,(H,wchar_t*));
API(45,CoInitializeEx,int,(void*,u32)); API(46,CoTaskMemFree,void,(void*)); API(47,CoUninitialize,void,(void));
API(49,GetStockObject,H,(int)); API(51,LoadCursorW,H,(H,const wchar_t*));
static H window,logbox,pathbox,backbox,actions[5],instance,font;
static int busy,exitcode=0,selected=0;
static wchar_t logtext[32768];
static void resetlog(const wchar_t*s){scopy(logtext,s);CALL(35,SetWindowTextW)(logbox,logtext);}
static const wchar_t appname[]=L"Sacrament Edition – Deutsch 0.265.0";
static void say(const wchar_t*s){
 if(!logbox)return;
 if(slen(logtext)+slen(s)>=32767)scopy(logtext,L"");
 scat(logtext,s);CALL(35,SetWindowTextW)(logbox,logtext);
 CALL(34,SendMessageW)(logbox,0xb1,(U64)-1,-1); /* EM_SETSEL */
 CALL(34,SendMessageW)(logbox,0xb7,0,0); /* EM_SCROLLCARET */
 CALL(29,UpdateWindow)(logbox);
}
static void alert(const wchar_t*s,u32 flags){CALL(36,MessageBoxW)(window,s,appname,flags);}
static H control(const wchar_t*cls,const wchar_t*s,u32 ex,u32 style,int x,int y,int w,int h,int id){
 H c=CALL(26,CreateWindowExW)(ex,cls,s,0x50000000|style,x,y,w,h,window,(H)(U64)id,instance,0);
 if(c)CALL(34,SendMessageW)(c,0x30,(U64)font,1);return c;
}
static int choose(const wchar_t*title,wchar_t*d){
 wchar_t display[MAXP];Browse bi={0};bi.owner=window;bi.display=display;bi.title=title;bi.flags=0x41; /* folders only, new UI */
 H pidl=CALL(42,SHBrowseForFolderW)(&bi);if(!pidl)return 0;
 int ok=CALL(43,SHGetPathFromIDListW)(pidl,input);CALL(46,CoTaskMemFree)(pidl);
 if(!ok||!normalize(d)){alert(L"Ordnerpfad ungültig. Bitte einen lokalen Ordner mit höchstens 185 Zeichen wählen.",0x30);return 0;}return 1;
}
static void default_backup(void){scopy(backup,game);scat(backup,L"_Deutsch_Backup_0264");}
static void show_backup(void){CALL(35,SetWindowTextW)(backbox,backup);}
static void enabled(int on){for(int i=0;i<5;i++)CALL(37,EnableWindow)(actions[i],on&&(i==0||selected));}
static void choose_game(void){
 wchar_t p[MAXP];if(!choose(L"Silent Hill 4 Hauptordner auswählen (mit d3d8.dll und SH4Lab_Items).",p))return;
 scopy(game,p);default_backup();selected=1;
 CALL(35,SetWindowTextW)(pathbox,game);show_backup();enabled(1);
 resetlog(L"Spielordner gewählt. Prüfen oder installieren.\r\n");
}
static int fresh_backup(void){
 default_backup();
 if(CALL(5,GetFileAttributesW)(backup)==INVALID)return 1;
 u32 n=slen(backup);for(int i=1;i<=99;i++){backup[n]='_';backup[n+1]='0'+i/10;backup[n+2]='0'+i%10;backup[n+3]=0;if(CALL(5,GetFileAttributesW)(backup)==INVALID)return 1;}
 return 0;
}
static void do_operation(int mode){
 if(!selected||busy)return;
 if(mode==2){if(!fresh_backup()){alert(L"Kein freier Sicherungsordner neben dem Spiel. Alte Sicherungen nicht löschen; Ordner prüfen.",0x30);return;}show_backup();}
 if(mode==3&&!dir(backup)){wchar_t p[MAXP];if(!choose(L"Den Sicherungsordner dieser Patchversion auswählen.",p))return;scopy(backup,p);show_backup();}
 if(mode!=1){
  wchar_t prompt[900];scopy(prompt,mode==2?L"Übersetzung installieren?\r\n\r\nSpiel und Mod-Launcher müssen geschlossen sein.\r\nOriginaldateien werden vor der Installation gesichert.":L"Originaldateien aus der Sicherung wiederherstellen?\r\n\r\nSpiel und Mod-Launcher müssen geschlossen sein.");
  scat(prompt,L"\r\n\r\nSpielordner:\r\n");scat(prompt,game);scat(prompt,L"\r\n\r\nSicherung:\r\n");scat(prompt,backup);
  if(CALL(36,MessageBoxW)(window,prompt,appname,0x124)!=6)return; /* Yes/No, default No */
 }
 busy=1;enabled(0);resetlog(L"");
 for(int i=0;i<NFILES;i++){initial[i]=0;changed[i]=0;}
 int ok=0;
 if(CALL(19,BCryptOpenAlgorithmProvider)(&alg,L"SHA256",0,0)!=0)line(L"SHA-256 nicht verfügbar.");
 else{ok=operation(mode);CALL(21,BCryptCloseAlgorithmProvider)(alg,0);}
 if(lock!=BAD){CALL(11,CloseHandle)(lock);lock=BAD;}
 if(ok)alert(mode==1?L"Prüfung abgeschlossen. Details stehen im Protokoll.":mode==2?L"Installation abgeschlossen. Im Spiel Deutsch auswählen.":L"Originaldateien wiederhergestellt.",0x40);
 else{line(L"Nicht erfolgreich abgeschlossen. Hinweise beachten.");alert(L"Vorgang fehlgeschlagen. Bitte die Hinweise im Protokoll beachten. Sicherungen behalten und bei unvollständiger Rücknahme das Spiel nicht starten.",0x10);}
 exitcode=ok?0:1;busy=0;enabled(1);
}
static LRES wndproc(H h,u32 msg,U64 wp,LRES lp){
 if(msg==0x111&&!busy&&(wp>>16)==0){
  switch((u32)wp&0xffff){
   case 100:choose_game();return 0;
   case 101:do_operation(1);return 0;
   case 102:do_operation(2);return 0;
   case 103:do_operation(3);return 0;
   case 104:{wchar_t p[MAXP];if(selected&&choose(L"Vorhandenen Sicherungsordner dieser Patchversion wählen (für Wiederherstellung).",p)){scopy(backup,p);show_backup();}return 0;}
  }
 }
 if(msg==0x10&&busy)return 0;
 if(msg==2){CALL(33,PostQuitMessage)(exitcode);return 0;}
 return CALL(27,DefWindowProcW)(h,msg,wp,lp);
}
void entry(void){
 int co=CALL(45,CoInitializeEx)(0,2);if(co<0){alert(L"Windows-Ordnerdialog konnte nicht initialisiert werden.",0x10);CALL(3,ExitProcess)(1);}
 instance=CALL(23,GetModuleHandleW)(0);font=CALL(49,GetStockObject)(17); /* DEFAULT_GUI_FONT */
 WndClass wc={0};wc.proc=wndproc;wc.instance=instance;wc.background=(H)6;wc.cursor=CALL(51,LoadCursorW)(0,(const wchar_t*)(U64)32512);wc.name=L"SH4DE262";
 if(!CALL(25,RegisterClassW)(&wc))goto fail;
 int x=(CALL(40,GetSystemMetrics)(0)-740)/2,y=(CALL(40,GetSystemMetrics)(1)-505)/2;if(x<0)x=0;if(y<0)y=0;
 window=CALL(26,CreateWindowExW)(0,wc.name,appname,0x00ca0000,x,y,740,505,0,0,instance,0);
 if(!window)goto fail;
 control(L"STATIC",L"Spielordner",0,0,18,16,680,20,0);
 pathbox=control(L"EDIT",L"Noch kein Ordner ausgewählt",0x200,0x880,18,40,526,26,0);
 actions[0]=control(L"BUTTON",L"Ordner auswählen...",0,0x10000,556,40,146,26,100);
 control(L"STATIC",L"Sicherungsordner (automatisch bei Installation)",0,0,18,80,680,20,0);
 backbox=control(L"EDIT",L"",0x200,0x880,18,103,526,26,0);
 actions[4]=control(L"BUTTON",L"Sicherung wählen...",0,0x10000,556,103,146,26,104);
 actions[1]=control(L"BUTTON",L"Dateien prüfen",0,0x10000,18,149,190,38,101);
 actions[2]=control(L"BUTTON",L"Deutsch installieren",0,0x10000,232,149,230,38,102);
 actions[3]=control(L"BUTTON",L"Wiederherstellen",0,0x10000,486,149,216,38,103);
 control(L"STATIC",L"Protokoll",0,0,18,210,680,20,0);
 logbox=control(L"EDIT",L"Willkommen! Bitte zuerst den Spielordner auswählen.\r\nSpiel und Mod-Launcher vor Änderungen schließen.",0x200,0x00200844,18,233,684,190,0);
 control(L"STATIC",L"Testversion · Nur passende Mod-Version · Im Spiel Deutsch auswählen",0,0,18,435,684,20,0);
 if(!pathbox||!backbox||!logbox)goto fail;
 for(int i=0;i<5;i++)if(!actions[i])goto fail;
 enabled(1);CALL(28,ShowWindow)(window,5);CALL(29,UpdateWindow)(window);
 Msg m;int ret;
 while((ret=CALL(30,GetMessageW)(&m,0,0,0))>0){if(!CALL(39,IsDialogMessageW)(window,&m)){CALL(31,TranslateMessage)(&m);CALL(32,DispatchMessageW)(&m);}}
 CALL(47,CoUninitialize)();CALL(3,ExitProcess)(ret<0?1:exitcode);
 fail:alert(L"Das Installationsfenster konnte nicht erstellt werden.",0x10);CALL(47,CoUninitialize)();CALL(3,ExitProcess)(1);
}
