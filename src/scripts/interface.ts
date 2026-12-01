const root = document.documentElement;
function read(key:string){try{return localStorage.getItem('orbital-'+key)}catch{return null}}
function save(key:string,value:string){try{localStorage.setItem('orbital-'+key,value)}catch{}}
let language=read('language')==='ru'?'ru':'en';
function render(){
  root.lang=language;
  document.querySelectorAll<HTMLElement>('[data-en]').forEach(el=>el.textContent=el.dataset[language] || '');
  document.querySelectorAll<HTMLElement>('[data-language]').forEach(el=>el.setAttribute('aria-pressed',String(el.dataset.language===language)));
  document.title=(language==='ru'?document.body.dataset.titleRu:document.body.dataset.titleEn)+' · Dmitrii Tcacenco';
}
document.querySelectorAll<HTMLButtonElement>('[data-language]').forEach(el=>el.onclick=()=>{language=el.dataset.language!;save('language',language);render()});
render();
const sections=Array.from(document.querySelectorAll<HTMLElement>('main section[id]'));
function highlight(){
  if(!sections.length)return;
  const current=window.scrollY+innerHeight>=document.documentElement.scrollHeight-3?sections.at(-1):sections.filter(el=>el.getBoundingClientRect().top<innerHeight*.43).at(-1) || sections[0];
  document.querySelectorAll<HTMLElement>('[data-section]').forEach(el=>{
    const active=el.dataset.section===current?.id;
    el.classList.toggle('active',active);
    if(active)el.setAttribute('aria-current','location');else el.removeAttribute('aria-current');
  });
}
window.addEventListener('scroll',highlight,{passive:true}); highlight();
