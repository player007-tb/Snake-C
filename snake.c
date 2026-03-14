#include<stdio.h>
#include<stdlib.h>
#include<time.h>

typedef struct{
  int linie;
  int coloana;
}Segment;
void eliberare(char **a, int k)
{
  int i;
  for(i=0; i<k; i++){
    free(a[i]);
  }
  free(a);
}  
char **alocare(int n, int m)
{
  int i;
  char **a;
  if((a=(char**)malloc(n * sizeof(char*))) == NULL)
    {
      printf("insuficient memory");
      exit(EXIT_FAILURE);
    }
  for(i=0; i<n; i++){
    if((a[i]=(char*)malloc(m * sizeof(char))) == NULL){
      printf("insuficient memory");
      eliberare(a,i);
      exit(EXIT_FAILURE);
    }
  }
  return a;
}
char **construie_harta_joc(int n, int m)
{
  char **harta;
  int i,j;
  harta=alocare(n,m);
  for(i=0; i<n; i++){
    for(j=0; j<m; j++){
      if(i == 0 || j == 0 || i == n-1 || j == m-1){
	harta[i][j]='#';
      }
      else{
	harta[i][j]=' ';
      }
    }
  }
  return harta;
}
void map_display(char **harta, int n, int m)
{
  int i,j;
  for(i=0; i<n; i++){
    for(j=0; j<m; j++){
      printf("%c", harta[i][j]);
    }
    printf("\n");
  }   
}
void snake_initialize(Segment buff[],int *lungime, int n, int m)
{
  int lin_mijl,col_mijl;
  lin_mijl=n/2;
  col_mijl=m/2;
  
  *lungime=3;
  buff[0].linie=lin_mijl;
  buff[0].coloana=col_mijl;

  buff[1].linie=lin_mijl;
  buff[1].coloana=col_mijl - 1;

  buff[2].linie=lin_mijl;
  buff[2].coloana=col_mijl - 2;
  
}
void snake_display(char **harta, int lungime, Segment buff[])
{
  int i;
  harta[buff[0].linie][buff[0].coloana]='0';
  for(i=1; i<lungime; i++){
    harta[buff[i].linie][buff[i].coloana]='o';
  } 
}
int wall_collision(char ** harta, int new_line, int new_col)
{
  if(harta[new_line][new_col] == '#'){
    return 0;
  }
  return 1;
}
int body_collision(char ** harta, int new_line, int new_col)
{
  if(harta[new_line][new_col] == 'o'){
    return 0;
  }
  return 1;
}
int apple_collision(char ** harta, int new_line, int new_col)
{
  if(harta[new_line][new_col] == '*'){
    return 1;
  }
  return 0;
}
int snake_movement(char ** harta, Segment buff[], int *lungime, char c)
{
  int i;
  int new_line=buff[0].linie;
  int new_col=buff[0].coloana;
  switch(c)
    {
    case 'w':
      {
	new_line --; 
	break;
      }
    case 's':
      {
	new_line ++;
	break;
      }
    case 'a':
      {	
	new_col --;
	break;
      }
    case 'd':
      {
	new_col ++;
	break;
      }
    case 'q':
      {
	printf("game was closed by the player");
	return 0;
      }
    default:
      return 0 ;
    }
  if(wall_collision(harta, new_line, new_col) == 0)
    {
      printf("game over, you hit the wall");
      return 0;
    }
  if(body_collision(harta, new_line, new_col) == 0)
    {
      printf("game over, you hit your own tail");
      return 0;
    }
  if(apple_collision(harta, new_line, new_col) == 1){
    (*lungime) ++;
    for(i=*lungime -1; i>0; i--){
      buff[i].linie=buff[i-1].linie;
      buff[i].coloana=buff[i-1].coloana;
    }
    buff[0].linie=new_line;
    buff[0].coloana=new_col;
    return 2;
  }
  else{
    for(i=*lungime - 1; i>0; i--){
      buff[i].linie=buff[i-1].linie;
      buff[i].coloana=buff[i-1].coloana;
    }
    buff[0].linie=new_line;
    buff[0].coloana=new_col;
    return 1;
  }
}
void map_cleanup(char **harta, int n, int m)
{
  int i,j;
  for(i=1 ; i<n-1; i++){
    for(j=1; j<m-1; j++){
      harta[i][j]=' ';
    }
  }
}
void random_apple(char **harta, Segment apple[], Segment buff[], int lungime, int n, int m)
{
  int ii, found=0, busy_spot=0, linie, coloana;
  while(found == 0)
    {
      linie= 1 + rand() % (n - 2);
      coloana=1 + rand() % (m - 2);
      busy_spot=0;

      for(ii=0; ii< lungime && busy_spot == 0; ii++){
	if(linie == buff[ii].linie && coloana == buff[ii].coloana){
	  busy_spot=1;
	  break;
	}
      }
      if( busy_spot == 0){
	  harta[linie][coloana]='*';
	  found=1;
	  apple[0].linie=linie;
	  apple[0].coloana=coloana;
      }
    }
}
void apple_display(char **harta, Segment bufff[])
{
  harta[bufff[0].linie][bufff[0].coloana]='*';
}
int main(void)
{
  int H,W,lungime;
  char **map, caracter;
  Segment snake[100], apple[10];
  printf("height is equal to: ");
  if(scanf("%d", &H) != 1){
    printf("reading error");
    return 0;
  }
  printf("width is equal to: ");
  if(scanf("%d", &W) != 1){
    printf("reading error");
    return 0;
  }
  map=construie_harta_joc(H,W);
  snake_initialize(snake, &lungime, H , W);
  snake_display(map, lungime, snake);
  random_apple(map, apple, snake, lungime, H, W);
  apple_display(map, apple);
  system("clear");
  map_display(map, H, W);
  int rezultat;
  while((scanf(" %c", &caracter) == 1) && caracter != 'q')
    {
      rezultat=snake_movement(map, snake, &lungime, caracter);
      if(rezultat == 0){
	break;
      }
      if(rezultat == 1){
	map_cleanup(map, H, W);
	snake_display(map, lungime, snake);
	apple_display(map, apple);
	system("clear");
	map_display(map, H, W);
      }
      if(rezultat == 2){
	map_cleanup(map, H, W);
	snake_display(map, lungime, snake);
	random_apple(map, apple, snake, lungime, H, W);
	apple_display(map, apple);
	system("clear");
	map_display(map, H, W);
      }
    } 
  eliberare(map,H);
  return 0;
}
