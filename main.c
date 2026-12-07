#include "loopRunner.h"
#include "loopTetris.h"
#include "loopInterface.h"

int main(){
    int jogo = 1;
    while(jogo!=0){
        if(jogo==1) jogo = LoopInterface();
        else if(jogo==2) jogo = LoopRunner();
        else if(jogo==3) jogo = LoopTetris();
    }
}