#include "pc.h"

/* make up a name for a planet */
char *makename()
{
     char vowels[6]={'a','e','i','o','u','y'};
     int consonant;
     int follows;
     int vowel;
     int i;
     int j;
     char name[12];
     char consonants[21]={'b','c','d','f','g','h','j','k','l','m','n','p','q','r','s','t','v','w','x','y','z'};

     consonant=0;
     for (i=0;i < random(7)+3;i++) {
          name[i]=random(26)+'a';
          follows=0;
          if (i > 0 && consonant != 0) {
               follows=1;
          }
          vowel=0;
          consonant=0;
          for (j=0;j < 6;j++) {
               if (name[i] == vowels[j]) {
                    vowel=1;
               }
          }
          for (j=0;j < 21;j++) {
               if (name[i] == consonants[j]) {
                    consonant=1;
               }
          }
          if (consonant != 0 && follows != 0) {
               name[i]=vowels[random(6)];
               consonant=0;
               vowel=1;
          }
          i++;
          if (vowel != 0) {
               name[i]=consonants[random(21)];
          }
          else if (consonant != 0) {
               switch (name[i-1]) {
               case 'q':
                    name[i]='u';
                    break;
               case 's':
                    switch (random(8)) {
                    case 0:
                         name[i]='r';
                         break;
                    case 1:
                         name[i]='t';
                         break;
                    case 2:
                         name[i]='h';
                         break;
                    case 3:
                         name[i]='c';
                         break;
                    case 4:
                         name[i]='p';
                    default:
                         name[i]=vowels[random(6)];
                         break;
                    }
                    break;
               case 't':
                    switch (random(4)) {
                    case 0:
                         name[i]='r';
                         break;
                    case 1:
                         name[i]='h';
                         break;
                    default:
                         name[i]=vowels[random(6)];
                         break;
                    }
                    break;
               case 'c':
                    switch (random(5)) {
                    case 0:
                         name[i]='r';
                         break;
                    case 1:
                         name[i]='h';
                         break;
                    default:
                         name[i]=vowels[random(6)];
                         break;
                    }
                    break;
               default:
                    name[i]=vowels[random(6)];
                    break;
               }
          }
     }
     name[i]=0;
     name[0]=toupper(name[0]);
     return(name);
}
