ISR(ADC_vect)
{
   switch( kanal )
	{
   	case 0:
		{
         srezadc += ADC;
			kanal = 1;
			CLKUG1SET;
         ADMUX = ADRIH;
			break;
		}
	   case 1:
	   {
			kanal = 2;
	      if( ADC >= ug1set ) { CLKUG1RST; }
         ADMUX = ADRUG1;
		   break;
		}
		case 2:
		{
		   adcih = ADC;
         sihadc += adcih;
			kanal = 3;
	   	CLKUG1SET;
         ADMUX = ADRUH;
//***** Zabezpieczenie nadpradowe Ih **************************
         if( adcih > 400 )
			{
			   if( overih > 0 )
				{
				   overih--;
				}
				else
				{
			      uhset = ihset = 0;
				   if(!(err&7))fast97=adcih;
               err |= OVERIH;
				}
			}
			else
			{
			   overih = OVERSAMP;
			}
			break;
		}
	   case 3:
	   {
			kanal = 4;
	      if( ADC >= ug1set ) { CLKUG1RST; }
         ADMUX = ADRUG1;
		   break;
		}
   	case 4:
		{
         suhadc += ADC;
			kanal = 5;
		   CLKUG1SET;
         ADMUX = ADRUA;
			break;
		}
	   case 5:
	   {
			kanal = 6;
	      if( ADC >= ug1set ) { CLKUG1RST; }
         ADMUX = ADRUG1;
		   break;
		}
   	case 6:
		{
         suaadc += ADC;
			kanal = 7;
		   CLKUG1SET;
         ADMUX = ADRIA;
			break;
		}
	   case 7:
	   {
			kanal = 8;
	      if( ADC >= ug1set ) { CLKUG1RST; }
         ADMUX = ADRUG1;
		   break;
		}
		case 8:
		{
		   adcia = ADC;
         iaSum97 += norm97(adcia,range);
			kanal = 9;
		   CLKUG1SET;
         ADMUX = ADRUG2;
//***** Zabezpieczenie nadpradowe Ia ***************************
         if( (range != 0) && (adcia >= 1020) )
			{
			   if( overia > 0 )
				{
				   overia--;
				}
				else
				{
				
   				uaset = ug2set = 0;
               PWMUA = PWMUG2 = 0;;
				   if(!(err&7))fast97=adcia;
               err |= OVERIA;
				}
			}
			else
			{
			   overia = OVERSAMP;
			}
//***** Wystawienie Ua ****************************************
         if( PWMUA < uaset ) PWMUA++;
      	if( PWMUA > uaset ) PWMUA--;
//***** Ustawianie wysokiego zakresu pomiarowego Ia ***********
         if( (range == 0) && (adcia > 950) )
		   {
  		      range = 1;
  			   SET200;
		   }
//***** Ustawianie niskiego zakresu pomiarowego Ia ************
         if( ((err & OVERIA) == 0) && (range != 0) && (adcia < 85) )
     		{
	   	   range = 0;
		      RST200;
	      }
			break;
		}
	   case 9:
	   {
			kanal = 10;
	      if( ADC >= ug1set ) { CLKUG1RST; }
         ADMUX = ADRUG1;
		   break;
		}
   	case 10:
		{
         sug2adc += ADC;
			kanal = 11;
		   CLKUG1SET;
         ADMUX = ADRIG2;
			break;
		}
	   case 11:
	   {
			kanal = 12;
	      if( ADC >= ug1set ) { CLKUG1RST; }
         ADMUX = ADRUG1;
		   break;
		}
   	case 12:
		{
		   adcig2 = ADC;
         sig2adc += adcig2;
			kanal = 13;
		   CLKUG1SET;
         ADMUX = ADRREZ;
//***** Zabezpieczenie nadpradowe Ig2 **************************
         if( adcig2 >= 1020 )
			{
			   if( overig2 > 0 )
				{
				   overig2--;
				}
				else
				{
					ug2set = 0;
					PWMUG2 = 0;
					if(!(err&7))fast97=adcig2;
               err |= OVERIG;
				}
			}
			else
			{
			   overig2 = OVERSAMP;
			}
//***** Wystawienie Ug2 ***************************************
         if( PWMUG2 < ug2set ) PWMUG2++;
   	   if( PWMUG2 > ug2set ) PWMUG2--;
			break;
		}
	   case 13:
	   {
         sug1adc += ADC;
			kanal = 0;
	      if( ADC >= ug1set ) { CLKUG1RST; }
         ADMUX = ADRUG1;
      	if((probki&31)==31){
          block97.a=suaadc-previous97.a;block97.i=iaSum97-previous97.i;
          block97.g=sug2adc-previous97.g;block97.i2=sig2adc-previous97.i2;
          rawSeq97++;
          if(probki==LPROB)previous97=(Block97){0};
          else previous97=(Block97){suaadc,sug2adc,sig2adc,iaSum97};
        }
        if( probki == LPROB )
	      {
	         sample_age=0; mrezadc = srezadc;
   	      mihadc = sihadc;
   	      muhadc = suhadc;
	         muaadc = suaadc;
   	      iaFull97=iaSum97;iaSum97=0;
	         mug2adc = sug2adc;
   	      mig2adc = sig2adc;
      	   mug1adc = sug1adc;
				srezadc = sihadc = suhadc = suaadc = siaadc = sug2adc = sig2adc = sug1adc = 0;
	      	probki = 0;
//***** Szybkie wylaczenie Uh *********************************
            if( (uhset == 0) && (ihset == 0) )
				   pwm = 0;
				else
				{
				   TCCR0 |= BIT(COM01);               // dolacz OC0
//***** Stabilizacja Uh ***************************************
               if( uhset > 0 )
               {
                  lint = muhadc;
	            	lint *= vref;
      		      lint >>= 14;        //  /= 16384;                // 0..200
                  tint = mihadc;   // poprawka na spadek napiecia na boczniku
            		tint *= vref;
            		tint >>= 16;        //  /= 65536;
            		if( lint > tint ) { lint -= tint; } else { lint = 0; }
            		lint /= 10;
                  if( (uhset > (unsigned int)lint) && (pwm < 255) ) { pwm++; }
                  if( (uhset < (unsigned int)lint) && (pwm >   0) ) { pwm--; }
               }
//***** Stabilizacja Ih ***************************************
               if( ihset > 0 )
  	            {
                  lint = mihadc;
    		         lint *= vref;
   			      lint >>= 15;    //   /= 32768;
                  if( (ihset > (unsigned int)lint) )
						{
						   if( (pwm < 8) || ((mihadc > 32) && (pwm < 255)) ) { pwm++; } // Uh<0.5V lub Ih>5mA
						}
                  if( (ihset < (unsigned int)lint) && (pwm >   0) ) { pwm--; }
               }
            }
            if( pwm == 0 )
				{
					TCCR0 &= ~BIT(COM01);                        // odlacz OC0
				}
				else
				{
				   TCCR0 |= BIT(COM01);                          // dolacz OC0
				}
				PWMUH = pwm;
//***** Ustawianie/kasowanie znacznika przegrzania ************
            if( mrezadc > HITEMP ) err |= OVERTE;
            if( mrezadc < LOTEMP ) err &= ~OVERTE;
         }
	      else
   	   {
	         probki++;
      	}
		   break;
		}
   }
//	NOP;
}
