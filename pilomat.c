/* -- New version 2011-05-17                        -- */
/* -- Changes: Changed växlingstid från 20 till 10s -- */
/* --          Changed shoot time per arrow in match - */
/* --			round to 20s						-- */

/* ---------------INCLUDES---------------------- */
/* #include "pilomat_inc.ino" */

/* ---------------EXTERNALS--------------------- */
extern  void init_LCD(void);
extern  void init_TGB_int(void);
extern  void init_LED(void);
extern  void init_TIMER_int(void);
extern  void init_structs(variables *vars);
extern  void init_rounds(variables *vars);

/* ---------------------GLOBALS----------------- */
char    tangent;
char    timer;
char    beep_time;
round_data    round[MAX_ROUNDS];

/* --------------------------------------------- */
/* ---------------------MAIN-------------------- */
/* --------------------------------------------- */
void main (void)
{
  unsigned char kurva;
  variables  vars;

  kurva =0;
  init_structs(&vars);
#if VERSION == 11   
  init_rounds(&vars);
#endif 
  key_light(&vars,SET,red_light);
  set_light(RED,&vars);
  set_keys(&vars,SET,start_ctrl + enter_ctrl);
  init_LED();
  init_LCD();
  init_TGB_int(); 
  init_TIMER_int();
  init_LCD_tokens(); 
  
  gotoxy_LCD(1,1);
 
/*  putchar_LCD('\2'); / DOWN-ARROW   */    
/*  putchar_LCD('\0'); / UP-ARROW      */
/*  putchar_LCD('\1'); / UP/DOWN-ARROW */ 

#if VERSION == 11
 putstr_LCD("*PILOMAT v1.1.1*");  
 gotoxy_LCD(1,2);
 putstr_LCD("13 ronder finns ");  
#endif
#if VERSION == 12
 putstr_LCD("* PILOMAT v1.2 *");  
 gotoxy_LCD(1,2);
 putstr_LCD("   ronder finns ");  
#endif
  
/*  putstr_LCD(" Vlkommen till");  
  gotoxy_LCD(1,2);
  putstr_LCD(" *** PILOMAT ** "); */
  set_bit(EA_bit);                 /* Enable All Interrupts */
/*  write_XDATA(TGB_ctrl_adr,0xFF);  */
  while(!kurva)
  {
    if(timer >= 100)                                        
    { 
     timer =0; 
     do_time(&vars);
    }
    if(beep_time >= 10 && vars.beeps != 0) /* -- Changed in v.1.1.1 -- */
    {
      beep_time =0;
      sink_beep(&vars);
    }
    if(tangent != 0x00)
    {
      do_key(tangent,&vars);
      tangent = 0;
    }
  }
}

/* ----------------------------------------------- */
/* ---------------LCD_BUSY------------------------ */ 
/* ----------------------------------------------- */
void LCD_busy(void)
{
  while(read_XDATA(LCD_inst_read)&0x80); 
}

/* ----------------------------------------------- */
/* ---------------PUTCHAR_LCD--------------------- */
/* --CH: character to be displayed              -- */
/* ----------------------------------------------- */
void putchar_LCD(char ch)
{
  if(ch== '') ch= 0xE1;
  if(ch== ''|| ch== '') ch= 0xEF;
  LCD_busy(); 
  write_XDATA(LCD_data_write,ch); /* Write 'ch' To LCD */
}

/* ----------------------------------------------- */
/* ---------------PUTINT_LCD---------------------- */
/* -- NUM: Integer to be displayed             -- */
/* ----------------------------------------------- */
void putint_LCD(char x,char y,int num)
{
int heltal,rest;

  if(num >= 10000)
  {
    gotoxy_LCD(x,y);
    heltal =(int)num/10000;
    num = num%10000;
    putchar_LCD(heltal+0x30);
    x++;
  }
  if(num >= 1000)
  {
    gotoxy_LCD(x,y);
    heltal =(int)num/1000;
    num = num%1000;
    putchar_LCD(heltal+0x30);
    x++;
  }
  if(num >= 100)
  {
    gotoxy_LCD(x,y);
    heltal =(int)num/100;
    num = num%100;
    putchar_LCD(heltal+0x30);
    x++;
  }
  if(num >= 10)
  {
    gotoxy_LCD(x,y);
    heltal =(int)num/10;
    num = num%10;
    putchar_LCD(heltal+0x30);
    x++;
  }
  if(num < 10)
  {
    gotoxy_LCD(x,y);
    putchar_LCD(num+0x30);
  }
}
    
/* ----------------------------------------------- */
/* ---------------PUTSTR_LCD---------------------- */
/* -- *STR: Ptr to string to be displayed,      -- */
/* -------- '/0'-term.                          -- */
/* ----------------------------------------------- */
void putstr_LCD(char *str)
{
  int n; 
 
 write_XDATA(LCD_inst_write,disp_off); 
 LCD_busy();   
  for(n=0;n<strlen(str);n++)  
     putchar_LCD(str[n]); 
 write_XDATA(LCD_inst_write,disp_on); 
 LCD_busy();   
}

/* ----------------------------------------------- */
/* ---------------GOTOXY_LCD---------------------- */
/* -- X: column position;       Y: row position -- */
/* ----------------------------------------------- */
void gotoxy_LCD(char x, char y)   
{
  char pos;

  if(y==1)  
     pos= x-1;                  /* Position On 1:st Row */
  else   
     pos= x+63;                /* Position On 2:nd Row */    
  
  pos= pos+0x80;
  LCD_busy();
  write_XDATA(LCD_inst_write,pos); /* Move Cursor To x,y Pos. On LCD */
}

/* ----------------------------------------------- */
/* ---------------GETPOS_LCD---------------------- */
/* -- Returns 'char' value of cursor            -- */
/* -- position on LCD                           -- */
/* ----------------------------------------------- */
char getpos_LCD(void)
{
char pos;

  pos = (read_XDATA(LCD_inst_read)&0xEF); /* Get Cursor Pos. On LCD */
  return(pos);
}

/* ---------------------------------------------- */
/* ------------SET_LIGHT------------------------- */
/* -- Light_kind: determins the kind of light to  */ 
/* -------------- be set: RED, YELLOW or GREEN -- */
/* -- *Ljus: pointer to struct for reading and    */
/* --------- writing                           -- */
/* ---------------------------------------------- */
void set_light(char light_kind,variables *ljus)
{
switch(light_kind)
  {
  case RED:     ljus->lights = 0x01;
		write_XDATA(0x5400,ljus->lights);
		key_light(ljus,REMOVE,yellow_light + green_light);
		key_light(ljus,ADD,red_light);
	break;
  case YELLOW:  ljus->lights = 0x02;
		write_XDATA(0x5400,ljus->lights);
		key_light(ljus,REMOVE,red_light + green_light);
		key_light(ljus,ADD,yellow_light);
	break;
  case GREEN:   ljus->lights = 0x04;
		write_XDATA(0x5400,ljus->lights);
		key_light(ljus,REMOVE,red_light + yellow_light);
		key_light(ljus,ADD,green_light);
	break;
  }
}

/*---------------------------------------------*/
/*-------------SINK_BEEP-----------------------*/
/* -- *Sinka: pointer to struct for reading    */
/* --------- and writing                    -- */
/*---------------------------------------------*/
void sink_beep(variables *sinka)
{
  if(sinka->beeps > 0)
  {
    sinka->lights = sinka->lights^0x08;
    sinka->beeps --;
    write_XDATA(0x5400,sinka->lights);
  }
  else
  clear_bit(TR1_bit);
    
  if(sinka->lights & 0x08)
    key_light(sinka,ADD,sound_light);
  else  
    key_light(sinka,REMOVE,sound_light);
}

/* --------------------------------------------- */
/* ------------DO_BEEP-------------------------- */
/* --------------------------------------------- */
void do_beep(char no_of_beeps,variables *beep)
{
  beep->beeps = (no_of_beeps*2);
  set_bit(TR1_bit);               
}  

/* --------------------------------------------- */
/* ------------SHOW_INFO------------------------ */
/* --------------------------------------------- */
void show_info(variables *show)
{
  if(show->man_auto == 1)
  {
    gotoxy_LCD(1,1);
    if(show->vald_rond != 10)
    {
      putstr_LCD("Skjutlag: ( )   ");
      gotoxy_LCD(12,1);
      putchar_LCD(show->antal_skjutlag+0x30);
      gotoxy_LCD(10,1);
    }
    else
    {
      putstr_LCD("Skytt:     Pil: ");   
      gotoxy_LCD(16,1);
      putchar_LCD(show->arrow_nr+0x30);
      gotoxy_LCD(7,1);
    }
    putchar_LCD(show->skjutlag_nr+0x30);
    gotoxy_LCD(1,2);
    putstr_LCD("Serie:    Rond: ");
    putint_LCD(7,2,show->serie_nr);
    gotoxy_LCD(16,2);
    putchar_LCD(show->rond_nr+0x30);
  }
  else
  {
  }
}

/* --------------------------------------------- */
/* ---------------DO_TIME----------------------- */
/* --------------------------------------------- */
void do_time(variables *time)     
{
 time->secs++; 
 time->run_secs++;
 if(time->secs>9)  
 { 
   time->secs =0; 
   time->tens++; 
 } 
 if(time->tens>5) 
 { 
   time->secs =0; 
   time->tens =0;  
   time->mins++;  
 }  
 start_timer(time);

 write_XDATA(LED_digit_1,time->secs); 
 write_XDATA(LED_digit_2,time->tens); 
 write_XDATA(LED_digit_3,time->mins); 
}

/* --------------------------------------------------- */
/* ---------------CLEAR_TIMER ------------------------ */
/* --------------------------------------------------- */
void clear_timer(variables *clear)
{
  char bit_test;

  bit_test= read_bit_and_clear(TR0_bit);   /* Disable Timerint. */                                                 
  timer= 0;       
  clear->run_secs= 0;
  clear->secs= 0;                 
  clear->tens= 0;                        
  clear->mins= 0;                        
  write_XDATA(LED_digit_1,clear->secs); 
  write_XDATA(LED_digit_2,clear->tens); 
  write_XDATA(LED_digit_3,clear->mins); 
  if(bit_test)set_bit(TR0_bit); /* If Timer Was Running, Start It */ 
}

/* --------------------------------------------------- */
/* ---------------START_TIMER ------------------------ */
/* --------------------------------------------------- */
void start_timer(variables *starta)
{
 static char pil_nr;  
 
  if(starta->man_auto == 1)
  {
    if(starta->vald_rond != 0)
	select_round(starta);
    if(starta->start == 1)    /* Om frsta gngen, gr detta */ 
    {                       /* Om normalfall, starta normalfall */
      set_keys(starta,SET,start_ctrl);
      if(starta->mtrl_fel == 1) set_keys(starta,ADD,rema_ctrl);
      set_light(RED,starta);
      set_bit(TR0_bit);               
      do_beep(2,starta);
      if(starta->vald_rond == 10)                     
      {
		pil_nr = 6;
		starta->arrow_nr = ' '-0x30;      
      }
		/* Om mtrl.fel intryckt, starta mtrl.fel */
      if(starta->mtrl_fel == 2 && starta->skjutlag_nr > starta->antal_skjutlag)
      {
		set_keys(starta,SET,start_ctrl);
		clear_timer(starta);  
		set_light(RED,starta);
		do_beep(2,starta);
		starta->mtrl_fel = 3;
		starta->time = (starta->kvarv_pilar*(((60*starta->max_mins)+\
			    (10*starta->max_tens)+\
			    (starta->max_secs))/starta->max_antal_pilar));
      }
      if(starta->avbrott == 1)      /* Om avbrott intryckt, starta avbrott */
      {
		set_keys(starta,SET,start_ctrl);
		if(starta->mtrl_fel == 1) set_keys(starta,ADD,rema_ctrl);
		set_light(RED,starta);
		key_light(starta,REMOVE,break_light);
		do_beep(2,starta);
		starta->rest_time = starta->time - starta->run_secs;
		clear_timer(starta);
      }
      starta->start = 2;
    }
 
    if(starta->run_secs == 10)	/* -- Changed in v.1.1.1 -- */  
    {
      if(starta->start == 2)
      {
	set_keys(starta,SET,stop_ctrl + break_ctrl + mtrl_ctrl);
	if(starta->mtrl_fel == 1) set_keys(starta,ADD,rema_ctrl);
	set_light(GREEN,starta);
	do_beep(1,starta);
	clear_timer(starta);
	starta->start = 4;
      }
    }
    if(starta->start == 3)
    {
      if(starta->run_secs <= 10) /* -- Changed in v.1.1.1 -- */
      {
	set_keys(starta,SET,stop_ctrl + break_ctrl + mtrl_ctrl);
	if(starta->mtrl_fel == 1) set_keys(starta,ADD,rema_ctrl);
	set_light(GREEN,starta);
	do_beep(1,starta);
	clear_timer(starta);
	starta->start = 4;
      }
    }
    if(starta->start >= 4)
    {
      if(starta->vald_rond == FINAL)
      {
	if(starta->run_secs >= 20 || starta->trigg == 1)	/* -- Changed in v.1.1.1 -- */
	{
	  if(pil_nr != 0 || pil_nr != 6)
	  {
	    do_beep(1,starta);
	    set_light(GREEN,starta);
	    clear_timer(starta);
	  }  

	  switch(pil_nr)
	  {
	    case 6:  starta->skjutlag_nr = 1;
		   starta->arrow_nr = 1;
		   set_keys(starta,SET,start_ctrl + break_ctrl);
		break;
	    case 5:  starta->skjutlag_nr = 2;
		   starta->arrow_nr = 1;
		   set_keys(starta,SET,start_ctrl + break_ctrl);
		break;
	  case 4:  starta->skjutlag_nr = 1;
		   starta->arrow_nr = 2;
		   set_keys(starta,SET,start_ctrl + break_ctrl);
		break;
	  case 3:  starta->skjutlag_nr = 2;
		   starta->arrow_nr = 2;
		   set_keys(starta,SET,start_ctrl + break_ctrl);
		break;
	  case 2:  starta->skjutlag_nr = 1;
		   starta->arrow_nr = 3;
		   set_keys(starta,SET,start_ctrl + break_ctrl);
		break;
	  case 1:  starta->skjutlag_nr = 2;
		   starta->arrow_nr = 3;
		   set_keys(starta,SET,stop_ctrl + break_ctrl);
		break;
	  case 0:  starta->skjutlag_nr = 1;
		   starta->arrow_nr = ' '-0x30;
		   stop_timer(starta);
	  default: 
		break;
	  }
	  show_info(starta);
	  starta->trigg = 0;
	  pil_nr --;
       }
     }
    else
      {
       if(starta->avbrott == 1)
	{    
	       int totaltid = starta->time - starta->rest_time;
	       starta->run_secs = totaltid;
	       starta->mins = (char)totaltid/60;
	       totaltid = totaltid - (starta->mins*60);
	       starta->tens = (char)totaltid/10;
	       starta->secs = (char)totaltid%10;
	       write_XDATA(LED_digit_1,starta->secs); 
	       write_XDATA(LED_digit_2,starta->tens); 
	       write_XDATA(LED_digit_3,starta->mins); 
	       starta->avbrott = 2; 
	 }
	if(starta->avbrott < 1 && starta->mtrl_fel < 2)
	 {
	     starta->time = ((60*starta->max_mins)+(10*starta->max_tens)+(starta->max_secs));
	 }
	if((starta->start == 4) && ((starta->time - 30) <= starta->run_secs)) 
	{
	  set_light(YELLOW,starta);
	}
	if((starta->time) <= starta->run_secs) 
	{  
	  stop_timer(starta);
	}  
      }
    }
  }
  else
  {
    set_keys(starta,SET,stop_ctrl + manu_ctrl);
    set_bit(TR0_bit);               
    if(starta->run_secs >= ((9*60)+59)) 
	clear_timer(starta);
  }
}

/* --------------------------------------------------- */
/* ---------------STOP_TIMER ------------------------ */
/* --------------------------------------------------- */
void stop_timer(variables *stoppa)
{
  if(stoppa->man_auto == 1)
  {
    if(stoppa->vald_rond == 10)
    {
      set_keys(stoppa,SET,start_ctrl + enter_ctrl);
      clear_bit(TR0_bit);     /* Disable Timerint. */          
      do_beep(3,stoppa);
      set_light(RED,stoppa);
      clear_timer(stoppa);
      write_XDATA(LED_digit_4,0xFF);                 
      stoppa->serie_nr ++;
      stoppa->start =0;
      stoppa->trigg =0;
      stoppa->skjutlag_nr = 1;
    }
    else
    {
      if(stoppa->start >= 4)
      {
	stoppa->avbrott = 0;
	if(stoppa->mtrl_fel >= 2)
	      stoppa->mtrl_fel = 0;
	clear_bit(TR0_bit);     /* Disable Timerint. */          
	clear_timer(stoppa);
	stoppa->start =0;
	if(stoppa->skjutlag_nr < stoppa->antal_skjutlag)
	{     
	  set_keys(stoppa,SET,start_ctrl);
	  if(stoppa->mtrl_fel == 1) set_keys(stoppa,ADD,rema_ctrl);
	  stoppa->skjutlag_nr ++;
	  stoppa->start =1;
	  start_timer(stoppa);
	  show_info(stoppa);
	}
	else
	 if(stoppa->skjutlag_nr >= stoppa->antal_skjutlag)
	 {
	   if(stoppa->mtrl_fel == 0)
	   {
	     set_keys(stoppa,SET,start_ctrl + enter_ctrl);
	     stoppa->skjutlag_nr = 1;
	     do_beep(3,stoppa);
	     key_light(stoppa,REMOVE,mtrl_light);
	     write_XDATA(LED_digit_4,0xFF);                 
	     stoppa->serie_nr ++;
	   }
	   else
	   {
	     set_keys(stoppa,SET,start_ctrl + rema_ctrl);
	     stoppa->skjutlag_nr = 0x1D;
	     do_beep(2,stoppa);
	     gotoxy_LCD(1,1);
	     putstr_LCD("**MATERIALFEL** ");
	     gotoxy_LCD(1,2);
	     putstr_LCD("                ");
	     stoppa->mtrl_fel = 2;
	   }
	 }
	if(stoppa->serie_nr > stoppa->antal_serier)
	{
	  stoppa->rond_nr ++;
	  stoppa->serie_nr =1;
	  if(stoppa->rond_nr > stoppa->antal_ronder)
	   stoppa->rond_nr ='E'-0x30;
	}
	set_light(RED,stoppa);
      }
    }
  }
  else
  {
    set_keys(stoppa,SET,start_ctrl + enter_ctrl + manu_ctrl);
    clear_bit(TR0_bit);     /* Disable Timerint. */         
  }  
}

/* ------------------------------------------------- */
/* ----------------SELECT_ROUND--------------------- */
/* ------------------------------------------------- */
void select_round(variables *valda)
{
  if(valda->vald_rond != 0)  
  {
    valda->antal_ronder = round[valda->vald_rond-1].ronder;  
    valda->antal_serier = round[valda->vald_rond-1].serier[valda->rond_nr-1];  
    valda->max_antal_pilar = round[valda->vald_rond-1].pilar[valda->rond_nr-1];  
    valda->max_secs = round[valda->vald_rond-1].sekunder[valda->rond_nr-1];  
    valda->max_tens = round[valda->vald_rond-1].tionder[valda->rond_nr-1];  
    valda->max_mins = round[valda->vald_rond-1].minuter[valda->rond_nr-1];  
  }
  else
  {
    valda->antal_ronder = 4;  
    valda->antal_serier = 12;  
    valda->max_antal_pilar = 3;  
    valda->max_secs = 0;  
    valda->max_tens = 0;  
    valda->max_mins = 4;  
  }    
}

/* ------------------------------------------------- */
/* ----------------REMAINING_ARROWS----------------- */
/* ------------------------------------------------- */
void remaining_arrows(variables *rema, char change)
{
  switch(change)
  {
    case UP:    if(rema->kvarv_pilar < rema->max_antal_pilar) 
		  rema->kvarv_pilar++;
	break;

    case DOWN:  if(rema->kvarv_pilar > 1) 
		  rema->kvarv_pilar--;
	break;
  }
  write_XDATA(LED_digit_4,rema->kvarv_pilar); 
}

/* ------------------------------------------------- */
/* ----------------MAKE_BREAK----------------------- */
/* ------------------------------------------------- */
void make_break(variables *braka)
{
  clear_bit(TR0_bit);     /* Disable Timerint. */         
  braka->start =0;
  braka->avbrott = 1;
  do_beep(5,braka);
  set_light(RED,braka);
  key_light(braka,ADD,break_light);
  gotoxy_LCD(1,1);
  putstr_LCD(" ** AVBROTT ** ");
  gotoxy_LCD(1,2);
  putstr_LCD("                ");
}

/* ------------------------------------------------- */
/* ----------------SET_KEYS------------------------- */
/* ------------------------------------------------- */
void set_keys(variables *setta, char action, char filter)
{
  static char make_key;

    switch(action) 
    {
      case ADD:   make_key = make_key | filter;
	  break;
      case REMOVE:make_key = make_key & (~filter);
	  break;
      case SET:   make_key = filter;
	  break;
    }
  write_XDATA(TGB_ctrl_adr,make_key);
}

/* ------------------------------------------------- */
/* ----------------KEY_LIGHTS----------------------- */
/* ------------------------------------------------- */
void key_light(variables *lysa, char action, char filter)
{
  static char make_light;

    switch(action) 
    {
      case ADD:   make_light = make_light | filter;
	  break;
      case REMOVE:make_light = make_light & (~filter);
	  break;
      case SET:   make_light = filter;
	  break;
    }
  write_XDATA(TGB_light_adr,make_light);
}

	
