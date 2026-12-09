#include<stdio.h>
#include<conio.h>
#include<stdlib.h>
#include<time.h>

char screenBuffer[304],board[][4]={
   	{"    "},
    {"    "},
    {"    "},
    {"    "}
};
void setupBoard(unsigned char size);
int main()
{   
    signed char boardPosX=0,boardPosY=0,boardSize=4,
    screenCorsY=2,screenCorsX=4,screenPosPrev=0,boardPosPrev=0;

    setupBoard(boardSize);
    printf("%s\x1b[%hhd;%hhdH|\x1b[?25l",screenBuffer,screenCorsY,screenCorsX);
    char ch=0;
    while(ch!='q')
    {
        ch=_getch();
        if(board[boardPosY][boardPosX]!='X'&&board[boardPosY][boardPosX]!='O')
            printf("\x1b[%hhd;%hhdH ",screenCorsY,screenCorsX);
            
        switch(ch)
        {
            case 72: //UP
            	screenPosPrev=screenCorsY;
            	boardPosPrev=boardPosY;
            	
                boardPosY--;
                screenCorsY-=3;

                if(boardPosY<0)
                {
                    boardPosY=boardSize-1;
                    screenCorsY=11;
                }

                while(board[boardPosY][boardPosX]!=' '&&boardPosY>0)
                {
                    boardPosY--;
                    screenCorsY-=3;
                }

                if(board[boardPosY][boardPosX]!=' ')
                {
                    //boardPosY=boardSize-1;
                    //screenCorsY=11;
                    boardPosY=boardPosPrev;
                    screenCorsY=screenPosPrev;
                }
                
                printf("\x1b[%hhd;%hhdH|",screenCorsY,screenCorsX);
            break;

            case 80: //DOWN
            	screenPosPrev=screenCorsY;
            	boardPosPrev=boardPosY;
            	
                boardPosY++;
                screenCorsY+=3;

                if(boardPosY>boardSize-1)
                {
                    boardPosY=0;
                    screenCorsY=2;
                }
                
                while(board[boardPosY][boardPosX]!=' '&&boardPosY<boardSize-1)
                {
                    boardPosY++;
                    screenCorsY+=3;
                }

                if(board[boardPosY][boardPosX]!=' ')
                {
                    //boardPosY=0;
                    //screenCorsY=2;
                	screenCorsY=screenPosPrev;
            		boardPosY=boardPosPrev;
                }

                printf("\x1b[%hhd;%hhdH|",screenCorsY,screenCorsX);
            break;

            case 75: //LEFT
            	screenPosPrev=screenCorsX;
            	boardPosPrev=boardPosX;
            	
                boardPosX--;
                screenCorsX-=7;

                if(boardPosX<0)
                {
                    boardPosX=boardSize-1;
                    screenCorsX=25;
                }
                while(board[boardPosY][boardPosX]!=' '&&boardPosX>0)
                {
                    boardPosX--;
                    screenCorsX-=7;
                }

                if(board[boardPosY][boardPosX]!=' ')
                {
                    //boardPosX=boardSize-1;
                    //screenCorsX=25;

                    boardPosX=boardPosPrev;
                    screenCorsX=screenPosPrev;
                }
                
                printf("\x1b[%hhd;%hhdH|",screenCorsY,screenCorsX);
            break;

            case 77: //RIGHT
            	screenPosPrev=screenCorsX;
            	boardPosPrev=boardPosX;
            	
                boardPosX++;
                screenCorsX+=7;
                if(boardPosX>boardSize-1)
                {
                    boardPosX=0;
                    screenCorsX=4;
                }
                while(board[boardPosY][boardPosX]!=' '&&boardPosX<boardSize-1)
                {
                    boardPosX++;
                    screenCorsX+=7;
                }

                if(board[boardPosY][boardPosX]!=' ')
                {
                   // boardPosX=0;
                    //screenCorsX=4;

                    boardPosX=boardPosPrev;
                    screenCorsX=screenPosPrev;
                }
    
                printf("\x1b[%hhd;%hhdH|",screenCorsY,screenCorsX);
            break;

            case 13: //ENTER
                board[boardPosY][boardPosX]='X';
                printf("\x1b[%hhd;%hhdHX",screenCorsY,screenCorsX);

                do
                {
                    screenCorsX+=7;
                    boardPosX++;
                    
                    if(boardPosX>boardSize-1)
                    {    
                        screenCorsY+=3;
                        boardPosY++;
                        screenCorsX=4;
                        boardPosX=0;
                    }
                    
                }
                while(board[boardPosY][boardPosX]!=' '&&boardPosY<=boardSize-1);

                if(boardPosY<=boardSize-1)
                    printf("\x1b[%hhd;%hhdH|",screenCorsY,screenCorsX);
            break;
            default: ;
        }
    }
        printf("\x1b[13;1H\x1b[?25h");
}


void setupBoard(unsigned char size)
{
    int short unsigned z=0;
    screenBuffer[z++] = '\x1b';
    screenBuffer[z++] = '[';
    screenBuffer[z++] = '2';
    screenBuffer[z++] = 'J';

    screenBuffer[z++] = '\x1b';
    screenBuffer[z++] = '[';
    screenBuffer[z++] = 'H';

    for(unsigned char i=0;i<size;i++)
    {
        for(unsigned char i=0;i<size-1;i++)
        {

            screenBuffer[z++]=' ';
            screenBuffer[z++]=' ';
            screenBuffer[z++]=' ';
            screenBuffer[z++]=' ';
            screenBuffer[z++]=' ';
            screenBuffer[z++]=' ';
            screenBuffer[z++]='|';
        }
    
        for(unsigned char y=0;y<size;y++)
        {
            if(y==0)
                screenBuffer[z++]='\n';

            screenBuffer[z++]=' ';
            screenBuffer[z++]=' ';
            screenBuffer[z++]=' ';

            screenBuffer[z++]=' ';

            if(y==size-1)
                break;
            screenBuffer[z++]=' ';
            screenBuffer[z++]=' ';
            screenBuffer[z++]='|';
        }
        if(i==size-1)
            break;
        screenBuffer[z++]='\n';
        for(unsigned char i=0;i<size;i++)
        {
            screenBuffer[z++]='_';
            screenBuffer[z++]='_';
            screenBuffer[z++]='_';
            screenBuffer[z++]='_';
            screenBuffer[z++]='_';
            screenBuffer[z++]='_';

            if(i==size-1) break;

            screenBuffer[z++]='|';
        }
        screenBuffer[z++]='\n';

    }
    screenBuffer[z++]='\n';
    for(unsigned char i=0;i<size-1;i++)
    {

        screenBuffer[z++]=' ';
        screenBuffer[z++]=' ';
        screenBuffer[z++]=' ';
        screenBuffer[z++]=' ';
        screenBuffer[z++]=' ';
        screenBuffer[z++]=' ';
        screenBuffer[z++]='|';
    }
    screenBuffer[z++]=0;
}
