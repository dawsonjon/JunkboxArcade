extern "C"
{
#include <stdio.h>
#include <stdint.h>

/***************************************************************************/
/*                               micro-Max,                                */
/* A chess program smaller than 2KB (of non-blank source), by H.G. Muller  */
/***************************************************************************/
/* version 3.2 (2000 characters) features:                                 */
/* - recursive negamax search                                              */
/* - quiescence search with recaptures                                     */
/* - recapture extensions                                                  */
/* - (internal) iterative deepening                                        */
/* - best-move-first 'sorting'                                             */
/* - a hash table storing score and best move                              */
/* - full FIDE rules (expt minor ptomotion) and move-legality checking     */

#define F(I,S,N) for(I=S;I<N;I++)
#define W(A) while(A)
#define K(A,B) *(int*)(T+A+(B&8)+S*(B&7))
#define J(A) K(y+A,b[y])-K(x+A,u)-K(H+A,t)


int V=112,M=136,S=128,I=8e4,C=799,Q,N,i;       /* V=0x70=rank mask, M=0x88 */

char O,K,L;
int8_t w[]={0,1,1,3,-1,3,5,9};                        /* relative piece values    */
int8_t o[]={-16,-15,-17,0,1,16,0,1,16,15,17,0,14,18,31,33,0, /* step-vector lists */
     7,-1,11,6,8,3,6,                          /* 1st dir. in o[] per piece*/
     6,3,5,7,4,5,3,6};                         /* initial piece setup      */
char board[129];                                        /* board: half of 16x8+dummy*/
char T[1035];                                       /* hash translation table   */

char n[]=".?+nkbrq?*?NKBRQ";                        /* piece symbols on printout*/

int D(int k,int q, int l, int e, int E, int z, int n)    /* recursive minimax search, k=moving side, n=depth*/
                                                         /* (q,l)=window, e=current eval. score, E=e.p. sqr.*/
{                                                        /* e=score, z=prev.dest; return score*/
 int j,r,m,v,d,h,F,G;
 char t,p,u,x,y,X,Y,H,B;

 d=X=Y=0;//remove hash table
 N++;                                          /* node count (for timing)  */
 W(d++<n|z==8&N<1e4&d<98)                      /* iterative deepening loop */
 {x=B=X;                                       /* start scan at prev. best */
  Y|=8&Y>>4;                                   /* request try noncastl. 1st*/
  m=d>1?-I:e;                                  /* unconsidered:static eval */
  do{u=board[x];                                   /* scan board looking for   */
   if(u&k)                                     /*  own piece (inefficient!)*/
   {r=p=u&7;                                   /* p = piece type (set r>0) */
    j=o[p+16];                                 /* first step vector f.piece*/
    W(r=p>2&r<0?-r:-o[++j])                    /* loop over directions o[] */
    {A:                                        /* resume normal after best */
     y=x;F=G=S;                                /* (x,y)=move, (F,G)=castl.R*/
     do{H=y+=r;                                /* y traverses ray          */
      if(Y&8)H=y=Y&~M;                         /* sneak in prev. best move */
      if(y&M)break;                            /* board edge hit           */
      if(p<3&y==E)H=y^16;                      /* shift capt.sqr. H if e.p.*/
      t=board[H];if(t&k|p<3&!(r&7)!=!t)break;  /* capt. own, bad pawn mode */
      i=99*w[t&7];                             /* value of capt. piece t   */
      if(i<0||E-S&&board[E]&&y-E<2&E-y<2)m=I;  /* K capt. or bad castling  */
      if(m>=l)goto C;                          /* abort on fail high       */

      if(h=d-(y!=z))                           /* remaining depth(-recapt.)*/
      {v=p<6?board[x+8]-board[y+8]:0;          /* center positional pts.   */
       board[G]=board[H]=board[x]=0;board[y]=u&31; /* do move, strip virgin-bit*/
       if(!(G&M)){board[F]=k+6;v+=30;}         /* castling: put R & score  */
       if(p<3)                                 /* pawns:                   */
       {v-=9*(((x-2)&M||board[x-2]!=u)+        /* structure, undefended    */
              ((x+2)&M||board[x+2]!=u)-1);     /*        squares plus bias */
        if(y+r+1&S){board[y]|=7;i+=C;}         /* promote p to Q, add score*/
       }
       v=-D(24-k,-l-(l>e),m>q?-m:-q,-e-v-i,    /* recursive eval. of reply */
            F,y,h);
       v-=v>e;                                 /* delayed-gain penalty     */
       if(z==9)                                /* called as move-legality  */
       {

        if(v!=-I&x==K&y==L)                    /*   checker: if move found */
        {
            printf("ACCEPTED MOVE: %d -> %d, v=%d\n", x, y, v);
            Q=-e-i;O=F;
            return l;
        }                 /*   & not in check, signal */

        if(x==K && y==L)
            printf("REJECTED MOVE: %d -> %d, v=%d\n", x, y, v);
            v=m;                                   /* (prevent fail-lows on    */
       }                                       /*   K-capt. replies)       */
       board[G]=k+38;board[F]=board[y]=0;board[x]=u;board[H]=t;    /* undo move,G can be dummy */
       if(Y&8){m=v;Y&=~8;goto A;}              /* best=1st done,redo normal*/
       if(v>m){m=v;X=x;Y=y|S&G;}               /* update max, mark with S  */
      }                                        /*          if non castling */
      t+=p<5;                                  /* fake capt. for nonsliding*/
      if(p<3&6*k+(y&V)==S                      /* pawn on 3rd/6th, or      */
          ||(u&~24)==36&j==7&&                 /* virgin K moving sideways,*/
          G&M&&board[G=(x|7)-(r>>1&7)]&32          /* 1st, virgin R in corner G*/
          &&!(board[G^1]|board[G^2])                   /* 2 empty sqrs. next to R  */
      ){F=y;t--;}                              /* unfake capt., enable e.p.*/
     }W(!t);                                   /* if not capt. continue ray*/
  }}}W((x=x+9&~M)-B);                          /* next sqr. of board, wrap */
C:if(m>I/4|m<-I/4)d=99;                        /* mate is indep. of depth  */
  m=m+I?m:-D(24-k,-I,I,0,S,S,1)/2;             /* best loses K: (stale)mate*/
 }
 if(z&8){K=X;L=Y&~M;}
 return m;
}

}
