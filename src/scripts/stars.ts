const canvas=document.querySelector<HTMLCanvasElement>('#stars')!;
const ctx=canvas.getContext('2d')!;
const reduced=matchMedia('(prefers-reduced-motion: reduce)');
const stars=Array.from({length:2000},()=>({x:Math.random(),y:Math.random(),phase:Math.random()*Math.PI*2,r:.65+Math.random()**3*1.2,alpha:.3+Math.random()*.6}));
let width=0,height=0,count=2000,frame=0,last=0,slow=0,fast=0;
let cx=-999,cy=-999,px=-999,py=-999,active=false,power=0;
function resize(){
  width=innerWidth;height=innerHeight;
  const scale=Math.min(devicePixelRatio,1.75);
  canvas.width=Math.round(width*scale);canvas.height=Math.round(height*scale);ctx.setTransform(scale,0,0,scale,0,0);
  restart();
}
window.addEventListener('pointermove',e=>{if(!active){cx=e.clientX;cy=e.clientY}px=e.clientX;py=e.clientY;active=true});
window.addEventListener('pointerout',e=>{if(!e.relatedTarget)active=false});
window.addEventListener('pointercancel',()=>active=false);
function draw(time:number){
  const dt=last?time-last:16;last=time;
  if(dt>45){slow++;fast=0}else{fast++;slow=Math.max(0,slow-1)}
  if(slow>=16){count=Math.max(500,count-250);slow=0}
  if(fast>=200){count=Math.min(2000,count+125);fast=0}
  ctx.clearRect(0,0,width,height);ctx.fillStyle='#fff';
  const t=reduced.matches?0:time;
  cx+=(px-cx)*.16;cy+=(py-cy)*.16;power+=((active&&!reduced.matches?1:0)-power)*.12;
  for(let i=0;i<count;i++){
    const s=stars[i];
    let x=s.x*width+Math.sin(t*.00007+s.phase)*34*.18,y=s.y*height+Math.cos(t*.00005+s.phase)*34*.15;
    const dx=x-cx,dy=y-cy,d2=dx*dx+dy*dy;
    if(!reduced.matches && power>.001 && d2<95*95 && d2>.001){
      const d=Math.sqrt(d2),f=(1-d/95)**2,rad=d+power*.82*95*.65*f,a=Math.atan2(dy,dx)+power*.82*f*.3;
      x=cx+Math.cos(a)*rad;y=cy+Math.sin(a)*rad;
    }
    ctx.globalAlpha=s.alpha;ctx.fillRect(x,y,s.r,s.r);
  }
  if(!document.hidden&&!reduced.matches)frame=requestAnimationFrame(draw);
}
function restart(){cancelAnimationFrame(frame);last=0;if(!document.hidden)frame=requestAnimationFrame(draw)}
window.addEventListener('resize',resize);document.addEventListener('visibilitychange',restart);reduced.addEventListener('change',restart);resize();
