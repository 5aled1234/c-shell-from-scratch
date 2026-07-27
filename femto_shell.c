#include<stdio.h>
#include<unistd.h>
#include<stdlib.h>
#include<string.h>
#include <sys/wait.h>
#define buff_size 100
#define COLOR_GREEN "\033[1;32m"
#define COLOR_BLUE "\033[1;34m"
#define COLOR_RESET "\033[1;0m"






int
tokenize (char *line, char *argv[], int max_args)
{

 int argc = 0;
  line[strcspn (line, "\n")] = '\0';
  char *token = strtok (line, " \t");
  while (token != NULL && argc < max_args - 1)
    {

      argv[argc] = token;
      argc++;
      token = strtok (NULL, " \t");




    }

  argv[argc] = NULL;

  return argc;







}









int main(int argc, char** argv){
char buff[buff_size];
  char *user = getenv ("USER");
  if (!user)
    {
      user = "unknown";
    }
  char cwd[1024];

  char *ptr_getcwd;
  ptr_getcwd = getcwd (cwd, sizeof (cwd));
  if (ptr_getcwd == 0)
    {

      perror ("getcwd error\n");
      exit (-3);





    }


 while (1)
    {
      printf ("%s%s%s:%s%s%s$ ", COLOR_GREEN, user, COLOR_RESET, COLOR_BLUE,
              cwd, COLOR_RESET);
      char *fget_check = fgets (buff, buff_size, stdin);        //it will take a buffer and size and stream
      if (fget_check == NULL)
        {
          printf ("the input taking process failed\n");
        }
      buff[strlen (buff) - 1] = 0;      // to terminate the escaping char at the end of the buffer
      if (strlen (buff) == 0)
        {
          continue;

        }

     argc = tokenize (buff, argv, buff_size);


      if (argv[0] != NULL && strcmp (argv[0], "exit") == 0)
        {
          exit (0);
        }

  if(argv[0]!=NULL && strcmp(argv[0],"echo")==0){
  for(int i=1;i<argc;i++){
        if (i>1)
                printf(" ");


        printf("%s",argv[i]);

}
printf("\n");

 }
  
  

  
  
  
  }
    
  
  
return 0;  
  
  
  
  
  
}
  
