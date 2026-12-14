/* Original screen print. All paths, marks and colour separations are in plate coordinates. */
(() => {
  const canvas = document.querySelector('canvas');
  const g = canvas.getContext('2d', {willReadFrequently: true});
  const blue = new URLSearchParams(location.search).get('edition') === 'ebb';
  const W = 1600, H = 1000;
  g.scale(canvas.width/W, canvas.height/H);
  let seed = 94127;
  function rand() { seed = (Math.imul(seed,1664525) + 1013904223) >>> 0; return seed / 4294967296; }
  function mix(a,b,t) { return a + (b-a)*t; }
  function gradient(y1,y2,stops) {
    const v = g.createLinearGradient(0,y1,0,y2);
    for (const [t,c] of stops) v.addColorStop(t,c);
    return v;
  }
  function fillPath(path, paint) { g.fillStyle = paint; g.fill(path); }
  function stroke(path, color, width) { g.strokeStyle = color; g.lineWidth = width; g.stroke(path); }
  function shape(d, paint) { const p = new Path2D(d); fillPath(p,paint); return p; }
  function ellipse(x,y,rx,ry,col) {
    g.fillStyle=col; g.beginPath(); g.ellipse(x,y,rx,ry,0,0,Math.PI*2); g.fill();
  }
  function marksInside(path,count,mark) {
    g.save(); g.clip(path);
    for(let i=0;i<count;i++) mark(i);
    g.restore();
  }

  // Paper and the warm, flat light immediately above the water.
  g.fillStyle=gradient(0,520,blue ? [[0,'#254955'],[.47,'#5e7b91'],[.8,'#a3a8b1'],[1,'#d5bdab']] :
    [[0,'#e3d9c8'],[.43,'#eddfc4'],[.78,'#f5dfb8'],[1,'#ffd5a5']]);
  g.fillRect(0,0,W,H);
  for(let i=0;i<920;i++){
    const x=rand()*W, y=rand()*520;
    ellipse(x,y,rand()**3*88+.6,rand()**3*1.5+.1,rand()>.4?'#fbecdb17':'#81605a0b');
  }

  const sunX=1110, sunY=337, sunR=111;
  const sun=new Path2D(); sun.arc(sunX,sunY,sunR,0,2*Math.PI);
  fillPath(sun,gradient(sunY-sunR,sunY+sunR,blue ? [[0,'#ffe6b5'],[1,'#f5bf9e']] :
    [[0,'#fc653e'],[.65,'#fe7045'],[1,'#fc9060']]));
  marksInside(sun,230,i=>{
    let y=360+rand()*110;
    g.fillStyle=i%2?'#fcebc22e':'#c2442913';
    g.fillRect(sunX-sunR+rand()*sunR*2,y,8+rand()**2*160,.25+rand()**2*1.4);
  });
  // Mountain profiles are drawn from irregular crest points.
  function hills(points,amp,phase){
    const crest=new Path2D(); let k=0;
    for(let x=0;x<=W+2;x+=2){
      while(k<points.length-2 && x>points[k+1][0]) k++;
      const a=points[k],b=points[k+1], t=(x-a[0])/(b[0]-a[0]);
      const smooth=t*t*(3-2*t);
      const y=mix(a[1],b[1],.58*t+.42*smooth)+amp*(Math.sin(x*.041+phase)*.38+Math.sin(x*.107+1)*.22+Math.sin(x*.338+phase)*.12+Math.sin(x*.017)*.42);
      x?crest.lineTo(x,y):crest.moveTo(x,y);
    }
    crest.lineTo(W,H);crest.lineTo(0,H);crest.closePath();return crest;
  }
  const far=hills([[0,505],[136,449],[265,473],[405,410],[507,442],[664,381],[735,390],[825,366],[936,394],[1037,407],[1160,370],[1234,354],[1290,359],[1434,310],[1505,335],[1600,315]],4,1);
  fillPath(far,gradient(306,505,[[0,blue?'#7d829a':'#a49ca9'],[1,blue?'#aaa3ad':'#d3b8af']]));
  const middle=hills([[0,475],[128,451],[220,489],[364,449],[497,478],[613,446],[757,461],[876,440],[999,459],[1081,434],[1159,421],[1241,430],[1338,389],[1425,394],[1510,370],[1600,373]],4,2);
  fillPath(middle,gradient(360,516,[[0,blue?'#506b85':'#6e889b'],[1,'#a5b3b6']]));
  const distant=hills([[0,396],[100,408],[228,438],[327,428],[470,462],[547,450],[660,474],[737,469],[838,492],[975,507],[1100,491],[1240,502],[1378,479],[1490,480],[1600,470]],3,4);
  fillPath(distant,gradient(390,535,[[0,blue?'#33506b':'#537786'],[1,blue?'#7f99a0':'#8caaae']]));
  // Folded spurs. Each block receives a broken, slightly darker second impression.
  function spur(block, ridges, color) {
    g.save();g.clip(block);
    for (const [x,y,w,h] of ridges) {
      const f=new Path2D();
      f.moveTo(x,y);f.lineTo(x-w*.08,y+h*.25);f.lineTo(x-w*.24,y+h*.37);
      f.lineTo(x-w*.28,y+h*.53);f.lineTo(x-w*.55,y+h*.75);
      f.lineTo(x-w*.7,y+h*.82);f.lineTo(x-w,y+h);
      f.lineTo(x-w*.69,y+h*.91);f.lineTo(x-w*.44,y+h*.77);
      f.lineTo(x-w*.30,y+h*.59);f.lineTo(x-w*.16,y+h*.49);
      f.lineTo(x-w*.12,y+h*.33);f.closePath();fillPath(f,color);
    }
    g.restore();
  }
  spur(far,[[1428,310,116,68],[1504,335,118,61],[1234,354,83,54],[822,366,103,55],[662,381,89,47],[408,411,64,36],[142,447,60,39]],'#716e841c');
  spur(middle,[[1514,367,76,58],[1430,395,86,44],[1344,388,80,49],[1159,420,60,37],[876,439,66,35],[610,442,72,40]],'#445c721f');
  // Directional cuts across the mountain blocks.
  for(const [path,col,top] of [[far,'#fae0c51b',310],[middle,'#ddcbb51d',372],[distant,'#eacbb81a',385]]) {
    marksInside(path,13000,()=>{
      const x=rand()*W, y=top+rand()*155, len=rand()**3*30+1;
      const p=new Path2D();p.moveTo(x,y);p.lineTo(x-len,y+len*(.12+rand()*.32));stroke(p,col,.38+rand()*.8);
    });
  }

  // Tidal water. Quiet narrow scratches near the horizon widen toward the observer.
  g.fillStyle=gradient(489,1000,blue ? [[0,'#ced0bf'],[.14,'#9dbabd'],[.52,'#7199ae'],[1,'#34667d']] :
    [[0,'#ead6ac'],[.12,'#c6c8b1'],[.34,'#9ab8b7'],[.64,'#70a3ae'],[1,'#407e92']]);
  g.fillRect(0,490,W,510);
  for(let i=0;i<15000;i++){
    const y=490+rand()*510, t=(y-490)/510;
    const x=rand()*(W+100)-50, len=(2+rand()**3*96)*(.2+t*1.3);
    const center=1085+(y-490)*.24+Math.sin(y*.013)*24;
    const glint=Math.abs(x-center)<(10+t*225)*(.5+rand()**2*1.7);
    const paint=glint?(rand()>.24?'#ffddaa9c':'#ffd4a489'):(rand()>.53?'#f1dfbb57':'#355e6d25');
    ellipse(x,y,len,.18+rand()*.72*(.35+t*1.4),paint);
  }

  // Each bank is a relief block. The repeated curves follow its cliffs and break with the grain.
  function land(d, fill, paths, count, colors, dy, dx, scatter=1.6) {
    const p=shape(d,fill);
    g.save();g.clip(p);
    for(let i=0;i<count;i++){
      const y=i*dy+rand()*scatter;
      const short = rand()<.72;
      g.setLineDash(short ? [4+rand()*22,1+rand()*4,10+rand()*52,.8+rand()*5] : []);
      g.lineDashOffset=rand()*72;
      g.save();g.translate(dx*i+rand()*scatter,y);
      const h=new Path2D(paths);
      if(dx<0 && paths.startsWith('M1606')) { h.moveTo(1606,402);h.lineTo(2220,362); }
      stroke(h,colors[Math.floor(rand()*colors.length)],.35+rand()**2*1.8);
      g.restore();
    }
    g.restore();return p;
  }
  const isle='M-20 425 C112 420 190 451 266 463 S438 484 563 499 S724 503 819 517 C738 525 532 521 393 542 Q177 563 -20 544Z';
  land(isle,blue?'#426d7f':'#598086','M-20 427 C112 422 200 452 265 463 S455 486 565 498 S724 505 817 517',64,['#93aa9b81','#233f4c34','#beb58d78'],1.22,-2);
  const cape='M1606 406 C1555 405 1510 425 1476 430 C1425 440 1404 442 1363 466 C1323 491 1223 513 1112 529 C1079 534 1008 537 984 542 C1128 552 1327 543 1447 563 L1610 600Z';
  land(cape,blue?'#376077':'#456c77','M1606 402 C1555 404 1510 420 1470 430 S1404 442 1360 466 S1223 512 1108 529 S1010 536 984 542 T500 552',92,['#b1aa847e','#b4a97c97','#233c4740'],1,-.7);

  const left='M-12 494 C94 498 141 521 236 523 C317 525 381 543 464 553 C555 563 672 565 713 576 C728 581 698 587 663 591 C605 597 541 601 469 615 C384 633 315 655 180 675 C100 689 42 702 -12 723Z';
  const leftCuts='M-34 513 C58 508 139 535 256 535 S444 563 513 566 C594 572 675 574 713 578';
  land(left,gradient(486,710,[[0,blue?'#749295':'#c59873'],[.39,blue?'#477888':'#9c7e64'],[1,'#284754']]),leftCuts,170,['#27474a66','#263e484d','#e9ca938c','#e5b38073'],1.15,-2.25);
  const right='M1612 529 C1533 523 1478 542 1431 548 C1386 555 1350 554 1324 571 C1298 588 1241 593 1168 606 C1100 617 1061 629 1047 636 Q1114 646 1269 648 C1403 653 1513 668 1612 704Z';
  land(right,gradient(532,680,[[0,blue?'#5f878a':'#b1926a'],[1,'#355864']]),'M1622 530 C1531 525 1478 543 1429 550 S1350 555 1324 572 C1298 589 1241 595 1168 606 S1061 631 1047 636 S810 640 50 674',86,['#ece1af88','#294c5680','#c7a77c66'],1.55,2.1);
  const front='M-12 657 C66 632 133 626 203 626 C288 626 357 646 438 659 C512 670 577 667 633 682 C678 694 712 697 737 699 C759 701 775 705 783 712 C749 727 685 737 620 748 C540 761 497 773 438 797 C384 819 305 833 253 857 C192 884 106 914 -12 940Z';
  const frontCuts='M-30 647 C65 628 143 618 203 622 C293 626 358 649 442 658 S580 670 637 683 S733 695 787 709';
  land(front,gradient(620,910,[[0,blue?'#758e91':'#db9769'],[.25,blue?'#526d78':'#bb7856'],[.56,blue?'#335760':'#8b6554'],[1,'#344951']]),frontCuts,229,['#5b4f476b','#38454c8c','#eeb17c87','#e2a1715e','#38454b5e'],1.33,-2.18,2.3);
  // Broken bright sediment at the waterline.
  function lip(d,col){ stroke(new Path2D(d),col,2.25); }
  lip('M-10 943 C111 914 192 885 253 860 C307 834 385 822 439 799 C500 774 545 764 623 750 C691 738 748 729 783 714','#f1ce9a');
  lip('M1048 638 Q1114 648 1269 650 C1403 655 1513 670 1612 706','#daca9d');

  const nearRight='M1614 663 C1512 665 1430 690 1370 716 C1281 754 1170 762 1068 775 C1010 782 962 790 941 800 C1000 816 1101 818 1169 834 C1243 852 1242 866 1181 883 C1084 910 875 933 768 969 Q703 991 670 1012 L1614 1012Z';
  land(nearRight,gradient(660,1020,[[0,blue?'#56747b':'#a97756'],[.28,blue?'#375962':'#755747'],[.6,'#29444c'],[1,'#1e3742']]),'M1626 669 C1514 663 1429 693 1366 719 S1170 764 1067 777 Q969 791 940 801 T500 825 T-400 850',218,['#253c45b3','#d4ae7989','#a389665e','#75918448'],1.8,2.5);
  const fore='M-12 838 C77 826 157 841 213 861 C294 890 369 883 453 905 C523 925 549 944 625 959 Q700 975 770 1011 L-12 1011Z';
  land(fore,gradient(819,1005,[[0,blue?'#4d7477':'#66796f'],[.41,'#36545a'],[1,'#183541']]),'M-12 843 C77 829 156 845 210 864 S367 888 452 910 S549 948 625 964 Q700 982 770 1014',103,['#a6a08291','#b9ad826e','#193b4699','#53716f77'],1.9,-1.7);

  // Swept ranks of wind-flattened marram grass atop the closer ridges.
  function grass(x,y,len,ink,lean) {
    const p=new Path2D();p.moveTo(x,y);p.quadraticCurveTo(x+lean*.5,y-len*.75,x+lean,y-len);stroke(p,ink,.4+len*.037);
  }
  const frontBlock=new Path2D(front), foreBlock=new Path2D(fore), capeBlock=new Path2D(cape);
  for(let i=0;i<5300;i++){
    let x=rand()*870-30, y=618+rand()*223;
    if(!g.isPointInPath(frontBlock,x*canvas.width/W,y*canvas.height/H))continue;
    const L=(1+rand()**2*7)*(1-Math.min(1,(y-620)/230));
    grass(x,y,L,rand()>.62?'#edbb8499':'#5c4a4680',-L*(1+rand()));
  }
  for(let i=0;i<3300;i++){
    let x=rand()*W,y=810+rand()*200;
    if(!g.isPointInPath(foreBlock,x*canvas.width/W,y*canvas.height/H))continue;
    let L=1+rand()**2*14; grass(x,y,L,rand()>.5?'#b0a88d77':'#173e4966',-L*.9);
  }
  // A far line of pines anchors the scale of the shoreline.
  function pine(x,y,h,c) {
    let p=new Path2D();p.moveTo(x-.5,y);p.lineTo(x-.25,y-h*.72);
    for(let j=0;j<4;j++){
      p.moveTo(x-h*(.17-j*.029),y-h*(.23+j*.18));
      p.lineTo(x+h*.025,y-h*(.61+j*.13));
      p.lineTo(x+h*(.15-j*.024),y-h*(.24+j*.18));p.closePath();
    }fillPath(p,c);g.fillStyle=c;g.fillRect(x-.43,y-h*.6,.86,h*.63);
  }
  for(let i=0;i<1000;i++){
    const x=1340+rand()*280, h=1.8+rand()**2*8;
    let y=401;
    while(y<500 && !g.isPointInPath(capeBlock,x*canvas.width/W,y*canvas.height/H))y++;
    if(y<498)pine(x,y+1.4,h,'#4c6971');
  }
  // A stand of wind-shaped shore pines. The same block prints bark and broken needles.
  function windswept(x,y,h) {
    const trunk=new Path2D();
    trunk.moveTo(x-h*.047,y+2);
    trunk.quadraticCurveTo(x+h*.025,y-h*.4,x+h*.24,y-h*.72);
    trunk.quadraticCurveTo(x+h*.05,y-h*.39,x+h*.052,y+1);
    fillPath(trunk,'#233f47');
    for(let j=0;j<10;j++){
      const t=j/10, baseX=x+h*(.015+.16*t*t),baseY=y-h*(.23+.48*t);
      const side=j%3===0?1:-1, dx=(.48-.26*t)*h*side*(.8+rand()*.55);
      const endX=baseX+dx, endY=baseY-h*(.12+rand()*.14);
      const b=new Path2D();b.moveTo(baseX,baseY);
      b.quadraticCurveTo(endX-dx*.12,baseY+h*.03,endX,endY);
      stroke(b,'#2e4649',h*(.022-.009*t));
      const w=h*(.26-.11*t), hh=h*.078;
      for(let k=0;k<36;k++) {
        const u=rand()*2-1;
        const a=endX+u*w, v=endY-Math.sqrt(1-u*u)*hh*rand();
        ellipse(a,v,1+rand()*h*.049,.6+rand()*h*.021,rand()>.77?'#49615d':'#29474a');
      }
    }
  }
  // Two little islands of trees separate the fine distant marks from the big banks.
  for(const [bx,by,h] of [[1414,547,19],[1424,544,24],[1434,544,46],[1447,543,36],[1457,543,55],[1473,540,28],[1481,540,37],[1495,537,18]]) windswept(bx,by,h);
  for(const [bx,by,h] of [[104,636,19],[111,636,31],[122,635,46],[137,634,40],[148,633,24]]) windswept(bx,by,h);
  function flight(x,y,r) {
    const p=new Path2D();p.moveTo(x-r,y-r*.25);p.quadraticCurveTo(x-r*.35,y-r*.28,x,y+r*.15);
    p.quadraticCurveTo(x+r*.45,y-r*.32,x+r*.94,y-r*.41);
    stroke(p,'#5d6764',.53+r*.067);
  }
  flight(836,382,6);flight(854,374,4);flight(868,375,2.8);
  // Offline separation for relighting. Use exactly the same skyline paths.
  if (new URLSearchParams(location.search).get('edition') === 'sky') {
    g.fillStyle = '#fff';
    g.fillRect(0,0,W,H);
    for (const edge of [far,middle,distant,isle,cape]) fillPath(edge,'#000');
    g.fillStyle = '#000';
    g.fillRect(0,490,W,H-490);
    return;
  }
  // A final tooth across all the inks, with sparse fibres in the paper.
  const px=g.getImageData(0,0,canvas.width,canvas.height);
  for(let i=0;i<px.data.length;i+=4){
    const value=(rand()+rand()+rand()-1.5)*(blue?8.7:9.6);
    px.data[i]+=value;px.data[i+1]+=value*.94;px.data[i+2]+=value*.86;
  }
  g.putImageData(px,0,0);
})();
