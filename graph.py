import numpy as np, matplotlib.pyplot as plt
v,r,l=np.loadtxt('pwm.txt').T
for pt in [False,True]:
 c='#143343';a='#00796e';b='#c24c24'
 fig,ax=plt.subplots(figsize=(9,4.5),dpi=155,facecolor='#f6f7f3')
 ax.set_facecolor('#f6f7f3')
 for s in ax.spines.values():s.set_visible(False)
 ax.grid(color='#d6dfdd',lw=.8);ax.set_axisbelow(True)
 ax.tick_params(length=0,pad=7,colors=c)
 ax.plot(v,v,'--',color='#85989b',lw=1.5,label='Sem compensação' if pt else 'Uncompensated')
 for y,col,name in [(r,a,'M1'),(l,b,'M2')]:
  for sign in [1,-1]:
   idx=(v*sign>0)
   ax.plot(v[idx],y[idx],color=col,lw=2.6,label=name if sign==1 else None)
 ax.scatter([0],[0],color=c,zorder=4)
 ax.set(xlim=(-65,65),ylim=(-115,115),yticks=range(-100,101,25))
 ax.set_xlabel('Comando inteiro' if pt else 'Integer command',color=c,labelpad=8)
 ax.set_ylabel('PWM com sinal' if pt else 'Signed PWM',color=c)
 ax.set_title('Compensação da zona morta' if pt else 'Motor dead zone compensation',loc='left',pad=18,color=c,weight='bold',size=16)
 ax.legend(frameon=False,loc='upper left',labelcolor=c)
 for x,y,col,shift in [(1,55,a,13),(1,45,b,-18),(-1,-37,a,-18),(-1,-30,b,12)]:
  ax.scatter(x,y,color=col,s=24);ax.annotate(f'{y:+}',(x,y),xytext=(-24 if x>0 else 8,shift),textcoords='offset points',color=col,weight='bold')
 fig.tight_layout(pad=1.4);fig.savefig('assets/pwm-'+('pt' if pt else 'en')+'.png')
