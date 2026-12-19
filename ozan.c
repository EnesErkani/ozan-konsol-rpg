#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
//KARAKTER OZELLIKLERI\\

char character_name[50];
char character_instrument[20];
int character_health=50;
int character_hygiene;
int character_saturation;//Tokluk
int character_experience;
int character_gold;
int character_stamina;
int character_fatigue;//yorgunluk
int character_happiness=60;
int level_up_skill_points=5;
int level_up=100;
int character_level=1;
int max_health=100;
int max_stamina=100;
int max_fatigue=100;


int banditStats[10][4] = {
    {100,3,3,3},     // Seviye 1: {Can,Guc,Dayaniklilik,Hiz},
    {150,6,4,6},     // Seviye 2
    {200,7,5,9},     // Seviye 3
    {300,9,8,11},    // Seviye 4
    {370,12,10,13},  // Seviye 5
    {450,16,15,8},   // Seviye 6
    {700,15,13,18},  // Seviye 7
    {800,18,19,20},  // Seviye 8
    {1000,21,17,24}, // Seviye 9
    {1200,24,24,22}, // Seviye 10
};


//KARAKTER BECERILERI\\



int character_strength=3;
int character_durability=3;
int character_agility=3;
int character_charisma=3;
int character_hunting=3;



//FONKSIYONLAR\\


int village_square();
int probability(int chance){
    return rand() % 100;
}
int control(){
        if(character_health > max_health){
        character_health=max_health;
        character_experience+=50;
        printf("\nMaximum sagliga ulastiniz +50 Tecrube\nSahip olunan Tecrube(%d)\n"
               ,character_experience);
        }else if (character_health <=0){
        printf("\n\t\t\t   !!!!!!!OLDUN!!!!!!!!!");
        printf("\n\t\t\t\tGAME OVER");
        exit(0);
        }if(character_stamina>max_stamina){
        character_stamina=max_stamina;
        character_fatigue-=5;
        character_saturation-=5;
        character_happiness+=5;
        printf("\nCok Enerjik oldugundan dolayi -5 Yorgunluk,-5 Tokluk,+5 Mutluluk.\nSahip oldugun Yorgunluk(%d),Tokluk(%d),Mutluluk(%d)\n"
               ,character_fatigue,character_saturation,character_happiness);
        }else if(character_stamina<0){
        character_stamina=0;
        character_fatigue+=5;
        character_health--;
        character_happiness-=5;
        printf("\nEnerjin bittigi icin -1 Saglik,+5 Yorgunluk,-5 Mutluluk.\nSahip oldugun Saglik(%d),Yorgunluk(%d),Mutluluk(%d)\n"
               ,character_health,character_fatigue,character_happiness);
        }if(character_saturation>100){
        character_health-=3;
        character_stamina-=3;
        character_happiness+=10;
        character_saturation=100;
        printf("\nCok fazla yemek yedigin icin -3 Saglik,-3 Enerji,+10 Mutluluk.\nSahip oldugun Saglik(%d),Enerji(%d),Mutluluk(%d)\n"
               ,character_health,character_stamina,character_happiness);
        }else if(character_saturation<0){
        character_stamina-=20;
        character_health-=10;
        character_happiness-=10;
        character_fatigue+=5;
        character_saturation=0;
        printf("\nAc kaldigin icin -10 Saglik,-20 Enerji,-10 Mutluluk,+5 Yorgunluk.\nSahip oldugun Saglik(%d),Enerji(%d),Mutluluk(%d),Yorgunluk(%d)\n"
               ,character_health,character_stamina,character_happiness,character_fatigue);
        }if(character_fatigue>max_fatigue){
        character_stamina-=20;
        character_health-=10;
        character_happiness-=10;
        character_saturation-=10;
        character_fatigue=max_fatigue;
        printf("\nYorgunluktan bayildigin icin -10 Saglik,-20 Enerji,-10 Mutluluk,-10 Tokluk.\nSahip oldugun Saglik(%d),Enerji(%d),Mutluluk(%d),Tokluk(%d)\n"
               ,character_health,character_stamina,character_happiness,character_saturation);
        }else if(character_fatigue<0){
        character_fatigue=0;
        character_happiness+=10;
        character_stamina+=20;
        printf("\nHic yorgun olmadigindan dolayi +10 Mutluluk,+20 Enerji.\nSahip olunan Mutluluk(%d),Enerji(%d)\n"
               ,character_happiness,character_stamina);
        }if(character_hygiene>20){
        character_hygiene=20;
        character_health+=10;
        character_happiness+=20;
        printf("\nCok temiz oldugundan dolayi +10 Saglik,+20 Mutluluk.\nSahip olunan Saglik(%d),Mutluluk(%d)\n"
               ,character_health,character_happiness);
        }else if(character_hygiene<0){
        character_health-=5;
        character_happiness-=20;
        character_hygiene=0;
        printf("\nPis kokuyorsun kirli oldugun icin -5 Saglik,-20 Mutluluk.\nSahip olunan Saglik(%d),Mutluluk(%d)\n"
               ,character_health,character_happiness);
        }if(character_happiness>100){
        character_experience+=30;
        character_happiness=100;
        character_stamina+=10;
        printf("\nCok mutlu oldugundan dolayi +10 Enerji,+30 Tecrube.\nSahip olunan Enerji(%d),Tecrube(%d)\n"
               ,character_stamina,character_experience);
        }else if(character_happiness<0){
        character_fatigue+=10;
        character_stamina-=10;
        character_happiness=0;
        printf("\nMoralin cok bozuk +10 Yorgunluk,-10 Enerji.\nSahip olunan Yorgunluk(%d),Enerji(%d)\n"
               ,character_fatigue,character_stamina);
        }if(character_experience>=level_up){
        level_up+=25;
        level_up_skill_points+=2;
        max_health+=10;
        character_health=max_health;
        max_stamina+=50;
        character_stamina=max_stamina;
        max_fatigue+=10;
        character_fatigue=0;
        character_level++;
        character_experience=0;
        printf("\nSeviye atladin.+10 maximum saglik,+50 maximum enerji,+10 maximum yorgunluk,+25 Seviye atlamak icin gereken tecrube miktari");
        printf("\nmaximum saglik(%d),maximum enerji(%d),maximum yorgunluk(%d),Karakter Seviyesi:%d\nSeviye Atlamak icin gereken tecrube miktari:%d\n"
               ,max_health,max_stamina,max_fatigue,character_level,level_up);
        }

}
int sneak_attack_chance(int banditlevel) {
    int chance = 25 + (character_agility - banditStats[banditlevel][3]) * 5 + (character_strength+character_durability-banditStats[banditlevel][1]-banditStats[banditlevel][2]);
    if (chance < 10) chance = 10; // Minimum %10
    if (chance > 90) chance = 90; // Maksimum %90
    return chance;
}
int brawl_chance(int banditlevel) {
    // Karakterin haydut karşısındaki başarı oranı
    double character_advantage = character_strength-banditStats[banditlevel][1];

    // Haydutun karakter karşısındaki başarı oranı
    double banditAdvantage = banditStats[banditlevel][2]-character_durability;

    // Sonuçları normalize et
    double chance = character_advantage - banditAdvantage + 50; // Dengeli başlangıç noktası

    // Yüzdeyi sınırlandır
    if (chance < 10) chance = 10; // Minimum %10
    if (chance > 90) chance = 90; // Maksimum %90

    return (int)chance;
}
int sneaking_chance(int banditlevel){
    int chance = 50 + (character_agility - banditStats[banditlevel][3]) * 5;

    return chance;
}
void yanlis_girdi(){
    printf("Yanlis sayi girdiniz bir ust menuye donuyorsunuz");
}
void level_up_function(){
    int skillpoints;
        for(int i=0;i=level_up_skill_points;level_up_skill_points--){
        printf("\t\t Beceriler\n 1-Guc: %d \n 2-Dayaniklilik: %d \n 3-Ceviklik: %d \n 4-Karizma: %d \n 5-Avcilik: %d \n 6-Beceriler ekranindan cik  \n Yukseltmek Istediginiz Beceriyi Seciniz(Kalan Puan:%d): "
           ,character_strength,character_durability,character_agility,character_charisma,character_hunting,level_up_skill_points);
        scanf("%d",&skillpoints);

            switch(skillpoints){
                case 1:
                    if (character_strength < 25) {
                    character_strength++;
                    } else {
                        printf("Güç zaten maksimum değere ulaştı!\n");
                        level_up_skill_points++;
                    }
                    break;
                case 2:
                    if (character_durability <= 25) {
                    character_durability++;
                    } else {
                    printf("Güç zaten maksimum değere ulaştı!\n");
                    level_up_skill_points++;
                    }
                    break;
                case 3:
                    if (character_agility <= 25) {
                    character_agility++;
                    } else {
                    printf("Güç zaten maksimum değere ulaştı!\n");
                    level_up_skill_points++;
                    }
                    break;
                case 4:
                    if (character_charisma < 25) {
                    character_charisma++;
                    } else {
                    printf("Güç zaten maksimum değere ulaştı!\n");
                    level_up_skill_points++;
                    }
                    break;
                case 5:
                    if (character_hunting < 25) {
                    character_hunting++;
                    } else {
                    printf("Güç zaten maksimum değere ulaştı!\n");
                    level_up_skill_points++;
                    }
                    break;
                case 6:
                    village_square();
                    break;
                default:
                    printf("\n\nYukaridaki yetenek puanlarina gore bir deger seciniz!!!\n\n");
                    level_up_skill_points++;
            }
        }
            printf("\n\n\t\t BECERILER\n 1-Guc: %d \n 2-Dayaniklilik: %d \n 3-Ceviklik: %d \n 4-Karizma: %d \n 5-Avcilik: %d",character_strength,character_durability,character_agility,character_charisma,character_hunting);
            village_square();
}
// Satırı güvenli okur: tampon boyutunu aşmaz, sondaki satır sonunu siler.
void satir_oku(char *hedef, int boyut){
    if (fgets(hedef, boyut, stdin) == NULL) { hedef[0] = '\0'; return; }
    hedef[strcspn(hedef, "\n")] = '\0';
}
void character_start(){
    printf("\t\t\t\t\t\tTHE BARD\n\n\n\n");
    printf("\tOzanin Adini Giriniz:");
    satir_oku(character_name, sizeof(character_name));
    printf("\tOzanin Enstrumanini Seciniz:");
    satir_oku(character_instrument, sizeof(character_instrument));
    character_health=100;
    character_hygiene=20;
    character_saturation=100;
    character_experience=0;
    character_gold=10;
    character_stamina=100;
    character_fatigue=0;
    character_happiness=100;
    village_square();
}
void camp_area(){
    int secim_01;
    printf("\n\t\t Kamp Alani\n 1-Kamp Atesinin Basinda Calgi Cal \n 2-Nehirde Yikan(Hijyen) \n 3-Cadirina Gidip Uyu \n 4-Koy Meydanina Don \n Yapmak istediginiz asamayi seciniz: ");
    scanf("%d",&secim_01);
    int y,x;
    y=probability(y);
    x=probability(x);
    switch(secim_01){
    case 1:
        if(character_stamina>10){
            if(y<20){
            character_happiness+=20;
            character_stamina-=10;
            control();
            printf("\nMuthis sarki soyledin.+20 Mutluluk,-10 Enerji.Mutlulugun(%d),Enerjin(%d)",character_happiness,character_stamina);
            }
            else if(y>70){
            character_stamina-=5;
            control();
            printf("Bugun sesin kotuydu,Eglenemedin.-5 Enerji.Enerjin(%d)",character_stamina);
            }else{
            character_stamina-=5;
            character_happiness+=5;
            control();
            printf("Kendi kendine eglendin.+5 Mutluluk,-5 Enerji.Mutlulugun(%d),Enerjin(%d)",character_happiness,character_stamina);

            }
        }else
        printf("\n10 Enerji gerektirir.Yeterli Enerjin Yok!!!.Enerjin(%d)\n",character_stamina);
        printf("\nKamp alanina donuyorsunuz.\n");
        camp_area();
        break;
    case 2:
        if(character_stamina>5){
            character_hygiene+=5;
            character_stamina-=5;
            control();
            printf("\nNehirde iyice yıkandın.+5 Hijyen,-5 Enerji.Hijyenin(%d),Enerjin(%d)",character_hygiene,character_stamina);
        }else{
            printf("\n5 Enerji gerektirir.Yeterli Enerjin Yok!!!.Enerjin(%d)\n",character_stamina);
        }
        printf("\nKamp Alanina geri donuyorsunuz");
        camp_area();
        break;
    case 3:
        if(x<20){
            character_fatigue-=15;
            character_stamina+=100;
            control();
            printf("Guzel bir uyku cektin.-15 Yorgunluk,+100 Enerji.Yorgunlugun(%d),Enerjin(%d)",character_fatigue,character_stamina);
        }else if(x>90){
            character_fatigue-=7;
            character_stamina+=50;
            control();
            printf("Disaridaki sesler rahatsiz etti rahat uyuyamadin.-7 Yorgunluk,+50 Enerji.Yorgunlugun(%d),Enerjin(%d)",character_fatigue,character_stamina);
        }else{
            character_fatigue-=10;
            character_stamina+=75;
            control();
            printf("Siradan bir uyku cektin.-10 Yorgunluk,+75 Enerji.Yorgunlugun(%d),Enerjin(%d)",character_fatigue,character_stamina);
        }
        camp_area();
        break;
    case 4:
        printf("\nKoy Meydanina Gidiyorsun\n");
        village_square();
        break;
    default:
        printf("Yanlıs Sayi Yazdiniz, Kamp Alanina Geri Donuyorsunuz!!!");
        camp_area();
    }
}
void healing_hut(){
int heal;
 printf("\n\t\t Sifahane \n Sahip oldugunz Gold(%d),Can(%d) \n 1-Yaralari sar(5 gold,20 can)\n 2-Yaralara merhem sur(1 gold,5 can,-1 hijyen)\n 3-Koy meydanina don",character_gold,character_health);
 scanf("%d",heal);
 switch(heal){
    case 1:
        character_gold-=5,character_health+=20;
        control();
        printf("Yaralarin sarildi, +20 can.Sahip oldugunz Can(%d),Gold(%d)",character_health,character_gold);
        healing_hut();
        break;
    case 2:
        character_gold--,character_health+=5,character_hygiene--;
        control();
        printf("Yaralarina merhem suruldu, merhem kasindiriyor, +5 can, -1 hijyen.Sahip oldugunz Can(%d),Gold(%d),Hijyen(%d)",character_health,character_gold,character_hygiene);
        healing_hut();
        break;
    case 3:
        printf("\nKoy Meydanina Gidiyorsun\n");
        village_square();
        break;
    default:
        printf("\nYanlis Sayi Yazdiniz Sifahaneye Geri Donuyorunuz.Belirtilen Sayilari Yaziniz!!!");
 }
}
void inn(){
    int secim_02;
    int secim_03;
    int secim_04;
    printf("\n\t\t Han \n 1-Yiyecek Satin Al Ve Ye. \n 2-Icecek Satin Al Ic Eglen. \n 3-Ensturuman Cal Sarki Soyle (Gold) \n 4-Koy Meydanina Don \n Yapmak Istediginiz Asamayi Seciniz: ");
    scanf("%d",&secim_02);
    int z,t;
    z=probability(z);
    t=probability(t);
    control();
    switch(secim_02){
    case 1:
        printf("\n\t\t Yiyecekler \n sahip oldugunuz Tokluk(%d),Gold(%d),Enerji(%d) \n 1-Kizarmis Tavuk Satin Al(10 Gold) \n 2-Yahni Satin Al(20 Gold) \n 3-Patates Satin Al(1 Gold) \n 4-Kizarmis Geyik Eti Satin Al (30 Gold) \n 5-Elma Satin Al(5 Gold) \n 6-Hana Geri Don \n Yapmak Istediginiz Asamayi Seciniz: ",character_saturation,character_gold,character_stamina);
        scanf("%d",&secim_03);
        switch(secim_03){
        case 1:
            if (character_gold<10){
                printf("\nsahip olunan Gold(%d).Yeterli Gold Yok!!!",character_gold);
                inn();
                }
            else{
                character_saturation+=30;
                character_happiness+=15;
                character_stamina+=15;
                character_gold-=10;
                control();
                printf("\n Kizarmis tavugu guzelce yedin.+15 Mutluluk,+30 Tokluk,+15 Eneji,-10 Gold.\nSahip Oldugun Mutluluk(%d),Tokluk(%d),Enerji(%d),Gold(%d)",character_happiness,character_saturation,character_stamina,character_gold);
                inn();
            }
            break;
        case 2:
            if (character_gold<20){
                printf("\nsahip olunan Gold(%d).Yeterli Gold Yok!!!",character_gold);
                inn();
                }
            else{
                character_saturation+=40;
                character_happiness+=20;
                character_stamina+=20;
                character_gold-=20;
                control();
                printf("\n Yahniyi guzelce yedin.+20 Mutluluk,+40 Tokluk,+20 Eneji,-20 Gold.\nSahip Oldugun Mutluluk(%d),Tokluk(%d),Enerji(%d),Gold(%d)",character_happiness,character_saturation,character_stamina,character_gold);
                inn();
            }
            break;
        case 3:
            if (character_gold<1){
                printf("\nsahip olunan Gold(%d).Yeterli Gold Yok!!!",character_gold);
                inn();
            }else{
                character_saturation+=1;
                character_stamina+=1;
                character_gold-=1;
                control();
                printf("\n Patatesi guzelce yedin.+1 Tokluk,+1 Eneji,-1 Gold.\nSahip Oldugun Mutluluk(%d),Tokluk(%d),Enerji(%d),Gold(%d)",character_happiness,character_saturation,character_stamina,character_gold);
                inn();
            }
            break;
        case 4:
            if (character_gold<30){
                printf("\nsahip olunan Gold(%d).Yeterli Gold Yok!!!",character_gold);
                inn();
            }else{
                character_saturation+=60;
                character_happiness+=40;
                character_stamina+=30;
                character_gold-=30;
                control();
                printf("\n Kizarmis geyik etinin guzelce yedin.+40 Mutluluk,+60 Tokluk,+30 Eneji,-30 Gold.\nSahip Oldugun Mutluluk(%d),Tokluk(%d),Enerji(%d),Gold(%d)",character_happiness,character_saturation,character_stamina,character_gold);
                inn();
            }break;
        case 5:
            if (character_gold<5){
                printf("\nsahip olunan Gold(%d).Yeterli Gold Yok!!!",character_gold);
                inn();
            }else{
                character_saturation+=10;
                character_stamina+=5;
                character_gold-=5;
                control();
                printf("\n Elmayi guzelce yedin.+10 Tokluk,+5 Eneji,-5 Gold.\nSahip Oldugun Mutluluk(%d),Tokluk(%d),Enerji(%d),Gold(%d)",character_happiness,character_saturation,character_stamina,character_gold);
                inn();
            }
            break;
        case 6:
            printf("\nHana Geri Donuyorsunuz");
            inn();
            break;
        default:
            printf("\nYanlis Sayi Yazdiniz Hana Geri Donuyorunuz.Belirtilen Sayilari Yaziniz!!!");
            inn();
        }

    case 2:
        printf("\n\t\t Icecekler \n sahip oldugunuz Tokluk(%d),Gold(%d),Enerji(%d) \n 1-Kimiz Satin Al(10 Gold) \n 2-Yayik Ayran Satin Al(5 Gold) \n 3-Zemzem Satin Al (25 Gold) \n  4-Hana Geri Don \n Yapmak Istediginiz Asamayi Seciniz: ",character_saturation,character_gold,character_stamina);
        scanf("%d",&secim_04);
        switch(secim_04){
        case 1:
            if (character_gold<10){
                printf("\nsahip olunan Gold(%d).Yeterli Gold Yok!!!",character_gold);
                inn();
            }else{
                character_saturation+=5;
                character_happiness+=40;
                character_stamina-=20;
                character_gold-=10;
                control();
                printf("\n Kimizi Shotladin.+40 Mutluluk,+5 Tokluk,-20 Eneji,-10 Gold.\nSahip Oldugun Mutluluk(%d),Tokluk(%d),Enerji(%d),Gold(%d)",character_happiness,character_saturation,character_stamina,character_gold);
                inn();
            }
            break;
        case 2:
            if (character_gold<5){
                printf("\nsahip olunan Gold(%d).Yeterli Gold Yok!!!",character_gold);
                inn();
            }else{
                character_fatigue+=10;
                character_saturation+=3;
                character_stamina+=3;
                character_gold-=5;
                control();
                printf("\n Yayik Ayrani kafana diktin.+10 Yorgunluk,+3 Tokluk,+3 Eneji,-5 Gold.\nSahip Oldugun Yorgunluk(%d),Tokluk(%d),Enerji(%d),Gold(%d)",character_fatigue,character_saturation,character_stamina,character_gold);
                inn();
            }
            break;
        case 3:
            if (character_gold<25){
                printf("\nsahip olunan Gold(%d).Yeterli Gold Yok!!!",character_gold);
                inn();
            }else{
                character_happiness+=10;
                character_fatigue-=20;
                character_stamina+=25;
                character_gold-=25;
                control();
                printf("\n Kibleye donup zemzem ictin.-20 Yorgunluk,+10 Mutluluk,+25 Eneji,-25 Gold.\nSahip Oldugun Yorgunluk(%d),Mutluluk(%d),Enerji(%d),Gold(%d)",character_fatigue,character_happiness,character_stamina,character_gold);
                inn();
            }
            break;
        case 4:
            printf("\nHana geri donuyorsunuz");
            inn();
            break;
        default:
            printf("\nYanlis sayi yazdiniz hana geri donuyorunuz.Belirtilen sayilari yaziniz!!!");
            inn();
        }

    case 3:
        if(character_stamina>30){
            if(z<20){
                character_gold+=30+(character_charisma*character_hygiene/100);;
                character_experience+=50;
                character_stamina-=30;
                control();
                printf("\nMuthis sarki soyledin 20 gold fazla aldin.-30 Enerji,+50 xp.\n Sahip oldugunz Gold(%d),Enerji(%d),Tecrübe(%d)"
                       ,character_gold,character_stamina,character_experience);
                inn();
            }else if(z>70){
                character_gold+=5+(character_charisma*character_hygiene/100);
                character_experience+=30;
                character_stamina-=30;
                control();
                printf("\nBugun sesin kotuydu 5 gold az aldin.-30 Enerji,+30 xp.\n Sahip oldugunz Gold(%d),Enerji(%d),Tecrübe(%d)"
                       ,character_gold,character_stamina,character_experience);
                inn();
            }else{
                character_experience+=40;
                character_gold+=10+(character_charisma*character_hygiene/100);
                character_stamina-=30;
                control();
                printf("\nGuzel sarki soyledin, her zamanki musterilerinden her zamanki gold.-30 Eneji,+40 xp.\n Sahip oldugunz Gold(%d),Enerji(%d),Tecrübe(%d)"
                ,character_gold,character_stamina,character_experience);
                inn();
            }
        }else{
        printf("\nYeterli enerjiniz yok!!!");
        inn();
        }
        break;
    case 4:
        printf("\nKoy Meydanina gidiyorsun.\n");
        village_square();
        break;
    default:
        printf("\nYanlis sayi yazdiniz hana geri donuyorunuz.Belirtilen sayilari yaziniz!!!\n");
        inn();
    }
}
void go_to_adventure(){
    int secim,secim2,secim3,secim4,x,y,z,a,b,c;
    printf("\n\t\tMacera Zamani:\n");
    printf("1-Yakin cevreden sifali bitki topla ve avlan.\n");
    printf("2-Ormani kesfe cik (kolay)\n");
    printf("3-Kayaliklari kesfe cik (orta).\n");
    printf("4-Vadiyi kesfe cik (zor).\n");
    printf("5-Koye don.\n");
    printf("Birini Sec:");
    scanf("%d",&secim);
    x=probability(x);
    y=probability(y);
    z=probability(z);
    a=probability(a);
    b=probability(b);
    c=probability(c);
    int bandit1health=banditStats[0][0];
    int bandit2health=banditStats[1][0];
    int bandit3health=banditStats[2][0];
    int bandit4health=banditStats[3][0];
    int bandit5health=banditStats[4][0];
    int bandit6health=banditStats[5][0];
    int bandit7health=banditStats[6][0];
    int bandit8health=banditStats[7][0];
    int bandit9health=banditStats[8][0];
    int bandit10health=banditStats[9][0];

    int character_hunting_prob=character_hunting*4;
    switch(secim){
        case 1:
            printf("1-Sifali bitki ara:\n");
            printf("2-Yabani hayvan avla:\n");
            printf("Birini Sec:");
            scanf("%d",&secim2);
            switch(secim2){
                case 1:
                    if(x<character_hunting_prob*15/100){
                        printf("Sifa otu buldun,+3 can,+5 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar bitki ara\n");
                        character_health+=3;
                        character_experience+=5;
                            printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                                default:
                                    printf("Yanlis sayi yazdiniz, macera menusune geri donuyorsunuz.");
                                    go_to_adventure();

                            }
                    }
                    else if(x<character_hunting_prob*30/100){
                        printf("Yesil yaprak buldun,+3 can,+5 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar bitki ara\n");
                        character_health+=3;
                        character_experience+=5;
                                printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                                default:
                                    printf("Yanlis sayi yazdiniz, macera menusune geri donuyorsunuz.");
                                    go_to_adventure();
                            }
                    }

                    else if(x<character_hunting_prob*45/100){
                        printf("Buldugun ot zehirli cikti,-10 can,-5 tokluk\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar bitki ara\n");
                        character_health+=3;
                        character_experience+=5;
                        printf("Birini Sec:");
                        int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                                default:
                                    printf("Yanlis sayi yazdiniz, macera menusune geri donuyorsunuz.");
                                    go_to_adventure();
                            }
                    }
                    else if(x<character_hunting_prob*60/100){
                        printf("Taze nane buldun,+3 can,+5 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar bitki ara\n");
                        character_health+=3;
                        character_experience+=5;
                                printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                                default:
                                    printf("Yanlis sayi yazdiniz, macera menusune geri donuyorsunuz.");
                                    go_to_adventure();
                            }
                    }
                    else if(x<character_hunting_prob*75/100){
                        printf("Ay isigi koku buldun,+8 can,+10 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar bitki ara\n");
                        character_health+=8;
                        character_experience+=10;
                                printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    }
                    else if(x<character_hunting_prob*90/100){
                        printf("Altinbas otu buldun,+8 can,+10 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar bitki ara\n");
                        character_health+=8;
                        character_experience+=10;
                                printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    }
                    else if(x<character_hunting_prob){
                        printf("Ejder gozu cicegi buldun,+15 can, +10 enerji,+25 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar bitki ara\n");
                        character_health+=15;
                        character_stamina+=10;
                        character_experience+=25;
                                printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    }

                    if(x>character_hunting_prob){
                        printf("Hic bir sey bulamadin.\n 1-Koye don\n2-Tekrar bitki ara\n");
                        printf("Birini Sec:");
                            int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    }
                    break;
                case 2:
                    if (y < character_hunting_prob * 15 / 100) {
                        printf("Tavsan avladin, +3 Can,+5 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar hayvan avla\n");
                        character_health += 3;
                        character_experience+=5;
                        control();
                        printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }

                    } else if (y < character_hunting_prob * 32 / 100) {
                        printf("Keklik avladin, +3 Can,+5 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar hayvan avla\n");
                        character_health += 3;
                        character_experience+=5;
                        control();
                        printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    } else if (y < character_hunting_prob * 48 / 100) {
                        printf("Sincap avladin, +3 Can, +5 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar hayvan avla\n");
                        character_health += 3;
                        character_experience+=5;
                        control();
                        printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    } else if (y < character_hunting_prob * 64 / 100) {
                        printf("Fare avladin, yemeye calistin, zehirlendin. -15 Can, -10 tokluk\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar hayvan avla\n");
                        character_health -= 15;
                        character_stamina -= 10;
                        control();
                        printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    } else if (y < character_hunting_prob * 80 / 100) {
                        printf("Dag kecisi avladin, +8 Can, +10 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar hayvan avla\n");
                        character_health += 8;
                        character_experience+=10;
                        control();
                        printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    } else if (y < character_hunting_prob * 96 / 100) {
                        printf("Ceylan avladin, +8 Can, +10 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar hayvan avla\n");
                        character_health += 8;
                        character_experience+=10;
                        control();
                        printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    } else {
                        printf("Geyik avladin, +15 Can, +10 Enerji, +25 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar hayvan avla\n");
                        character_health += 15;
                        character_stamina += 10;
                        character_experience+=25;
                        control();
                        printf("Birini Sec:");
                                int m;
                            scanf("%d",&m);
                            switch(m){
                                case 1:
                                    printf("Koye donuyorsun.\n");
                                    village_square();
                                    break;
                                case 2:
                                    printf("Macera menusune donuyorsun\n");
                                    go_to_adventure();
                                    break;
                            }
                    }
                    if(x>character_hunting_prob){
                        printf("Hic bir sey bulamadin.\n 1-Koye don\n2-Tekrar bitki ara\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar hayvan avla\n");
                    int m;
                    scanf("%d",&m);
                    switch(m){
                        case 1:
                            printf("Koye donuyorsun.");
                            village_square();
                            break;
                        case 2:
                            printf("Macera menusune donuyorsun");
                            go_to_adventure();
                            break;
                    }
                    }
                    break;
                        default:
                            printf("Yanlis sayi yazdiniz, macera menusune geri donuyorsunuz.");
                            go_to_adventure();

            }
                break;
            case 2:
                printf("Karsina cikabilecek dusman istatistikleri:\n\n");
                printf("Haydut: Saldiri:3 Dayaniklilik:3 Hiz:3 \n");
                printf("Kara Korsan: Saldiri:6 Dayaniklilik:4 Hiz:6\n");
                printf("Karanlik Buyucu: Saldiri:7 Dayaniklilik:5 Hiz:9\n");
                printf("Vahsi Savasci: Saldiri:7 Dayaniklilik:5 Hiz:9\n");
                printf("Orman Kesfi Basliyor:\n\n");
                        if(z<10){
                            if(z<6){
                            printf("Sifa otu buldun, +3 Can, +5 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n");
                            character_health+=3;
                            character_experience+=5;
                            control();
                                printf("Birini Sec:");
                                        int m;
                                    scanf("%d",&m);
                                    switch(m){
                                        case 1:
                                            printf("Koye donuyorsun.\n");
                                            village_square();
                                            break;
                                        case 2:
                                            printf("Macera menusune donuyorsun\n");
                                            go_to_adventure();
                                            break;
                                        default:
                                            yanlis_girdi();
                                            go_to_adventure();


                            }
                            }
                            else if(z<9){
                            printf("Altinbas otu buldun, +8 Can, +10 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n");
                            character_health+=3;
                            character_experience+=5;
                            control();
                                printf("Birini Sec:");
                                        int m;
                                    scanf("%d",&m);
                                    switch(m){
                                        case 1:
                                            printf("Koye donuyorsun.\n");
                                            village_square();
                                            break;
                                        case 2:
                                            printf("Macera menusune donuyorsun\n");
                                            go_to_adventure();
                                            break;
                                        default:
                                            yanlis_girdi();
                                            go_to_adventure();

                            }
                            }
                            else if(z<10){
                            printf("Ejder gozu cicegi buldun, +15 Can, +25 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n");
                            character_health+=3;
                            character_experience+=5;
                            control();
                            printf("Birini Sec:");
                                        int m;
                                    scanf("%d",&m);
                                    switch(m){
                                        case 1:
                                            printf("Koye donuyorsun.\n");
                                            village_square();
                                            break;
                                        case 2:
                                            printf("Macera menusune donuyorsun\n");
                                            go_to_adventure();
                                            break;
                                        default:
                                            yanlis_girdi();
                                            go_to_adventure();

                            }
                            }
                        }
                        else if(z<30){
                            if(z<20){
                            printf("Yabani kopek saldirdi, -3 Can, +5 xp");
                            character_health-=3;
                            character_experience+=5;
                            control();
                                printf("Birini Sec:");
                                        int m;
                                    scanf("%d",&m);
                                    switch(m){
                                        case 1:
                                            printf("Koye donuyorsun.\n");
                                            village_square();
                                            break;
                                        case 2:
                                            printf("Macera menusune donuyorsun\n");
                                            go_to_adventure();
                                            break;
                                        default:
                                            yanlis_girdi();
                                            go_to_adventure();


                            }
                            }
                            else if(z<27){
                            printf("Kurt saldirdi, -8 Can, +10 xp");
                            character_health-=8;
                            character_experience+=10;
                            control();
                                printf("Birini Sec:");
                                        int m;
                                    scanf("%d",&m);
                                    switch(m){
                                        case 1:
                                            printf("Koye donuyorsun.\n");
                                            village_square();
                                            break;
                                        case 2:
                                            printf("Macera menusune donuyorsun\n");
                                            go_to_adventure();
                                            break;
                                        default:
                                            yanlis_girdi();
                                            go_to_adventure();

                            }
                            }
                            else if(z<30){
                            printf("Ayi saldirdi, -20 Can, +30 xp");
                            character_health-=20;
                            character_experience+=30;
                            control();
                                printf("Birini Sec:");
                                        int m;
                                    scanf("%d",&m);
                                    switch(m){
                                        case 1:
                                            printf("Koye donuyorsun.\n");
                                            village_square();
                                            break;
                                        case 2:
                                            printf("Macera menusune donuyorsun\n");
                                            go_to_adventure();
                                            break;
                                        default:
                                            yanlis_girdi();
                                            go_to_adventure();

                            }
                            }
                        }
                        else if(z>30){
                            if(z<60){

                            printf("Haydut Gorundu:\n1-Saldir\n2-Kac\n\n");
                                printf("Secimini yap:");
                                scanf("%d",&secim3);
                                switch(secim3){
                                    case 1:
                                        printf("1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-10 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -20 stamina)\n",sneak_attack_chance(0),brawl_chance(0));
                                                printf("Secimini yap:");
                                                scanf("%d",&secim4);
                                                switch(secim4){
                                                case 1:

                                                    character_stamina-=10;
                                                    control();
                                                    if(character_stamina<=0){
                                                        printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                        village_square();
                                                    }
                                                    printf("sans%d sans%d",a,sneak_attack_chance(0));
                                                    if(a<sneak_attack_chance(0)){
                                                        printf("\n\nSaldiriniz basarili haydutu etkisiz hale getirdiniz,+5 Altin,+10 xp\n");
                                                        character_gold+=5;
                                                        character_experience+=10;
                                                        control();
                                                    }else{
                                                        character_health-=4*banditStats[0][1]-character_durability*4/100-10;
                                                        printf("Saldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                        control();
                                                        while(bandit1health>0 && character_health>0){
                                                            a=probability(a);
                                                            if(a<brawl_chance(0)){

                                                                bandit1health-=4*(character_strength)-(banditStats[0][2])*4/100;
                                                                character_stamina-=10;
                                                                control();
                                                                    if(character_stamina<=0){
                                                                            printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                            village_square();
                                                                    }
                                                                if(bandit1health<=0){
                                                                        printf("Haydutu etkisiz hale getirdiniz,+5 Altin,+25 xp");
                                                                        character_gold+=5;
                                                                        character_experience+=25;
                                                                        character_fatigue+=10;
                                                                        control();
                                                                }else{
                                                                            printf("Hasar verdin,-10 Enerji,Enerjin(%d). Haydutun cani:(%d)\n",character_stamina,bandit1health);
                                                                }
                                                            }else{
                                                                    character_health-=4*banditStats[0][1]-character_durability*4/100;
                                                                    control();
                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                }
                                                        }
                                                    }
                                                    break;

                                                case 2:
                                                    character_stamina-=20;
                                                    control();
                                                     if(character_stamina<=0){
                                                        printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                        village_square();
                                                     }
                                                    while(bandit1health>0 && character_health>0){
                                                            a=probability(a);
                                                            printf("\nsans:%d sans:%d\n",a,brawl_chance(0));
                                                            if(a<brawl_chance(0)){

                                                                bandit1health-=4*(character_strength)-(banditStats[0][2])*4/100;
                                                                character_stamina-=10;
                                                                control();
                                                                if(bandit1health<=0){
                                                                        printf("Haydutu etkisiz hale getirdiniz,+5 Altin,+25 xp");
                                                                        character_gold+=5;
                                                                        character_experience+=25;
                                                                        character_fatigue+=10;
                                                                        control();
                                                                }else{
                                                                            printf("Hasar verdin,-10 Enerji. Haydutun cani:(%d)\n",bandit1health);
                                                                }
                                                            }else{
                                                                    character_health-=4*banditStats[0][1]-character_durability*4/100;
                                                                    control();
                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                            }
                                                    }

                                                }
                                                break;
                                            case 2:
                                                if(a<sneaking_chance(0)){
                                                    if(character_stamina<10){
                                                        character_health-=10;
                                                        control();
                                                        printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Caniniz(%d)",character_health);
                                                        village_square();
                                                    }else{
                                                        character_stamina-=10;
                                                        control();
                                                        printf("Basariyla kactiniz.-10 Enerji.Enerjiniz(%d)",character_stamina);
                                                        village_square();
                                                    }
                                                }
                                                break;
                                            default:
                                                yanlis_girdi();
                                                go_to_adventure();
                                }







                        }


                        else if(z<85){
                                    printf("Kara Korsan Gorundu:\n1-Saldir\n2-Kac\n\n");
                                        printf("Secimini yap:");
                                        scanf("%d",&secim3);
                                        switch(secim3){
                                            case 1:
                                                printf("1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-15 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -30 stamina)\n",sneak_attack_chance(1),brawl_chance(1));
                                                        printf("Secimini yap:");
                                                        scanf("%d",&secim4);
                                                        switch(secim4){

                                                        case 1:
                                                            character_stamina-=15;
                                                            control();
                                                             if(character_stamina<=0){
                                                                printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                village_square();
                                                             }
                                                            if(b<sneak_attack_chance(1)){
                                                                printf("\nSaldiriniz basarili haydutu etkisiz hale getirdiniz,+10 Altin,+50 xp\n");
                                                                character_gold+=15;
                                                                character_experience+=50;
                                                                character_fatigue+=15;
                                                                control();
                                                            }else{
                                                                character_health-=4*banditStats[1][1]-character_durability*4/100-10;
                                                                printf("\nSaldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                                control();
                                                                while(bandit2health>0 && character_health>0){
                                                                    if(c<brawl_chance(1)){
                                                                        character_stamina-=15;
                                                                        control();
                                                                        bandit2health-=4*(character_strength)-(banditStats[1][2])*4/100;
                                                                        if(bandit2health<=0){
                                                                                printf("\nHaydutu etkisiz hale getirdiniz,+15 Altin,+50 xp");
                                                                                character_gold+=15;
                                                                                character_experience+=50;
                                                                                character_fatigue+=20;
                                                                                control();
                                                                        }else{
                                                                                    printf("\nHasar verdin,-15 enerji. Haydutun cani:(%d)\n",bandit2health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[1][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                        }
                                                                }
                                                            break;

                                                        case 2:
                                                            character_stamina-=30;
                                                            control();
                                                             if(character_stamina<=0){
                                                                printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                village_square();
                                                            }
                                                            while(bandit2health>0 && character_health>0){
                                                                    if(c<brawl_chance(1)){
                                                                        character_stamina-=20;
                                                                        bandit2health-=4*character_strength-banditStats[1][2]*4/100;
                                                                        control();
                                                                        if(bandit2health<=0){
                                                                                printf("Haydutu etkisiz hale getirdiniz,+15 Altin,+50 xp");
                                                                                character_gold+=10;
                                                                                character_experience+=50;
                                                                                character_fatigue+=20;
                                                                                control();
                                                                        }else{
                                                                                    printf("Hasar verdin. Haydutun cani:(%d)\n",bandit2health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[1][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                    }
                                                            }
                                                            break;
                                                            default:
                                                                yanlis_girdi();
                                                                go_to_adventure();
                                                        }
                                                        }
                                                        case 2:
                                                            if(a<sneaking_chance(1)){
                                                                if(character_stamina<10){
                                                                    character_health-=10;
                                                                    control();
                                                                    printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Canınız(%d)",character_health);
                                                                    village_square();
                                                                }else{
                                                                    character_stamina-=10;
                                                                    control();
                                                                    printf("Basariyla kactiniz.-10 Enerji.Enerjiniz(%d)",character_stamina);
                                                                    village_square();
                                                                }
                                                            }
                                                        break;
                                                    default:
                                                        yanlis_girdi();
                                                        go_to_adventure();

                                        }
                        }
                        else if(z<95){
                                    printf("Karanlik Buyucu Gorundu:\n1-Saldir\n2-Kac");
                                        printf("Secimini yap:");
                                        scanf("%d",&secim3);
                                        switch(secim3){
                                            case 1:
                                                printf("1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-20 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -40 stamina)\n",sneak_attack_chance(2),brawl_chance(2));
                                                        scanf("%d",&secim4);
                                                        switch(secim4){

                                                        case 1:
                                                            character_stamina-=20;
                                                            control();
                                                            if(character_stamina<=0){
                                                                printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                village_square();
                                                            }
                                                            if(b<sneak_attack_chance(2)){
                                                                printf("Saldiriniz basarili haydutu etkisiz hale getirdiniz,+25 Altin,+100 xp\n");
                                                                character_gold+=25;
                                                                character_experience+=100;
                                                                control();
                                                            }else{
                                                                printf("Saldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                                control();
                                                                while(bandit3health && character_health>0){
                                                                    if(c<brawl_chance(2)){
                                                                        character_stamina-=30;
                                                                        control();
                                                                        if(character_stamina<=0){
                                                                            printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                            village_square();
                                                                        }
                                                                        bandit3health-=4*(character_strength)-(banditStats[2][2])*4/100;
                                                                        if(bandit3health<=0){
                                                                                printf("Haydutu etkisiz hale getirdiniz,+25 Altin,+100 xp");
                                                                                character_gold+=25;
                                                                                character_experience+=100;
                                                                                character_fatigue+=30;
                                                                                control();
                                                                        }else{
                                                                                    printf("Hasar verdin. Haydutun cani:(%d)\n",bandit3health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[2][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                        }
                                                                }
                                                            break;
                                                        default:
                                                            yanlis_girdi();
                                                            go_to_adventure();

                                                        case 2:
                                                            character_stamina-=40;
                                                            control();
                                                                if(character_stamina<=0){
                                                                    printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                    village_square();
                                                                }
                                                            while(bandit3health>0 && character_health>0){
                                                                    if(c<brawl_chance(2)){
                                                                        character_stamina-=30;
                                                                        control();
                                                                        if(character_stamina<=0){
                                                                            printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                            village_square();
                                                                        }
                                                                        if(character_stamina<=0){
                                                                            printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                            village_square();
                                                                        }
                                                                        bandit3health-=4*character_strength-banditStats[2][2]*4/100;
                                                                        if(bandit3health<=0){
                                                                                printf("Haydutu etkisiz hale getirdiniz,+25 Altin,+100 xp");
                                                                                character_gold+=25;
                                                                                character_experience+=100;
                                                                                character_fatigue+=30;
                                                                        }else{
                                                                                    printf("Hasar verdin. Haydutun cani:(%d)\n",bandit3health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[2][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                    }
                                                            }
                                                            break;
                                                        }
                                                        }
                                                        case 2:
                                                            if(a<sneaking_chance(0)){
                                                                if(character_stamina<10){
                                                                    character_health-=10;
                                                                    control();
                                                                    printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Canınız(%d)",character_health);
                                                                    village_square();
                                                                }else{
                                                                    character_stamina-=10;
                                                                    control();
                                                                    printf("Basariyla kactiniz.-10 Enerji.Enerjiniz(%d)",character_stamina);
                                                                    village_square();
                                                                }
                                                            }
                                                            break;
                                                        default:
                                                            yanlis_girdi();
                                                            go_to_adventure();
                                        }
                        }
                            else if(z<100){
                                    printf("Vahsi Savasci Gorundu:\n1-Saldir\n2-Kac\n\n");
                                        printf("Secimini yap:");
                                        scanf("%d",&secim3);
                                        switch(secim3){
                                            case 1:
                                                printf("1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-25 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -35 stamina)\n",sneak_attack_chance(3),brawl_chance(3));
                                                        printf("Secimini yap:");
                                                        scanf("%d",&secim4);
                                                        switch(secim4){

                                                        case 1:
                                                            character_stamina-=25;
                                                            control();
                                                            if(character_stamina<=0){
                                                                printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                village_square();
                                                            }
                                                            if(c<sneak_attack_chance(3)){
                                                                printf("Saldiriniz basarili haydutu etkisiz hale getirdiniz,+40 Altin,+150 xp\n");
                                                                character_gold+=40;
                                                                character_experience+=150;
                                                            }else{
                                                                printf("Saldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                                control();
                                                                while(bandit4health>0 && character_health>0){
                                                                    if(c<brawl_chance(3)){
                                                                        bandit4health-=4*(character_strength)-(banditStats[3][2])*4/100;
                                                                        if(bandit4health<=0){
                                                                                printf("Haydutu etkisiz hale getirdiniz,+40 Altin,+150 xp");
                                                                                character_gold+=40;
                                                                                character_experience+=150;
                                                                        }else{
                                                                                    printf("Hasar verdin. Haydutun cani:(%d)\n",bandit4health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[3][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                        }
                                                                }
                                                            break;

                                                        case 2:
                                                            character_stamina-=35;
                                                            control();
                                                            if(character_stamina<=0){
                                                                printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                village_square();
                                                            }

                                                            while(bandit4health>0 && character_health>0){
                                                                    character_stamina-=40;
                                                                    control();
                                                                    if(character_stamina<=0){
                                                                        printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                        village_square();
                                                                    }
                                                                    if(c<brawl_chance(3)){
                                                                        bandit4health-=4*character_strength-banditStats[3][2]*4/100;
                                                                        if(bandit4health<=0){
                                                                                printf("Haydutu etkisiz hale getirdiniz,+40 Altin,+150 xp");
                                                                                character_gold+=40;
                                                                                character_experience+=150;
                                                                        }else{
                                                                                    printf("Hasar verdin. Haydutun cani:(%d)\n",bandit4health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[3][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                    }
                                                            }
                                                            break;
                                                        default:
                                                            yanlis_girdi();
                                                            go_to_adventure();
                                                        }
                                                    }
                                             case 2:
                                                if(a<sneaking_chance(0)){
                                                    if(character_stamina<10){
                                                        character_health-=10;
                                                        control();
                                                        printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Canınız(%d)",character_health);
                                                        village_square();
                                                    }else{
                                                        character_stamina-=10;
                                                        control();
                                                        printf("Basariyla kactiniz.-10 Enerji.Enerjiniz(%d)",character_stamina);
                                                        village_square();
                                                    }
                                                }
                                                 break;
                                            default:
                                                yanlis_girdi();
                                                go_to_adventure();
                                        }
                            }

                        }

            case 3:
                printf("Karsina cikabilecek dusman istatistikleri:\n\n");
                printf("Demir Kral: Saldiri:12 Dayaniklilik:10 Hiz:13 \n");
                printf("Yikim Yargici Saldiri:16 Dayaniklilik:15 Hiz:8\n");
                printf("Celik Katil: Saldiri:15 Dayaniklilik:13 Hiz:18\n");
                printf("Kayalik Kesfi Basliyor:\n\n");
                        if(z<5){
                            if(z<3){
                                    printf("Sifa otu buldun, +3 Can, +5 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                    character_health+=3;
                                    character_experience+=5;
                                    control();
                                        printf("Birini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                            else if(z<4){
                                    printf("Altinbas otu buldun, +8 Can, +10 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n");
                                    character_health+=8;
                                    character_experience+=10;
                                    control();
                                        printf("Birini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                            else if(z<5){
                                    printf("Ejder gozu cicegi buldun, +15 Can, +25 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                    character_health+=15;
                                    character_experience+=25;
                                    control();
                                    printf("Birini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                                }
                            else if(z<15){
                                    if(z<10){
                                    printf("Yabani kopek saldirdi, -3 Can, +5 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                    character_health-=3;
                                    character_experience+=5;
                                    control();
                                        printf("Birini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                                    else if(z<13){
                                    printf("Kurt saldirdi, -8 Can, +10 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                    character_health-=8;
                                    character_experience+=10;
                                    control();
                                        printf("Birini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                                    else if(z<15){
                                    printf("Ayi saldirdi, -20 Can, +30 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                    character_health-=20;
                                    character_experience+=30;
                                    control();
                                        printf("Birini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                                }
                            else if(z>15){
                                    if(z<55){

                                    printf("Demir Kral Gorundu:\n1-Saldir\n2-Kac\n\n");
                                        printf("Secimini yap:");
                                        scanf("%d",&secim3);
                                        switch(secim3){
                                            case 1:
                                                printf("\n\n1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-30 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -40 stamina)\n",sneak_attack_chance(4),brawl_chance(4));
                                                        printf("Secimini yap:");
                                                        scanf("%d",&secim4);
                                                        switch(secim4){
                                                        case 1:

                                                            character_stamina-=30;
                                                            control();
                                                            if(character_stamina<=0){
                                                                printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                village_square();
                                                            }
                                                            if(a<sneak_attack_chance(4)){
                                                                printf("\n\nSaldiriniz basarili haydutu etkisiz hale getirdiniz,+50 Altin,+200 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                                                character_gold+=50;
                                                                character_experience+=200;
                                                                control();
                                                                 printf("Birini Sec:");
                                                                        int m;
                                                                    scanf("%d",&m);
                                                                    switch(m){
                                                                        case 1:
                                                                            printf("Koye donuyorsun.\n");
                                                                            village_square();
                                                                            break;
                                                                        case 2:
                                                                            printf("Macera menusune donuyorsun\n");
                                                                            go_to_adventure();
                                                                            break;
                                                                            }
                                                                        default:
                                                                            yanlis_girdi();
                                                                            go_to_adventure();

                                                            }else{
                                                                character_health-=4*banditStats[4][1]-character_durability*4/100-10;
                                                                printf("Saldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                                control();
                                                                while(bandit1health>0 && character_health>0){
                                                                    a=probability(a);
                                                                    if(a<brawl_chance(4)){

                                                                        bandit1health-=4*(character_strength)-(banditStats[4][2])*4/100;
                                                                        character_stamina-=30;
                                                                        control();
                                                                            if(character_stamina<=0){
                                                                                    printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                                    village_square();
                                                                            }
                                                                        if(bandit1health<=0){
                                                                                printf("Haydutu etkisiz hale getirdiniz,+50 Altin,+200 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                                                                character_gold+=50;
                                                                                character_experience+=200;
                                                                                character_fatigue+=30;
                                                                                control();
                                                                                    printf("Birini Sec:");
                                                                                        int m;
                                                                                    scanf("%d",&m);
                                                                                    switch(m){
                                                                                        case 1:
                                                                                            printf("Koye donuyorsun.\n");
                                                                                            village_square();
                                                                                            break;
                                                                                        case 2:
                                                                                            printf("Macera menusune donuyorsun\n");
                                                                                            go_to_adventure();
                                                                                            break;
                                                                                        default:
                                                                                            yanlis_girdi();
                                                                                            go_to_adventure();
                                                                                            }
                                                                        }else{
                                                                                    printf("Hasar verdin,-30 Enerji,Enerjin(%d). Haydutun cani:(%d)\n",character_stamina,bandit1health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[4][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                        }
                                                                }
                                                            }
                                                            break;

                                                        case 2:
                                                            character_stamina-=40;
                                                            control();
                                                             if(character_stamina<=0){
                                                                printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                village_square();
                                                             }
                                                            while(bandit1health>0 && character_health>0){
                                                                    a=probability(a);
                                                                    if(a<brawl_chance(4)){

                                                                        bandit1health-=4*(character_strength)-(banditStats[4][2])*4/100;
                                                                        character_stamina-=30;
                                                                        control();
                                                                        if(bandit1health<=0){
                                                                                printf("Haydutu etkisiz hale getirdiniz,+50 Altin,+200 xp\n\t\t Ne yapmak istersiniz?\n1-Koye don\n2-Tekrar maceraya atil");
                                                                                character_gold+=50;
                                                                                character_experience+=200;
                                                                                character_fatigue+=30;
                                                                                control();
                                                                        }else{
                                                                                    printf("Hasar verdin,-30 Enerji. Haydutun cani:(%d)\n",bandit1health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[4][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                    }
                                                            }

                                                        }
                                                        break;
                                                    case 2:
                                                        if(a<sneaking_chance(0)){
                                                            if(character_stamina<10){
                                                                character_health-=10;
                                                                control();
                                                                printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Canınız(%d)",character_health);
                                                                village_square();
                                                            }else{
                                                                character_stamina-=10;
                                                                control();
                                                                printf("Basariyla kactiniz.-10 Enerji.Enerjiniz(%d)",character_stamina);
                                                                village_square();
                                                            }
                                                        }
                                                        break;
                                                    default:
                                                        yanlis_girdi();
                                                        go_to_adventure();
                                        }
                                }


                                else if(z<80){
                                            printf("Yikim Yargici Gorundu:\n1-Saldir\n2-Kac\n\n");
                                                printf("Secimini yap:");
                                                scanf("%d",&secim3);
                                                switch(secim3){
                                                    case 1:
                                                        printf("1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-35 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -45 stamina)\n",sneak_attack_chance(5),brawl_chance(5));
                                                                printf("Secimini yap:");
                                                                scanf("%d",&secim4);
                                                                switch(secim4){

                                                                case 1:
                                                                    character_stamina-=35;
                                                                    control();
                                                                     if(character_stamina<=0){
                                                                        printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                        village_square();
                                                                     }
                                                                    if(b<sneak_attack_chance(5)){
                                                                        printf("\nSaldiriniz basarili haydutu etkisiz hale getirdiniz,+60 Altin,+250 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                                                        character_gold+=60;
                                                                        character_experience+=250;
                                                                        character_fatigue+=35;
                                                                        control();
                                                                    }else{
                                                                        character_health-=4*banditStats[5][1]-character_durability*4/100-10;
                                                                        printf("\nSaldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                                        control();
                                                                        while(bandit2health>0 && character_health>0){
                                                                            if(c<brawl_chance(1)){
                                                                                character_stamina-=35;
                                                                                control();
                                                                                bandit2health-=4*(character_strength)-(banditStats[5][2])*4/100;
                                                                                if(bandit2health<=0){
                                                                                        printf("\nHaydutu etkisiz hale getirdiniz,+60 Altin,+250 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                                                                        character_gold+=60;
                                                                                        character_experience+=250;
                                                                                        character_fatigue+=10;
                                                                                        control();
                                                                                }else{
                                                                                            printf("\nHasar verdin,-35 enerji. Haydutun cani:(%d)\n",bandit2health);
                                                                                }
                                                                            }else{
                                                                                    character_health-=4*banditStats[5][1]-character_durability*4/100;
                                                                                    control();
                                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                                }
                                                                        }
                                                                    break;

                                                                case 2:
                                                                    character_stamina-=30;
                                                                    control();
                                                                     if(character_stamina<=0){
                                                                        printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                        village_square();
                                                                    }
                                                                    while(bandit2health>0 && character_health>0){
                                                                            if(c<brawl_chance(1)){
                                                                                character_stamina-=20;
                                                                                bandit2health-=4*character_strength-banditStats[1][2]*4/100;
                                                                                control();
                                                                                if(bandit2health<=0){
                                                                                        printf("Haydutu etkisiz hale getirdiniz,+60 Altin,+250 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil");
                                                                                        character_gold+=60;
                                                                                        character_experience+=250;
                                                                                        character_fatigue+=35;
                                                                                        control();
                                                                                }else{
                                                                                            printf("Hasar verdin. Haydutun cani:(%d)\n",bandit2health);
                                                                                }
                                                                            }else{
                                                                                    character_health-=4*banditStats[1][1]-character_durability*4/100;
                                                                                    control();
                                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                            }
                                                                    }
                                                                    break;
                                                                default:
                                                                    yanlis_girdi();
                                                                    go_to_adventure();
                                                                }
                                                                }
                                                                case 2:
                                                                    if(a<sneaking_chance(1)){
                                                                        if(character_stamina<10){
                                                                            character_health-=10;
                                                                            control();
                                                                            printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Canınız(%d)",character_health);
                                                                            village_square();
                                                                        }else{
                                                                            character_stamina-=10;
                                                                            control();
                                                                            printf("Basariyla kactiniz.-10 Enerji.Enerjiniz(%d)",character_stamina);
                                                                            village_square();
                                                                        }
                                                                    }
                                                                    break;
                                                                default:
                                                                    yanlis_girdi();
                                                                    go_to_adventure();
                                                }
                                }
                                else if(z<100){
                                            printf("Celik Katil Gorundu:\n1-Saldir\n2-Kac");
                                                printf("Secimini yap:");
                                                scanf("%d",&secim3);
                                                switch(secim3){
                                                    case 1:
                                                        printf("1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-40 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -50 stamina)\n",sneak_attack_chance(6),brawl_chance(6));
                                                                scanf("%d",&secim4);
                                                                switch(secim4){

                                                                case 1:
                                                                    character_stamina-=40;
                                                                    control();
                                                                    if(character_stamina<=0){
                                                                        printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                        village_square();
                                                                    }
                                                                    if(b<sneak_attack_chance(6)){
                                                                        printf("Saldiriniz basarili haydutu etkisiz hale getirdiniz,+80 Altin,+350 xp\n");
                                                                        character_gold+=80;
                                                                        character_experience+=350;
                                                                        control();
                                                                    }else{
                                                                        printf("Saldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                                        control();
                                                                        while(bandit3health && character_health>0){
                                                                            if(c<brawl_chance(6)){
                                                                                character_stamina-=30;
                                                                                control();
                                                                                if(character_stamina<=0){
                                                                                    printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                                    village_square();
                                                                                }
                                                                                bandit3health-=4*(character_strength)-(banditStats[6][2])*4/100;
                                                                                if(bandit3health<=0){
                                                                                        printf("Haydutu etkisiz hale getirdiniz,+80 Altin,+350 xp");
                                                                                        character_gold+=80;
                                                                                        character_experience+=350;
                                                                                        character_fatigue+=40;
                                                                                        control();
                                                                                }else{
                                                                                            printf("Hasar verdin. Haydutun cani:(%d)\n",bandit3health);
                                                                                }
                                                                            }else{
                                                                                    character_health-=4*banditStats[6][1]-character_durability*4/100;
                                                                                    control();
                                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                                }
                                                                        }
                                                                    break;

                                                                case 2:
                                                                    character_stamina-=40;
                                                                    control();
                                                                        if(character_stamina<=0){
                                                                            printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                            village_square();
                                                                        }
                                                                    while(bandit3health>0 && character_health>0){
                                                                            if(c<brawl_chance(6)){
                                                                                character_stamina-=30;
                                                                                control();
                                                                                if(character_stamina<=0){
                                                                                    printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                                    village_square();
                                                                                }
                                                                                if(character_stamina<=0){
                                                                                    printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.");
                                                                                    village_square();
                                                                                }
                                                                                bandit3health-=4*character_strength-banditStats[6][2]*4/100;
                                                                                if(bandit3health<=0){
                                                                                        printf("Haydutu etkisiz hale getirdiniz,+80 Altin,+350 xp");
                                                                                        character_gold+=80;
                                                                                        character_experience+=350;
                                                                                        character_fatigue+=40;
                                                                                }else{
                                                                                            printf("Hasar verdin. Haydutun cani:(%d)\n",bandit3health);
                                                                                }
                                                                            }else{
                                                                                    character_health-=4*banditStats[6][1]-character_durability*4/100;
                                                                                    control();
                                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                            }
                                                                    }
                                                                    break;
                                                                default:
                                                                    yanlis_girdi();
                                                                    go_to_adventure();
                                                                }
                                                                }
                                                                case 2:
                                                                    if(a<sneaking_chance(6)){
                                                                        if(character_stamina<10){
                                                                            character_health-=10;
                                                                            control();
                                                                            printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Canınız(%d)",character_health);
                                                                            village_square();
                                                                        }else{
                                                                            character_stamina-=10;
                                                                            control();
                                                                            printf("Basariyla kactiniz.-10 Enerji.Enerjiniz(%d)",character_stamina);
                                                                            village_square();
                                                                        }
                                                                    }
                                                                    break;
                                                                default:
                                                                    yanlis_girdi();
                                                                    go_to_adventure();
                                                }
                                }


                        }

            case 4:
                if(character_level<40){
                    printf("Seviyeniz cok dusuk, minimum 40 seviye onerilir.\nYine de devam etmek istiyor musunuz?\n\n1-Koye don\n2-Devam et");
                    int m=0;
                    scanf("%d",&m);
                    switch(m){
                        case 1:
                            printf("Koye donuyorsunuz.");
                            village_square();
                            break;
                        case 2:


                printf("Karsina cikabilecek dusman istatistikleri:\n\n");
                printf("Vadi Efendisi: Saldiri:18 Dayaniklilik:19 Hiz:20 \n");
                printf("Zehirli Avcı: Saldiri:21 Dayaniklilik:17 Hiz:24\n");
                printf("Karanlık Lord: Saldiri:24 Dayaniklilik:24 Hiz:22\n");
                printf("Vadi Kesfi Basliyor\n\n");
                        if(z<5){
                            if(z<3){
                                    printf("Sifa otu buldun, +3 Can, +5 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                    character_health+=3;
                                    character_experience+=5;
                                    control();
                                        printf("Birini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                            else if(z<4){
                                    printf("\nAltinbas otu buldun, +8 Can, +10 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n");
                                    character_health+=8;
                                    character_experience+=10;
                                    control();
                                        printf("\nBirini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                            else if(z<5){
                                    printf("\nEjder gozu cicegi buldun, +15 Can, +25 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n");
                                    character_health+=15;
                                    character_experience+=25;
                                    control();
                                    printf("\nBirini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("\nKoye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("\nMacera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                                }
                            else if(z<15){
                                    if(z<10){
                                    printf("\nYabani kopek saldirdi, -3 Can, +5 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                    character_health-=3;
                                    character_experience+=5;
                                    control();
                                        printf("\nBirini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("\nKoye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("\nMacera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                                    else if(z<13){
                                    printf("\nKurt saldirdi, -8 Can, +10 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                    character_health-=8;
                                    character_experience+=10;
                                    control();
                                        printf("Birini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                                    else if(z<15){
                                    printf("Ayi saldirdi, -20 Can, +30 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                    character_health-=20;
                                    character_experience+=30;
                                    control();
                                        printf("\nBirini Sec:");
                                                int m;
                                            scanf("%d",&m);
                                            switch(m){
                                                case 1:
                                                    printf("Koye donuyorsun.\n");
                                                    village_square();
                                                    break;
                                                case 2:
                                                    printf("Macera menusune donuyorsun\n");
                                                    go_to_adventure();
                                                    break;
                                                default:
                                                    yanlis_girdi();
                                                    go_to_adventure();
                                    }
                                    }
                                }
                            else if(z>15){
                                    if(z<55){

                                    printf("Vadi Efendisi Gorundu:\n1-Saldir\n2-Kac\n\n");
                                        printf("Secimini yap:");
                                        scanf("%d",&secim3);
                                        switch(secim3){
                                            case 1:
                                                printf("\n\n1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-70 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -80 stamina)\n",sneak_attack_chance(7),brawl_chance(7));
                                                        printf("Secimini yap:");
                                                        scanf("%d",&secim4);
                                                        switch(secim4){
                                                        case 1:

                                                            character_stamina-=70;
                                                            control();
                                                            if(character_stamina<=0){
                                                                printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n");
                                                                village_square();
                                                            }
                                                            if(a<sneak_attack_chance(7)){
                                                                printf("\n\nSaldiriniz basarili haydutu etkisiz hale getirdiniz,+100 Altin,+500 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                                                character_gold+=100;
                                                                character_experience+=500;
                                                                control();
                                                                 printf("Birini Sec:");
                                                                        int m;
                                                                    scanf("%d",&m);
                                                                    switch(m){
                                                                        case 1:
                                                                            printf("Koye donuyorsun.\n");
                                                                            village_square();
                                                                            break;
                                                                        case 2:
                                                                            printf("Macera menusune donuyorsun\n");
                                                                            go_to_adventure();
                                                                            break;

                                                                        default:
                                                                            yanlis_girdi();
                                                                            go_to_adventure();
                                                                    }

                                                            }else{
                                                                character_health-=4*banditStats[7][1]-character_durability*4/100-10;
                                                                printf("Saldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                                control();
                                                                while(bandit1health>0 && character_health>0){
                                                                    a=probability(a);
                                                                    if(a<brawl_chance(7)){

                                                                        bandit1health-=4*(character_strength)-(banditStats[7][2])*4/100;
                                                                        character_stamina-=70;
                                                                        control();
                                                                            if(character_stamina<=0){
                                                                                    printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n");
                                                                                    village_square();
                                                                            }
                                                                        if(bandit1health<=0){
                                                                                printf("Haydutu etkisiz hale getirdiniz,+100 Altin,+500 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                                                                character_gold+=100;
                                                                                character_experience+=500;
                                                                                character_fatigue+=50;
                                                                                control();
                                                                                    printf("Birini Sec:");
                                                                                        int m;
                                                                                    scanf("%d",&m);
                                                                                    switch(m){
                                                                                        case 1:
                                                                                            printf("Koye donuyorsun.\n");
                                                                                            village_square();
                                                                                            break;
                                                                                        case 2:
                                                                                            printf("Macera menusune donuyorsun\n");
                                                                                            go_to_adventure();
                                                                                            break;
                                                                                        default:
                                                                                            yanlis_girdi();
                                                                                            go_to_adventure();
                                                                                            }
                                                                        }else{
                                                                                    printf("Hasar verdin,-70 Enerji,Enerjin(%d). Haydutun cani:(%d)\n",character_stamina,bandit1health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[7][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                        }
                                                                }
                                                            }
                                                            break;

                                                        case 2:
                                                            character_stamina-=80;
                                                            control();
                                                             if(character_stamina<=0){
                                                                printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n\n");
                                                                village_square();
                                                             }
                                                            while(bandit1health>0 && character_health>0){
                                                                    a=probability(a);
                                                                    if(a<brawl_chance(7)){

                                                                        bandit1health-=4*(character_strength)-(banditStats[7][2])*4/100;
                                                                        character_stamina-=70;
                                                                        control();
                                                                        if(bandit1health<=0){
                                                                                printf("Haydutu etkisiz hale getirdiniz,+100 Altin,+500 xp\n\t\t Ne yapmak istersiniz?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                                                                character_gold+=100;
                                                                                character_experience+=500;
                                                                                character_fatigue+=50;
                                                                                control();
                                                                                    printf("Birini Sec:");
                                                                                        int m;
                                                                                    scanf("%d",&m);
                                                                                    switch(m){
                                                                                        case 1:
                                                                                            printf("Koye donuyorsun.\n");
                                                                                            village_square();
                                                                                            break;
                                                                                        case 2:
                                                                                            printf("Macera menusune donuyorsun\n");
                                                                                            go_to_adventure();
                                                                                            break;

                                                                                        default:
                                                                                            yanlis_girdi();
                                                                                            go_to_adventure();
                                                                                    }

                                                                        }else{
                                                                                    printf("Hasar verdin,-70 Enerji. Haydutun cani:(%d)\n",bandit1health);
                                                                        }
                                                                    }else{
                                                                            character_health-=4*banditStats[4][1]-character_durability*4/100;
                                                                            control();
                                                                            printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                    }
                                                            }

                                                        }
                                                        break;
                                                    case 2:
                                                        if(a<sneaking_chance(0)){
                                                            if(character_stamina<10){
                                                                character_health-=10;
                                                                control();
                                                                printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Canınız(%d)\n",character_health);
                                                                village_square();
                                                            }else{
                                                                character_stamina-=10;
                                                                control();
                                                                printf("Basariyla kactiniz.-10 Enerji.Enerjiniz(%d)\n",character_stamina);
                                                                village_square();
                                                            }
                                                        }
                                                        break;
                                                    default:
                                                        yanlis_girdi();
                                                        go_to_adventure();
                                        }
                                }


                                else if(z<80){
                                            printf("Zehirli Avci Gorundu:\n1-Saldir\n2-Kac\n\n");
                                                printf("Secimini yap:");
                                                scanf("%d",&secim3);
                                                switch(secim3){
                                                    case 1:
                                                        printf("1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-80 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -90 stamina)\n",sneak_attack_chance(8),brawl_chance(5));
                                                                printf("Secimini yap:");
                                                                scanf("%d",&secim4);
                                                                switch(secim4){

                                                                case 1:
                                                                    character_stamina-=35;
                                                                    control();
                                                                     if(character_stamina<=0){
                                                                        printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n");
                                                                        village_square();
                                                                     }
                                                                    if(b<sneak_attack_chance(8)){
                                                                        printf("\nSaldiriniz basarili haydutu etkisiz hale getirdiniz,+120 Altin,+750 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                                                        character_gold+=120;
                                                                        character_experience+=750;
                                                                        character_fatigue+=70;
                                                                        control();
                                                                        printf("Birini Sec:");
                                                                        int m;
                                                                            scanf("%d",&m);
                                                                        switch(m){
                                                                            case 1:
                                                                                printf("Koye donuyorsun.\n");
                                                                                village_square();
                                                                                    break;
                                                                            case 2:
                                                                                    printf("Macera menusune donuyorsun\n");
                                                                                    go_to_adventure();
                                                                                    break;

                                                                            default:
                                                                                    yanlis_girdi();
                                                                                    go_to_adventure();
                                                                        }
                                                                    }else{
                                                                        character_health-=4*banditStats[8][1]-character_durability*4/100-10;
                                                                        printf("\nSaldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                                        control();
                                                                        while(bandit2health>0 && character_health>0){
                                                                            if(c<brawl_chance(8)){
                                                                                character_stamina-=90;
                                                                                control();
                                                                                bandit2health-=4*(character_strength)-(banditStats[8][2])*4/100;
                                                                                if(bandit2health<=0){
                                                                                        printf("\nHaydutu etkisiz hale getirdiniz,+120 Altin,+750 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                                                                        character_gold+=120;
                                                                                        character_experience+=750;
                                                                                        character_fatigue+=70;
                                                                                        control();
                                                                                        int m;
                                                                                            scanf("%d",&m);
                                                                                        switch(m){
                                                                                            case 1:
                                                                                                printf("Koye donuyorsun.\n");
                                                                                                village_square();
                                                                                                    break;
                                                                                            case 2:
                                                                                                    printf("Macera menusune donuyorsun\n");
                                                                                                    go_to_adventure();
                                                                                                    break;

                                                                                            default:
                                                                                                    yanlis_girdi();
                                                                                                    go_to_adventure();
                                                                                        }

                                                                                }else{
                                                                                            printf("\nHasar verdin,-80 enerji. Haydutun cani:(%d)\n",bandit2health);
                                                                                }
                                                                            }else{
                                                                                    character_health-=4*banditStats[8][1]-character_durability*4/100;
                                                                                    control();
                                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                                }
                                                                        }
                                                                    break;

                                                                case 2:
                                                                    character_stamina-=90;
                                                                    control();
                                                                     if(character_stamina<=0){
                                                                        printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n");
                                                                        village_square();
                                                                    }
                                                                    while(bandit2health>0 && character_health>0){
                                                                            if(c<brawl_chance(8)){
                                                                                character_stamina-=20;
                                                                                bandit2health-=4*character_strength-banditStats[8][2]*4/100;
                                                                                control();
                                                                                if(bandit2health<=0){
                                                                                        printf("Haydutu etkisiz hale getirdiniz,+120 Altin,+750 xp\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n");
                                                                                        character_gold+=120;
                                                                                        character_experience+=750;
                                                                                        character_fatigue+=70;
                                                                                        control();
                                                                                        printf("Birini Sec:");
                                                                                            int m;
                                                                                        scanf("%d",&m);
                                                                                        switch(m){
                                                                                            case 1:
                                                                                                printf("Koye donuyorsun.\n");
                                                                                                village_square();
                                                                                                break;
                                                                                            case 2:
                                                                                                printf("Macera menusune donuyorsun\n");
                                                                                                go_to_adventure();
                                                                                                break;

                                                                                            default:
                                                                                                yanlis_girdi();
                                                                                                go_to_adventure();
                                                                                        }
                                                                                }else{
                                                                                            printf("Hasar verdin. Haydutun cani:(%d)\n",bandit2health);
                                                                                }
                                                                            }else{
                                                                                    character_health-=4*banditStats[8][1]-character_durability*4/100;
                                                                                    control();
                                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                            }
                                                                    }
                                                                    break;
                                                                default:
                                                                    yanlis_girdi();
                                                                    go_to_adventure();
                                                                }
                                                                }
                                                                case 2:
                                                                    if(a<sneaking_chance(1)){
                                                                        if(character_stamina<10){
                                                                            character_health-=10;
                                                                            control();
                                                                            printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Canınız(%d)\n",character_health);
                                                                            village_square();
                                                                        }else{
                                                                            character_stamina-=10;
                                                                            control();
                                                                            printf("Basariyla kactiniz.-80 Enerji.Enerjiniz(%d)\n",character_stamina);
                                                                            village_square();
                                                                        }
                                                                    }
                                                                    break;
                                                                default:
                                                                    yanlis_girdi();
                                                                    go_to_adventure();
                                                }
                                }
                                else if(z<100){
                                            printf("Karanlik Lord:\n1-Saldir\n2-Kac");
                                                printf("Secimini yap:");
                                                scanf("%d",&secim3);
                                                switch(secim3){
                                                    case 1:
                                                        printf("1-Sinsice saldirip haydutu sasirtarak isini bitir(%d%% sans,-100 stamina)\n2-Haydutla yuz yuze gel(%d%% sans -120 stamina)\n",sneak_attack_chance(9),brawl_chance(9));
                                                                scanf("%d",&secim4);
                                                                switch(secim4){

                                                                case 1:
                                                                    character_stamina-=100;
                                                                    control();
                                                                    if(character_stamina<=0){
                                                                        printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n");
                                                                        village_square();
                                                                    }
                                                                    if(b<sneak_attack_chance(9)){
                                                                        printf("Saldiriniz basarili haydutu etkisiz hale getirdiniz,+200 Altin,+1000 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                                                        character_gold+=200;
                                                                        character_experience+=1000;
                                                                        control();
                                                                        printf("Birini Sec:");
                                                                            int m;
                                                                            scanf("%d",&m);
                                                                            switch(m){
                                                                                case 1:
                                                                                    printf("Koye donuyorsun.\n");
                                                                                    village_square();
                                                                                    break;
                                                                                case 2:
                                                                                    printf("Macera menusune donuyorsun\n");
                                                                                    go_to_adventure();
                                                                                    break;

                                                                                default:
                                                                                    yanlis_girdi();
                                                                                    go_to_adventure();
                                                                            }
                                                                    }else{
                                                                        printf("Saldiriniz basarisiz, hasar aldiniz. Canin(%d)\n",character_health);
                                                                        control();
                                                                        while(bandit3health && character_health>0){
                                                                            if(c<brawl_chance(9)){
                                                                                character_stamina-=30;
                                                                                control();
                                                                                if(character_stamina<=0){
                                                                                    printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n");
                                                                                    village_square();
                                                                                }
                                                                                bandit3health-=4*(character_strength)-(banditStats[9][2])*4/100;
                                                                                if(bandit3health<=0){
                                                                                        printf("Haydutu etkisiz hale getirdiniz,+200 Altin,+1000 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                                                                        character_gold+=200;
                                                                                        character_experience+=1000;
                                                                                        character_fatigue+=90;
                                                                                        control();
                                                                                        printf("Birini Sec:");
                                                                                            int m;
                                                                                            scanf("%d",&m);
                                                                                            switch(m){
                                                                                                case 1:
                                                                                                    printf("Koye donuyorsun.\n");
                                                                                                    village_square();
                                                                                                    break;
                                                                                                case 2:
                                                                                                    printf("Macera menusune donuyorsun\n");
                                                                                                    go_to_adventure();
                                                                                                    break;

                                                                                                default:
                                                                                                    yanlis_girdi();
                                                                                                    go_to_adventure();
                                                                                            }
                                                                                }else{
                                                                                            printf("Hasar verdin. Haydutun cani:(%d)\n",bandit3health);
                                                                                }
                                                                            }else{
                                                                                    character_health-=4*banditStats[9][1]-character_durability*4/100;
                                                                                    control();
                                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                                }
                                                                        }
                                                                    break;

                                                                case 2:
                                                                    character_stamina-=120;
                                                                    control();
                                                                        if(character_stamina<=0){
                                                                            printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n");
                                                                            village_square();
                                                                        }
                                                                    while(bandit3health>0 && character_health>0){
                                                                            if(c<brawl_chance(9)){
                                                                                character_stamina-=30;
                                                                                control();
                                                                                if(character_stamina<=0){
                                                                                    printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n");
                                                                                    village_square();
                                                                                }
                                                                                if(character_stamina<=0){
                                                                                    printf("Enerjiniz bitti, daha fazla savasamazsiniz, kaciyorsunuz.\n");
                                                                                    village_square();
                                                                                }
                                                                                bandit3health-=4*character_strength-banditStats[9][2]*4/100;
                                                                                if(bandit3health<=0){
                                                                                        printf("Haydutu etkisiz hale getirdiniz,+200 Altin,+1000 xp\n\n\t\t Ne yapmak istersin?\n1-Koye don\n2-Tekrar maceraya atil\n\n");
                                                                                        character_gold+=200;
                                                                                        character_experience+=1000;
                                                                                        character_fatigue+=90;
                                                                                        control();
                                                                                        printf("Birini Sec:");
                                                                                            int m;
                                                                                                scanf("%d",&m);
                                                                                            switch(m){
                                                                                                case 1:
                                                                                                    printf("Koye donuyorsun.\n");
                                                                                                    village_square();
                                                                                                        break;
                                                                                                case 2:
                                                                                                        printf("Macera menusune donuyorsun\n");
                                                                                                        go_to_adventure();
                                                                                                        break;
                                                                                                default:
                                                                                                        yanlis_girdi();
                                                                                                        go_to_adventure();
                                                                                            }
                                                                                }else{
                                                                                            printf("Hasar verdin. Haydutun cani:(%d)\n",bandit3health);
                                                                                }
                                                                            }else{
                                                                                    character_health-=4*banditStats[9][1]-character_durability*4/100;
                                                                                    control();
                                                                                    printf("Hasar aldin.Canin:(%d) \n",character_health);
                                                                            }
                                                                    }
                                                                    break;
                                                                default:
                                                                    yanlis_girdi();
                                                                    go_to_adventure();
                                                                }
                                                                }
                                                                case 2:
                                                                    if(a<sneaking_chance(9)){
                                                                        if(character_stamina<10){
                                                                            character_health-=10;
                                                                            control();
                                                                            printf("Enerjiniz dusuk oldugu için pervasizca kactiniz.-10 Can.Canınız(%d)",character_health);
                                                                            village_square();
                                                                        }else{
                                                                            character_stamina-=10;
                                                                            control();
                                                                            printf("Basariyla kactiniz.-10 Enerji.Enerjiniz(%d)",character_stamina);
                                                                            village_square();
                                                                        }
                                                                    }
                                                                    break;
                                                                default:
                                                                    yanlis_girdi();
                                                                    go_to_adventure();
                                                }
                                }


                        }
                        break;

                        default:
                            yanlis_girdi();
                            go_to_adventure();

                    }
                }
             case 5:
                        printf("\nKoye donuyorsun");
                        village_square();
                        break;
            }

}
void status_function(){
    int bekleme;
    control();
    printf("\t\t Durum\n Ozanin Adi:%s \n Ozanin Enstrumani:%s \n 1-Altin: %d \n 2-Saglik: %d \n 3-Hijyen: %d \n 4-Tokluk: %d \n 5-Tecrube: %d \n 6-Enerji: %d \n 7-Yorgunluk: %d \n 8-Mutluluk: %d \n 9-Seviye Puani: %d \n 10-Ozanin leveli: %d \n 11-Seviye atlamak icin gereken tecrube miktari: %d \n Koy meydanina donmek icin 0'a  basiniz: "
           ,character_name,character_instrument,character_gold,character_health,character_hygiene,character_saturation,character_experience,character_stamina,character_fatigue,character_happiness,level_up_skill_points,character_level,level_up);
    scanf("%d",&bekleme);
    switch(bekleme){
        case 0:
            printf("\nKoy Meydanina gidiyorsun.\n");
            village_square();
            break;
        default :
            printf("\nKoy Meydanina Donmek Icın --0-- tuslayiniz ");
    }
}
 int village_square(){
    int secim_05;
    int secim_06;
    printf("\n\t\t Koy Meydani \n 1-Kamp Alanina Git \n 2-Sifahaneye Git \n 3-Han'a Git \n 4-Maceraya Atil \n 5-Beceriler (Kalan Puan:%d) \n 6-Durum \n 7-Oyunu Bitir \n Yapmak Istediginiz Asamayi Seciniz: ",level_up_skill_points);
    scanf("%d",&secim_05);
    switch(secim_05){
            case 1:
                printf("\nSallana Sallana Kamp Alanina Dogru Yola Ciktin.\n");
                camp_area();
                break;
            case 2:
                printf("\nSifahaneye Dogru Yola Ciktin.\n");
                healing_hut();
                break;
            case 3:
                printf("\nHan'a Dogru Yola Ciktin.\n");
                inn();
                break;
            case 4:
                printf("\nHeycanli Sekilde Macera Atilmaya Ciktin.\n");
                go_to_adventure();
                break;
            case 5:
                level_up_function();
                break;
            case 6:
                status_function();
                break;
            case 7:
                printf("\nOyundan cikmak istedigine emin misin??\n1-Evet\n2-Hayir\n");
                scanf("%d",&secim_06);
                switch(secim_06){
                    case 1:
                        return 0;
                    case 2:
                        village_square();
                        break;
                    default:
                        printf("\nYanlis Sayi Yazdiniz .Belirtilen Sayilari Yaziniz!!!\n");
                        village_square();
                }
                break;
            default:
                printf("\nYanlis Sayi Yazdiniz .Belirtilen Sayilari Yaziniz!!!\n");
                village_square();
    }
}
 int main(void){
    srand(time(NULL));
    character_start();
}
