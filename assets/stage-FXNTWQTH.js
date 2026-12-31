var qh=Uint8Array.fromBase64||(()=>{for(var e=new Uint8Array(128),t=0;t<64;t++)e[t<26?t+65:t<52?t+71:t<62?t-4:t*4-205]=t;return i=>{for(var r=i.length,a=new Uint8Array((r-(i[r-1]=="=")-(i[r-2]=="="))*3/4|0),n=0,s=0;n<r;){var o=e[i.charCodeAt(n++)],l=e[i.charCodeAt(n++)],h=e[i.charCodeAt(n++)],u=e[i.charCodeAt(n++)];a[s++]=o<<2|l>>4,a[s++]=l<<4|h>>2,a[s++]=h<<6|u}return a}})(),Zh=0,Co=1,$h=2,ha=1,ec=2,na=3,hr=0,Xt=1,Hi=2,Gi=0,ca=1,Ro=2,Po=3,Do=4,tc=5,Ir=100,ic=101,rc=102,ac=103,nc=104,sc=200,oc=201,lc=202,hc=203,zl=204,Gl=205,cc=206,uc=207,dc=208,pc=209,Ac=210,fc=211,mc=212,gc=213,vc=214,ps=0,As=1,fs=2,Aa=3,ms=4,gs=5,vs=6,_s=7,Vl=0,_c=1,Mc=2,gi=0,kl=1,Wl=2,Ql=3,Xl=4,jl=5,Yl=6,ho=7,Kl=300,cr=301,Or=302,Cn=303,Rn=304,wn=306,Ms=1e3,zi=1001,xs=1002,Ft=1003,xc=1004,Da=1005,zt=1006,Pn=1007,or=1008,ri=1009,Jl=1010,ql=1011,fa=1012,co=1013,Ci=1014,fi=1015,Ri=1016,uo=1017,po=1018,ma=1020,Zl=35902,$l=35899,eh=1021,th=1022,mi=1023,ki=1026,lr=1027,Ao=1028,fo=1029,ur=1030,mo=1031,go=1033,hn=33776,cn=33777,un=33778,dn=33779,Ss=35840,ys=35841,Es=35842,ws=35843,Ts=36196,bs=37492,Cs=37496,Rs=37488,Ps=37489,gn=37490,Ds=37491,Is=37808,Ls=37809,Ns=37810,Us=37811,Bs=37812,Fs=37813,Os=37814,Hs=37815,zs=37816,Gs=37817,Vs=37818,ks=37819,Ws=37820,Qs=37821,Xs=36492,js=36494,Ys=36495,Ks=36283,Js=36284,vn=36285,qs=36286,_n=2300,Zs=2301,Dn=2302,Io=2303,Lo=2400,No=2401,Uo=2402,Sc=3200,$s=0,yc=1,qi="",ti="srgb",Mn="srgb-linear",xn="linear",_t="srgb",In=7680,Ec=519,wc=512,Tc=513,bc=514,vo=515,Cc=516,Rc=517,_o=518,Pc=519,Dc=35044,Ln=35048,Bo="300 es",wi=2e3,ga=2001;function Ic(e){for(let t=e.length-1;t>=0;--t)if(e[t]>=65535)return!0;return!1}function Lc(e){return ArrayBuffer.isView(e)&&!(e instanceof DataView)}function Sn(e){return document.createElementNS("http://www.w3.org/1999/xhtml",e)}function Nc(){let e=Sn("canvas");return e.style.display="block",e}var Fo={},Hr=null;function Oo(...e){let t="THREE."+e.shift();Hr?Hr("log",t,...e):console.log(t,...e)}function ih(e){let t=e[0];if(typeof t=="string"&&t.startsWith("TSL:")){let i=e[1];i&&i.isStackTrace?e[0]+=" "+i.getLocation():e[1]='Stack trace not available. Enable "THREE.Node.captureStackTrace" to capture stack traces.'}return e}function Qe(...e){e=ih(e);let t="THREE."+e.shift();if(Hr)Hr("warn",t,...e);else{let i=e[0];i&&i.isStackTrace?console.warn(i.getError(t)):console.warn(t,...e)}}function Xe(...e){e=ih(e);let t="THREE."+e.shift();if(Hr)Hr("error",t,...e);else{let i=e[0];i&&i.isStackTrace?console.error(i.getError(t)):console.error(t,...e)}}function Br(...e){let t=e.join(" ");t in Fo||(Fo[t]=!0,Qe(...e))}function Uc(e,t,i){return new Promise(function(r,a){function n(){switch(e.clientWaitSync(t,e.SYNC_FLUSH_COMMANDS_BIT,0)){case e.WAIT_FAILED:a();break;case e.TIMEOUT_EXPIRED:setTimeout(n,i);break;default:r()}}setTimeout(n,i)})}var Bc={[ps]:As,[fs]:vs,[ms]:_s,[Aa]:gs,[As]:ps,[vs]:fs,[_s]:ms,[gs]:Aa},pr=class{addEventListener(e,t){this._listeners===void 0&&(this._listeners={});let i=this._listeners;i[e]===void 0&&(i[e]=[]),i[e].indexOf(t)===-1&&i[e].push(t)}hasEventListener(e,t){let i=this._listeners;return i===void 0?!1:i[e]!==void 0&&i[e].indexOf(t)!==-1}removeEventListener(e,t){let i=this._listeners;if(i===void 0)return;let r=i[e];if(r!==void 0){let a=r.indexOf(t);a!==-1&&r.splice(a,1)}}dispatchEvent(e){let t=this._listeners;if(t===void 0)return;let i=t[e.type];if(i!==void 0){e.target=this;let r=i.slice(0);for(let a=0,n=r.length;a<n;a++)r[a].call(this,e);e.target=null}}},Ot=["00","01","02","03","04","05","06","07","08","09","0a","0b","0c","0d","0e","0f","10","11","12","13","14","15","16","17","18","19","1a","1b","1c","1d","1e","1f","20","21","22","23","24","25","26","27","28","29","2a","2b","2c","2d","2e","2f","30","31","32","33","34","35","36","37","38","39","3a","3b","3c","3d","3e","3f","40","41","42","43","44","45","46","47","48","49","4a","4b","4c","4d","4e","4f","50","51","52","53","54","55","56","57","58","59","5a","5b","5c","5d","5e","5f","60","61","62","63","64","65","66","67","68","69","6a","6b","6c","6d","6e","6f","70","71","72","73","74","75","76","77","78","79","7a","7b","7c","7d","7e","7f","80","81","82","83","84","85","86","87","88","89","8a","8b","8c","8d","8e","8f","90","91","92","93","94","95","96","97","98","99","9a","9b","9c","9d","9e","9f","a0","a1","a2","a3","a4","a5","a6","a7","a8","a9","aa","ab","ac","ad","ae","af","b0","b1","b2","b3","b4","b5","b6","b7","b8","b9","ba","bb","bc","bd","be","bf","c0","c1","c2","c3","c4","c5","c6","c7","c8","c9","ca","cb","cc","cd","ce","cf","d0","d1","d2","d3","d4","d5","d6","d7","d8","d9","da","db","dc","dd","de","df","e0","e1","e2","e3","e4","e5","e6","e7","e8","e9","ea","eb","ec","ed","ee","ef","f0","f1","f2","f3","f4","f5","f6","f7","f8","f9","fa","fb","fc","fd","fe","ff"],Nn=Math.PI/180,eo=180/Math.PI;function kr(){let e=Math.random()*4294967295|0,t=Math.random()*4294967295|0,i=Math.random()*4294967295|0,r=Math.random()*4294967295|0;return(Ot[e&255]+Ot[e>>8&255]+Ot[e>>16&255]+Ot[e>>24&255]+"-"+Ot[t&255]+Ot[t>>8&255]+"-"+Ot[t>>16&15|64]+Ot[t>>24&255]+"-"+Ot[i&63|128]+Ot[i>>8&255]+"-"+Ot[i>>16&255]+Ot[i>>24&255]+Ot[r&255]+Ot[r>>8&255]+Ot[r>>16&255]+Ot[r>>24&255]).toLowerCase()}function nt(e,t,i){return Math.max(t,Math.min(i,e))}function Fc(e,t){return(e%t+t)%t}function Un(e,t,i){return(1-i)*e+i*t}function jr(e,t){switch(t.constructor){case Float32Array:return e;case Uint32Array:return e/4294967295;case Uint16Array:return e/65535;case Uint8Array:case Uint8ClampedArray:return e/255;case Int32Array:return Math.max(e/2147483647,-1);case Int16Array:return Math.max(e/32767,-1);case Int8Array:return Math.max(e/127,-1);default:throw new Error("THREE.MathUtils: Invalid component type.")}}function Kt(e,t){switch(t.constructor){case Float32Array:return e;case Uint32Array:return Math.round(e*4294967295);case Uint16Array:return Math.round(e*65535);case Uint8Array:case Uint8ClampedArray:return Math.round(e*255);case Int32Array:return Math.round(e*2147483647);case Int16Array:return Math.round(e*32767);case Int8Array:return Math.round(e*127);default:throw new Error("THREE.MathUtils: Invalid component type.")}}var rh=class{constructor(t=0,i=0){this.x=t,this.y=i}get width(){return this.x}set width(t){this.x=t}get height(){return this.y}set height(t){this.y=t}set(t,i){return this.x=t,this.y=i,this}setScalar(t){return this.x=t,this.y=t,this}setX(t){return this.x=t,this}setY(t){return this.y=t,this}setComponent(t,i){switch(t){case 0:this.x=i;break;case 1:this.y=i;break;default:throw new Error("THREE.Vector2: index is out of range: "+t)}return this}getComponent(t){switch(t){case 0:return this.x;case 1:return this.y;default:throw new Error("THREE.Vector2: index is out of range: "+t)}}clone(){return new this.constructor(this.x,this.y)}copy(t){return this.x=t.x,this.y=t.y,this}add(t){return this.x+=t.x,this.y+=t.y,this}addScalar(t){return this.x+=t,this.y+=t,this}addVectors(t,i){return this.x=t.x+i.x,this.y=t.y+i.y,this}addScaledVector(t,i){return this.x+=t.x*i,this.y+=t.y*i,this}sub(t){return this.x-=t.x,this.y-=t.y,this}subScalar(t){return this.x-=t,this.y-=t,this}subVectors(t,i){return this.x=t.x-i.x,this.y=t.y-i.y,this}multiply(t){return this.x*=t.x,this.y*=t.y,this}multiplyScalar(t){return this.x*=t,this.y*=t,this}divide(t){return this.x/=t.x,this.y/=t.y,this}divideScalar(t){return this.multiplyScalar(1/t)}applyMatrix3(t){let i=this.x,r=this.y,a=t.elements;return this.x=a[0]*i+a[3]*r+a[6],this.y=a[1]*i+a[4]*r+a[7],this}min(t){return this.x=Math.min(this.x,t.x),this.y=Math.min(this.y,t.y),this}max(t){return this.x=Math.max(this.x,t.x),this.y=Math.max(this.y,t.y),this}clamp(t,i){return this.x=nt(this.x,t.x,i.x),this.y=nt(this.y,t.y,i.y),this}clampScalar(t,i){return this.x=nt(this.x,t,i),this.y=nt(this.y,t,i),this}clampLength(t,i){let r=this.length();return this.divideScalar(r||1).multiplyScalar(nt(r,t,i))}floor(){return this.x=Math.floor(this.x),this.y=Math.floor(this.y),this}ceil(){return this.x=Math.ceil(this.x),this.y=Math.ceil(this.y),this}round(){return this.x=Math.round(this.x),this.y=Math.round(this.y),this}roundToZero(){return this.x=Math.trunc(this.x),this.y=Math.trunc(this.y),this}negate(){return this.x=-this.x,this.y=-this.y,this}dot(t){return this.x*t.x+this.y*t.y}cross(t){return this.x*t.y-this.y*t.x}lengthSq(){return this.x*this.x+this.y*this.y}length(){return Math.sqrt(this.x*this.x+this.y*this.y)}manhattanLength(){return Math.abs(this.x)+Math.abs(this.y)}normalize(){return this.divideScalar(this.length()||1)}angle(){return Math.atan2(-this.y,-this.x)+Math.PI}angleTo(t){let i=Math.sqrt(this.lengthSq()*t.lengthSq());if(i===0)return Math.PI/2;let r=this.dot(t)/i;return Math.acos(nt(r,-1,1))}distanceTo(t){return Math.sqrt(this.distanceToSquared(t))}distanceToSquared(t){let i=this.x-t.x,r=this.y-t.y;return i*i+r*r}manhattanDistanceTo(t){return Math.abs(this.x-t.x)+Math.abs(this.y-t.y)}setLength(t){return this.normalize().multiplyScalar(t)}lerp(t,i){return this.x+=(t.x-this.x)*i,this.y+=(t.y-this.y)*i,this}lerpVectors(t,i,r){return this.x=t.x+(i.x-t.x)*r,this.y=t.y+(i.y-t.y)*r,this}equals(t){return t.x===this.x&&t.y===this.y}fromArray(t,i=0){return this.x=t[i],this.y=t[i+1],this}toArray(t=[],i=0){return t[i]=this.x,t[i+1]=this.y,t}fromBufferAttribute(t,i){return this.x=t.getX(i),this.y=t.getY(i),this}rotateAround(t,i){let r=Math.cos(i),a=Math.sin(i),n=this.x-t.x,s=this.y-t.y;return this.x=n*r-s*a+t.x,this.y=n*a+s*r+t.y,this}random(){return this.x=Math.random(),this.y=Math.random(),this}*[Symbol.iterator](){yield this.x,yield this.y}};rh.prototype.isVector2=!0;var _e=rh,Ti=class{constructor(e=0,t=0,i=0,r=1){this.isQuaternion=!0,this._x=e,this._y=t,this._z=i,this._w=r}static slerpFlat(e,t,i,r,a,n,s){let o=i[r+0],l=i[r+1],h=i[r+2],u=i[r+3],p=a[n+0],c=a[n+1],A=a[n+2],_=a[n+3];if(u!==_||o!==p||l!==c||h!==A){let M=o*p+l*c+h*A+u*_;M<0&&(p=-p,c=-c,A=-A,_=-_,M=-M);let f=1-s;if(M<.9995){let d=Math.acos(M),w=Math.sin(d);f=Math.sin(f*d)/w,s=Math.sin(s*d)/w,o=o*f+p*s,l=l*f+c*s,h=h*f+A*s,u=u*f+_*s}else{o=o*f+p*s,l=l*f+c*s,h=h*f+A*s,u=u*f+_*s;let d=1/Math.sqrt(o*o+l*l+h*h+u*u);o*=d,l*=d,h*=d,u*=d}}e[t]=o,e[t+1]=l,e[t+2]=h,e[t+3]=u}static multiplyQuaternionsFlat(e,t,i,r,a,n){let s=i[r],o=i[r+1],l=i[r+2],h=i[r+3],u=a[n],p=a[n+1],c=a[n+2],A=a[n+3];return e[t]=s*A+h*u+o*c-l*p,e[t+1]=o*A+h*p+l*u-s*c,e[t+2]=l*A+h*c+s*p-o*u,e[t+3]=h*A-s*u-o*p-l*c,e}get x(){return this._x}set x(e){this._x=e,this._onChangeCallback()}get y(){return this._y}set y(e){this._y=e,this._onChangeCallback()}get z(){return this._z}set z(e){this._z=e,this._onChangeCallback()}get w(){return this._w}set w(e){this._w=e,this._onChangeCallback()}set(e,t,i,r){return this._x=e,this._y=t,this._z=i,this._w=r,this._onChangeCallback(),this}clone(){return new this.constructor(this._x,this._y,this._z,this._w)}copy(e){return this._x=e.x,this._y=e.y,this._z=e.z,this._w=e.w,this._onChangeCallback(),this}setFromEuler(e,t=!0){let i=e._x,r=e._y,a=e._z,n=e._order,s=Math.cos,o=Math.sin,l=s(i/2),h=s(r/2),u=s(a/2),p=o(i/2),c=o(r/2),A=o(a/2);switch(n){case"XYZ":this._x=p*h*u+l*c*A,this._y=l*c*u-p*h*A,this._z=l*h*A+p*c*u,this._w=l*h*u-p*c*A;break;case"YXZ":this._x=p*h*u+l*c*A,this._y=l*c*u-p*h*A,this._z=l*h*A-p*c*u,this._w=l*h*u+p*c*A;break;case"ZXY":this._x=p*h*u-l*c*A,this._y=l*c*u+p*h*A,this._z=l*h*A+p*c*u,this._w=l*h*u-p*c*A;break;case"ZYX":this._x=p*h*u-l*c*A,this._y=l*c*u+p*h*A,this._z=l*h*A-p*c*u,this._w=l*h*u+p*c*A;break;case"YZX":this._x=p*h*u+l*c*A,this._y=l*c*u+p*h*A,this._z=l*h*A-p*c*u,this._w=l*h*u-p*c*A;break;case"XZY":this._x=p*h*u-l*c*A,this._y=l*c*u-p*h*A,this._z=l*h*A+p*c*u,this._w=l*h*u+p*c*A;break;default:Qe("Quaternion: .setFromEuler() encountered an unknown order: "+n)}return t===!0&&this._onChangeCallback(),this}setFromAxisAngle(e,t){let i=t/2,r=Math.sin(i);return this._x=e.x*r,this._y=e.y*r,this._z=e.z*r,this._w=Math.cos(i),this._onChangeCallback(),this}setFromRotationMatrix(e){let t=e.elements,i=t[0],r=t[4],a=t[8],n=t[1],s=t[5],o=t[9],l=t[2],h=t[6],u=t[10],p=i+s+u;if(p>0){let c=.5/Math.sqrt(p+1);this._w=.25/c,this._x=(h-o)*c,this._y=(a-l)*c,this._z=(n-r)*c}else if(i>s&&i>u){let c=2*Math.sqrt(1+i-s-u);this._w=(h-o)/c,this._x=.25*c,this._y=(r+n)/c,this._z=(a+l)/c}else if(s>u){let c=2*Math.sqrt(1+s-i-u);this._w=(a-l)/c,this._x=(r+n)/c,this._y=.25*c,this._z=(o+h)/c}else{let c=2*Math.sqrt(1+u-i-s);this._w=(n-r)/c,this._x=(a+l)/c,this._y=(o+h)/c,this._z=.25*c}return this._onChangeCallback(),this}setFromUnitVectors(e,t){let i=e.dot(t)+1;return i<1e-8?(i=0,Math.abs(e.x)>Math.abs(e.z)?(this._x=-e.y,this._y=e.x,this._z=0,this._w=i):(this._x=0,this._y=-e.z,this._z=e.y,this._w=i)):(this._x=e.y*t.z-e.z*t.y,this._y=e.z*t.x-e.x*t.z,this._z=e.x*t.y-e.y*t.x,this._w=i),this.normalize()}angleTo(e){return 2*Math.acos(Math.abs(nt(this.dot(e),-1,1)))}rotateTowards(e,t){let i=this.angleTo(e);if(i===0)return this;let r=Math.min(1,t/i);return this.slerp(e,r),this}identity(){return this.set(0,0,0,1)}invert(){return this.conjugate()}conjugate(){return this._x*=-1,this._y*=-1,this._z*=-1,this._onChangeCallback(),this}dot(e){return this._x*e._x+this._y*e._y+this._z*e._z+this._w*e._w}lengthSq(){return this._x*this._x+this._y*this._y+this._z*this._z+this._w*this._w}length(){return Math.sqrt(this._x*this._x+this._y*this._y+this._z*this._z+this._w*this._w)}normalize(){let e=this.length();return e===0?(this._x=0,this._y=0,this._z=0,this._w=1):(e=1/e,this._x=this._x*e,this._y=this._y*e,this._z=this._z*e,this._w=this._w*e),this._onChangeCallback(),this}multiply(e){return this.multiplyQuaternions(this,e)}premultiply(e){return this.multiplyQuaternions(e,this)}multiplyQuaternions(e,t){let i=e._x,r=e._y,a=e._z,n=e._w,s=t._x,o=t._y,l=t._z,h=t._w;return this._x=i*h+n*s+r*l-a*o,this._y=r*h+n*o+a*s-i*l,this._z=a*h+n*l+i*o-r*s,this._w=n*h-i*s-r*o-a*l,this._onChangeCallback(),this}slerp(e,t){let i=e._x,r=e._y,a=e._z,n=e._w,s=this.dot(e);s<0&&(i=-i,r=-r,a=-a,n=-n,s=-s);let o=1-t;if(s<.9995){let l=Math.acos(s),h=Math.sin(l);o=Math.sin(o*l)/h,t=Math.sin(t*l)/h,this._x=this._x*o+i*t,this._y=this._y*o+r*t,this._z=this._z*o+a*t,this._w=this._w*o+n*t,this._onChangeCallback()}else this._x=this._x*o+i*t,this._y=this._y*o+r*t,this._z=this._z*o+a*t,this._w=this._w*o+n*t,this.normalize();return this}slerpQuaternions(e,t,i){return this.copy(e).slerp(t,i)}random(){let e=2*Math.PI*Math.random(),t=2*Math.PI*Math.random(),i=Math.random(),r=Math.sqrt(1-i),a=Math.sqrt(i);return this.set(r*Math.sin(e),r*Math.cos(e),a*Math.sin(t),a*Math.cos(t))}equals(e){return e._x===this._x&&e._y===this._y&&e._z===this._z&&e._w===this._w}fromArray(e,t=0){return this._x=e[t],this._y=e[t+1],this._z=e[t+2],this._w=e[t+3],this._onChangeCallback(),this}toArray(e=[],t=0){return e[t]=this._x,e[t+1]=this._y,e[t+2]=this._z,e[t+3]=this._w,e}fromBufferAttribute(e,t){return this._x=e.getX(t),this._y=e.getY(t),this._z=e.getZ(t),this._w=e.getW(t),this._onChangeCallback(),this}toJSON(){return this.toArray()}_onChange(e){return this._onChangeCallback=e,this}_onChangeCallback(){}*[Symbol.iterator](){yield this._x,yield this._y,yield this._z,yield this._w}},ah=class{constructor(t=0,i=0,r=0){this.x=t,this.y=i,this.z=r}set(t,i,r){return r===void 0&&(r=this.z),this.x=t,this.y=i,this.z=r,this}setScalar(t){return this.x=t,this.y=t,this.z=t,this}setX(t){return this.x=t,this}setY(t){return this.y=t,this}setZ(t){return this.z=t,this}setComponent(t,i){switch(t){case 0:this.x=i;break;case 1:this.y=i;break;case 2:this.z=i;break;default:throw new Error("THREE.Vector3: index is out of range: "+t)}return this}getComponent(t){switch(t){case 0:return this.x;case 1:return this.y;case 2:return this.z;default:throw new Error("THREE.Vector3: index is out of range: "+t)}}clone(){return new this.constructor(this.x,this.y,this.z)}copy(t){return this.x=t.x,this.y=t.y,this.z=t.z,this}add(t){return this.x+=t.x,this.y+=t.y,this.z+=t.z,this}addScalar(t){return this.x+=t,this.y+=t,this.z+=t,this}addVectors(t,i){return this.x=t.x+i.x,this.y=t.y+i.y,this.z=t.z+i.z,this}addScaledVector(t,i){return this.x+=t.x*i,this.y+=t.y*i,this.z+=t.z*i,this}sub(t){return this.x-=t.x,this.y-=t.y,this.z-=t.z,this}subScalar(t){return this.x-=t,this.y-=t,this.z-=t,this}subVectors(t,i){return this.x=t.x-i.x,this.y=t.y-i.y,this.z=t.z-i.z,this}multiply(t){return this.x*=t.x,this.y*=t.y,this.z*=t.z,this}multiplyScalar(t){return this.x*=t,this.y*=t,this.z*=t,this}multiplyVectors(t,i){return this.x=t.x*i.x,this.y=t.y*i.y,this.z=t.z*i.z,this}applyEuler(t){return this.applyQuaternion(Ho.setFromEuler(t))}applyAxisAngle(t,i){return this.applyQuaternion(Ho.setFromAxisAngle(t,i))}applyMatrix3(t){let i=this.x,r=this.y,a=this.z,n=t.elements;return this.x=n[0]*i+n[3]*r+n[6]*a,this.y=n[1]*i+n[4]*r+n[7]*a,this.z=n[2]*i+n[5]*r+n[8]*a,this}applyNormalMatrix(t){return this.applyMatrix3(t).normalize()}applyMatrix4(t){let i=this.x,r=this.y,a=this.z,n=t.elements,s=1/(n[3]*i+n[7]*r+n[11]*a+n[15]);return this.x=(n[0]*i+n[4]*r+n[8]*a+n[12])*s,this.y=(n[1]*i+n[5]*r+n[9]*a+n[13])*s,this.z=(n[2]*i+n[6]*r+n[10]*a+n[14])*s,this}applyQuaternion(t){let i=this.x,r=this.y,a=this.z,n=t.x,s=t.y,o=t.z,l=t.w,h=2*(s*a-o*r),u=2*(o*i-n*a),p=2*(n*r-s*i);return this.x=i+l*h+s*p-o*u,this.y=r+l*u+o*h-n*p,this.z=a+l*p+n*u-s*h,this}project(t){return this.applyMatrix4(t.matrixWorldInverse).applyMatrix4(t.projectionMatrix)}unproject(t){return this.applyMatrix4(t.projectionMatrixInverse).applyMatrix4(t.matrixWorld)}transformDirection(t){let i=this.x,r=this.y,a=this.z,n=t.elements;return this.x=n[0]*i+n[4]*r+n[8]*a,this.y=n[1]*i+n[5]*r+n[9]*a,this.z=n[2]*i+n[6]*r+n[10]*a,this.normalize()}divide(t){return this.x/=t.x,this.y/=t.y,this.z/=t.z,this}divideScalar(t){return this.multiplyScalar(1/t)}min(t){return this.x=Math.min(this.x,t.x),this.y=Math.min(this.y,t.y),this.z=Math.min(this.z,t.z),this}max(t){return this.x=Math.max(this.x,t.x),this.y=Math.max(this.y,t.y),this.z=Math.max(this.z,t.z),this}clamp(t,i){return this.x=nt(this.x,t.x,i.x),this.y=nt(this.y,t.y,i.y),this.z=nt(this.z,t.z,i.z),this}clampScalar(t,i){return this.x=nt(this.x,t,i),this.y=nt(this.y,t,i),this.z=nt(this.z,t,i),this}clampLength(t,i){let r=this.length();return this.divideScalar(r||1).multiplyScalar(nt(r,t,i))}floor(){return this.x=Math.floor(this.x),this.y=Math.floor(this.y),this.z=Math.floor(this.z),this}ceil(){return this.x=Math.ceil(this.x),this.y=Math.ceil(this.y),this.z=Math.ceil(this.z),this}round(){return this.x=Math.round(this.x),this.y=Math.round(this.y),this.z=Math.round(this.z),this}roundToZero(){return this.x=Math.trunc(this.x),this.y=Math.trunc(this.y),this.z=Math.trunc(this.z),this}negate(){return this.x=-this.x,this.y=-this.y,this.z=-this.z,this}dot(t){return this.x*t.x+this.y*t.y+this.z*t.z}lengthSq(){return this.x*this.x+this.y*this.y+this.z*this.z}length(){return Math.sqrt(this.x*this.x+this.y*this.y+this.z*this.z)}manhattanLength(){return Math.abs(this.x)+Math.abs(this.y)+Math.abs(this.z)}normalize(){return this.divideScalar(this.length()||1)}setLength(t){return this.normalize().multiplyScalar(t)}lerp(t,i){return this.x+=(t.x-this.x)*i,this.y+=(t.y-this.y)*i,this.z+=(t.z-this.z)*i,this}lerpVectors(t,i,r){return this.x=t.x+(i.x-t.x)*r,this.y=t.y+(i.y-t.y)*r,this.z=t.z+(i.z-t.z)*r,this}cross(t){return this.crossVectors(this,t)}crossVectors(t,i){let r=t.x,a=t.y,n=t.z,s=i.x,o=i.y,l=i.z;return this.x=a*l-n*o,this.y=n*s-r*l,this.z=r*o-a*s,this}projectOnVector(t){let i=t.lengthSq();if(i===0)return this.set(0,0,0);let r=t.dot(this)/i;return this.copy(t).multiplyScalar(r)}projectOnPlane(t){return Bn.copy(this).projectOnVector(t),this.sub(Bn)}reflect(t){return this.sub(Bn.copy(t).multiplyScalar(2*this.dot(t)))}angleTo(t){let i=Math.sqrt(this.lengthSq()*t.lengthSq());if(i===0)return Math.PI/2;let r=this.dot(t)/i;return Math.acos(nt(r,-1,1))}distanceTo(t){return Math.sqrt(this.distanceToSquared(t))}distanceToSquared(t){let i=this.x-t.x,r=this.y-t.y,a=this.z-t.z;return i*i+r*r+a*a}manhattanDistanceTo(t){return Math.abs(this.x-t.x)+Math.abs(this.y-t.y)+Math.abs(this.z-t.z)}setFromSpherical(t){return this.setFromSphericalCoords(t.radius,t.phi,t.theta)}setFromSphericalCoords(t,i,r){let a=Math.sin(i)*t;return this.x=a*Math.sin(r),this.y=Math.cos(i)*t,this.z=a*Math.cos(r),this}setFromCylindrical(t){return this.setFromCylindricalCoords(t.radius,t.theta,t.y)}setFromCylindricalCoords(t,i,r){return this.x=t*Math.sin(i),this.y=r,this.z=t*Math.cos(i),this}setFromMatrixPosition(t){let i=t.elements;return this.x=i[12],this.y=i[13],this.z=i[14],this}setFromMatrixScale(t){let i=this.setFromMatrixColumn(t,0).length(),r=this.setFromMatrixColumn(t,1).length(),a=this.setFromMatrixColumn(t,2).length();return this.x=i,this.y=r,this.z=a,this}setFromMatrixColumn(t,i){return this.fromArray(t.elements,i*4)}setFromMatrix3Column(t,i){return this.fromArray(t.elements,i*3)}setFromEuler(t){return this.x=t._x,this.y=t._y,this.z=t._z,this}setFromColor(t){return this.x=t.r,this.y=t.g,this.z=t.b,this}equals(t){return t.x===this.x&&t.y===this.y&&t.z===this.z}fromArray(t,i=0){return this.x=t[i],this.y=t[i+1],this.z=t[i+2],this}toArray(t=[],i=0){return t[i]=this.x,t[i+1]=this.y,t[i+2]=this.z,t}fromBufferAttribute(t,i){return this.x=t.getX(i),this.y=t.getY(i),this.z=t.getZ(i),this}random(){return this.x=Math.random(),this.y=Math.random(),this.z=Math.random(),this}randomDirection(){let t=Math.random()*Math.PI*2,i=Math.random()*2-1,r=Math.sqrt(1-i*i);return this.x=r*Math.cos(t),this.y=i,this.z=r*Math.sin(t),this}*[Symbol.iterator](){yield this.x,yield this.y,yield this.z}};ah.prototype.isVector3=!0;var F=ah,Bn=new F,Ho=new Ti,nh=class{constructor(t,i,r,a,n,s,o,l,h){this.elements=[1,0,0,0,1,0,0,0,1],t!==void 0&&this.set(t,i,r,a,n,s,o,l,h)}set(t,i,r,a,n,s,o,l,h){let u=this.elements;return u[0]=t,u[1]=a,u[2]=o,u[3]=i,u[4]=n,u[5]=l,u[6]=r,u[7]=s,u[8]=h,this}identity(){return this.set(1,0,0,0,1,0,0,0,1),this}copy(t){let i=this.elements,r=t.elements;return i[0]=r[0],i[1]=r[1],i[2]=r[2],i[3]=r[3],i[4]=r[4],i[5]=r[5],i[6]=r[6],i[7]=r[7],i[8]=r[8],this}extractBasis(t,i,r){return t.setFromMatrix3Column(this,0),i.setFromMatrix3Column(this,1),r.setFromMatrix3Column(this,2),this}setFromMatrix4(t){let i=t.elements;return this.set(i[0],i[4],i[8],i[1],i[5],i[9],i[2],i[6],i[10]),this}multiply(t){return this.multiplyMatrices(this,t)}premultiply(t){return this.multiplyMatrices(t,this)}multiplyMatrices(t,i){let r=t.elements,a=i.elements,n=this.elements,s=r[0],o=r[3],l=r[6],h=r[1],u=r[4],p=r[7],c=r[2],A=r[5],_=r[8],M=a[0],f=a[3],d=a[6],w=a[1],b=a[4],x=a[7],E=a[2],T=a[5],C=a[8];return n[0]=s*M+o*w+l*E,n[3]=s*f+o*b+l*T,n[6]=s*d+o*x+l*C,n[1]=h*M+u*w+p*E,n[4]=h*f+u*b+p*T,n[7]=h*d+u*x+p*C,n[2]=c*M+A*w+_*E,n[5]=c*f+A*b+_*T,n[8]=c*d+A*x+_*C,this}multiplyScalar(t){let i=this.elements;return i[0]*=t,i[3]*=t,i[6]*=t,i[1]*=t,i[4]*=t,i[7]*=t,i[2]*=t,i[5]*=t,i[8]*=t,this}determinant(){let t=this.elements,i=t[0],r=t[1],a=t[2],n=t[3],s=t[4],o=t[5],l=t[6],h=t[7],u=t[8];return i*s*u-i*o*h-r*n*u+r*o*l+a*n*h-a*s*l}invert(){let t=this.elements,i=t[0],r=t[1],a=t[2],n=t[3],s=t[4],o=t[5],l=t[6],h=t[7],u=t[8],p=u*s-o*h,c=o*l-u*n,A=h*n-s*l,_=i*p+r*c+a*A;if(_===0)return this.set(0,0,0,0,0,0,0,0,0);let M=1/_;return t[0]=p*M,t[1]=(a*h-u*r)*M,t[2]=(o*r-a*s)*M,t[3]=c*M,t[4]=(u*i-a*l)*M,t[5]=(a*n-o*i)*M,t[6]=A*M,t[7]=(r*l-h*i)*M,t[8]=(s*i-r*n)*M,this}transpose(){let t,i=this.elements;return t=i[1],i[1]=i[3],i[3]=t,t=i[2],i[2]=i[6],i[6]=t,t=i[5],i[5]=i[7],i[7]=t,this}getNormalMatrix(t){return this.setFromMatrix4(t).invert().transpose()}transposeIntoArray(t){let i=this.elements;return t[0]=i[0],t[1]=i[3],t[2]=i[6],t[3]=i[1],t[4]=i[4],t[5]=i[7],t[6]=i[2],t[7]=i[5],t[8]=i[8],this}setUvTransform(t,i,r,a,n,s,o){let l=Math.cos(n),h=Math.sin(n);return this.set(r*l,r*h,-r*(l*s+h*o)+s+t,-a*h,a*l,-a*(-h*s+l*o)+o+i,0,0,1),this}scale(t,i){return Br("Matrix3: .scale() is deprecated. Use .makeScale() instead."),this.premultiply(Fn.makeScale(t,i)),this}rotate(t){return Br("Matrix3: .rotate() is deprecated. Use .makeRotation() instead."),this.premultiply(Fn.makeRotation(-t)),this}translate(t,i){return Br("Matrix3: .translate() is deprecated. Use .makeTranslation() instead."),this.premultiply(Fn.makeTranslation(t,i)),this}makeTranslation(t,i){return t.isVector2?this.set(1,0,t.x,0,1,t.y,0,0,1):this.set(1,0,t,0,1,i,0,0,1),this}makeRotation(t){let i=Math.cos(t),r=Math.sin(t);return this.set(i,-r,0,r,i,0,0,0,1),this}makeScale(t,i){return this.set(t,0,0,0,i,0,0,0,1),this}equals(t){let i=this.elements,r=t.elements;for(let a=0;a<9;a++)if(i[a]!==r[a])return!1;return!0}fromArray(t,i=0){for(let r=0;r<9;r++)this.elements[r]=t[r+i];return this}toArray(t=[],i=0){let r=this.elements;return t[i]=r[0],t[i+1]=r[1],t[i+2]=r[2],t[i+3]=r[3],t[i+4]=r[4],t[i+5]=r[5],t[i+6]=r[6],t[i+7]=r[7],t[i+8]=r[8],t}clone(){return new this.constructor().fromArray(this.elements)}};nh.prototype.isMatrix3=!0;var et=nh,Fn=new et,zo=new et().set(.4123908,.3575843,.1804808,.212639,.7151687,.0721923,.0193308,.1191948,.9505322),Go=new et().set(3.2409699,-1.5373832,-.4986108,-.9692436,1.8759675,.0415551,.0556301,-.203977,1.0569715);function Oc(){let e={enabled:!0,workingColorSpace:Mn,spaces:{},convert:function(a,n,s){return this.enabled===!1||n===s||!n||!s||(this.spaces[n].transfer===_t&&(a.r=Vi(a.r),a.g=Vi(a.g),a.b=Vi(a.b)),this.spaces[n].primaries!==this.spaces[s].primaries&&(a.applyMatrix3(this.spaces[n].toXYZ),a.applyMatrix3(this.spaces[s].fromXYZ)),this.spaces[s].transfer===_t&&(a.r=Fr(a.r),a.g=Fr(a.g),a.b=Fr(a.b))),a},workingToColorSpace:function(a,n){return this.convert(a,this.workingColorSpace,n)},colorSpaceToWorking:function(a,n){return this.convert(a,n,this.workingColorSpace)},getPrimaries:function(a){return this.spaces[a].primaries},getTransfer:function(a){return a===qi?xn:this.spaces[a].transfer},getToneMappingMode:function(a){return this.spaces[a].outputColorSpaceConfig.toneMappingMode||"standard"},getLuminanceCoefficients:function(a,n=this.workingColorSpace){return a.fromArray(this.spaces[n].luminanceCoefficients)},define:function(a){Object.assign(this.spaces,a)},_getMatrix:function(a,n,s){return a.copy(this.spaces[n].toXYZ).multiply(this.spaces[s].fromXYZ)},_getDrawingBufferColorSpace:function(a){return this.spaces[a].outputColorSpaceConfig.drawingBufferColorSpace},_getUnpackColorSpace:function(a=this.workingColorSpace){return this.spaces[a].workingColorSpaceConfig.unpackColorSpace},fromWorkingColorSpace:function(a,n){return Br("ColorManagement: .fromWorkingColorSpace() has been renamed to .workingToColorSpace()."),e.workingToColorSpace(a,n)},toWorkingColorSpace:function(a,n){return Br("ColorManagement: .toWorkingColorSpace() has been renamed to .colorSpaceToWorking()."),e.colorSpaceToWorking(a,n)}},t=[.64,.33,.3,.6,.15,.06],i=[.2126,.7152,.0722],r=[.3127,.329];return e.define({[Mn]:{primaries:t,whitePoint:r,transfer:xn,toXYZ:zo,fromXYZ:Go,luminanceCoefficients:i,workingColorSpaceConfig:{unpackColorSpace:ti},outputColorSpaceConfig:{drawingBufferColorSpace:ti}},[ti]:{primaries:t,whitePoint:r,transfer:_t,toXYZ:zo,fromXYZ:Go,luminanceCoefficients:i,outputColorSpaceConfig:{drawingBufferColorSpace:ti}}}),e}var dt=Oc();function Vi(e){return e<.04045?e*.0773993808:Math.pow(e*.9478672986+.0521327014,2.4)}function Fr(e){return e<.0031308?e*12.92:1.055*Math.pow(e,.41666)-.055}var gr,Hc=class{static getDataURL(e,t="image/png"){if(/^data:/i.test(e.src)||typeof HTMLCanvasElement>"u")return e.src;let i;if(e instanceof HTMLCanvasElement)i=e;else{gr===void 0&&(gr=Sn("canvas")),gr.width=e.width,gr.height=e.height;let r=gr.getContext("2d");e instanceof ImageData?r.putImageData(e,0,0):r.drawImage(e,0,0,e.width,e.height),i=gr}return i.toDataURL(t)}static sRGBToLinear(e){if(typeof HTMLImageElement<"u"&&e instanceof HTMLImageElement||typeof HTMLCanvasElement<"u"&&e instanceof HTMLCanvasElement||typeof ImageBitmap<"u"&&e instanceof ImageBitmap){let t=Sn("canvas");t.width=e.width,t.height=e.height;let i=t.getContext("2d");i.drawImage(e,0,0,e.width,e.height);let r=i.getImageData(0,0,e.width,e.height),a=r.data;for(let n=0;n<a.length;n++)a[n]=Vi(a[n]/255)*255;return i.putImageData(r,0,0),t}else if(e.data){let t=e.data.slice(0);for(let i=0;i<t.length;i++)t instanceof Uint8Array||t instanceof Uint8ClampedArray?t[i]=Math.floor(Vi(t[i]/255)*255):t[i]=Vi(t[i]);return{data:t,width:e.width,height:e.height}}else return Qe("ImageUtils.sRGBToLinear(): Unsupported image type. No color space conversion applied."),e}},zc=0,Mo=class{constructor(e=null){this.isTextureSource=!0,Object.defineProperty(this,"id",{value:zc++}),this.uuid=kr(),this.data=e,this.dataReady=!0,this.version=0}getSize(e){let t=this.data;return typeof HTMLVideoElement<"u"&&t instanceof HTMLVideoElement?e.set(t.videoWidth,t.videoHeight,0):typeof VideoFrame<"u"&&t instanceof VideoFrame?e.set(t.displayWidth,t.displayHeight,0):t!==null?e.set(t.width,t.height,t.depth||0):e.set(0,0,0),e}set needsUpdate(e){e===!0&&this.version++}toJSON(e){let t=e===void 0||typeof e=="string";if(!t&&e.images[this.uuid]!==void 0)return e.images[this.uuid];let i={uuid:this.uuid,url:""},r=this.data;if(r!==null){let a;if(Array.isArray(r)){a=[];for(let n=0,s=r.length;n<s;n++)r[n].isDataTexture?a.push(On(r[n].image)):a.push(On(r[n]))}else a=On(r);i.url=a}return t||(e.images[this.uuid]=i),i}};function On(e){return typeof HTMLImageElement<"u"&&e instanceof HTMLImageElement||typeof HTMLCanvasElement<"u"&&e instanceof HTMLCanvasElement||typeof ImageBitmap<"u"&&e instanceof ImageBitmap?Hc.getDataURL(e):e.data?{data:Array.from(e.data),width:e.width,height:e.height,type:e.data.constructor.name}:(Qe("Texture: Unable to serialize Texture."),{})}var Gc=0,Hn=new F,li=class pn extends pr{constructor(t=pn.DEFAULT_IMAGE,i=pn.DEFAULT_MAPPING,r=zi,a=zi,n=zt,s=or,o=mi,l=ri,h=pn.DEFAULT_ANISOTROPY,u=qi){super(),this.isTexture=!0,Object.defineProperty(this,"id",{value:Gc++}),this.uuid=kr(),this.name="",this.source=new Mo(t),this.mipmaps=[],this.mapping=i,this.channel=0,this.wrapS=r,this.wrapT=a,this.magFilter=n,this.minFilter=s,this.anisotropy=h,this.format=o,this.internalFormat=null,this.type=l,this.offset=new _e(0,0),this.repeat=new _e(1,1),this.center=new _e(0,0),this.rotation=0,this.matrixAutoUpdate=!0,this.matrix=new et,this.generateMipmaps=!0,this.premultiplyAlpha=!1,this.flipY=!0,this.unpackAlignment=4,this.colorSpace=u,this.userData={},this.updateRanges=[],this.version=0,this.onUpdate=null,this.renderTarget=null,this.isRenderTargetTexture=!1,this.isArrayTexture=!!(t&&t.depth&&t.depth>1),this.pmremVersion=0,this.normalized=!1}get width(){return this.source.getSize(Hn).x}get height(){return this.source.getSize(Hn).y}get depth(){return this.source.getSize(Hn).z}get image(){return this.source.data}set image(t){this.source.data=t}updateMatrix(){this.matrix.setUvTransform(this.offset.x,this.offset.y,this.repeat.x,this.repeat.y,this.rotation,this.center.x,this.center.y)}addUpdateRange(t,i){this.updateRanges.push({start:t,count:i})}clearUpdateRanges(){this.updateRanges.length=0}clone(){return new this.constructor().copy(this)}copy(t){return this.name=t.name,this.source=t.source,this.mipmaps=t.mipmaps.slice(0),this.mapping=t.mapping,this.channel=t.channel,this.wrapS=t.wrapS,this.wrapT=t.wrapT,this.magFilter=t.magFilter,this.minFilter=t.minFilter,this.anisotropy=t.anisotropy,this.format=t.format,this.internalFormat=t.internalFormat,this.type=t.type,this.normalized=t.normalized,this.offset.copy(t.offset),this.repeat.copy(t.repeat),this.center.copy(t.center),this.rotation=t.rotation,this.matrixAutoUpdate=t.matrixAutoUpdate,this.matrix.copy(t.matrix),this.generateMipmaps=t.generateMipmaps,this.premultiplyAlpha=t.premultiplyAlpha,this.flipY=t.flipY,this.unpackAlignment=t.unpackAlignment,this.colorSpace=t.colorSpace,this.renderTarget=t.renderTarget,this.isRenderTargetTexture=t.isRenderTargetTexture,this.isArrayTexture=t.isArrayTexture,this.userData=JSON.parse(JSON.stringify(t.userData)),this.needsUpdate=!0,this}setValues(t){for(let i in t){let r=t[i];if(r===void 0){Qe(`Texture.setValues(): parameter '${i}' has value of undefined.`);continue}let a=this[i];if(a===void 0){Qe(`Texture.setValues(): property '${i}' does not exist.`);continue}a&&r&&a.isVector2&&r.isVector2||a&&r&&a.isVector3&&r.isVector3||a&&r&&a.isMatrix3&&r.isMatrix3?a.copy(r):this[i]=r}}toJSON(t){let i=t===void 0||typeof t=="string";if(!i&&t.textures[this.uuid]!==void 0)return t.textures[this.uuid];let r={metadata:{version:4.7,type:"Texture",generator:"Texture.toJSON"},uuid:this.uuid,name:this.name,image:this.source.toJSON(t).uuid,mapping:this.mapping,channel:this.channel,repeat:[this.repeat.x,this.repeat.y],offset:[this.offset.x,this.offset.y],center:[this.center.x,this.center.y],rotation:this.rotation,wrap:[this.wrapS,this.wrapT],format:this.format,internalFormat:this.internalFormat,type:this.type,normalized:this.normalized,colorSpace:this.colorSpace,minFilter:this.minFilter,magFilter:this.magFilter,anisotropy:this.anisotropy,flipY:this.flipY,generateMipmaps:this.generateMipmaps,premultiplyAlpha:this.premultiplyAlpha,unpackAlignment:this.unpackAlignment};return Object.keys(this.userData).length>0&&(r.userData=this.userData),i||(t.textures[this.uuid]=r),r}dispose(){this.dispatchEvent({type:"dispose"})}transformUv(t){if(this.mapping!==Kl)return t;if(t.applyMatrix3(this.matrix),t.x<0||t.x>1)switch(this.wrapS){case Ms:t.x=t.x-Math.floor(t.x);break;case zi:t.x=t.x<0?0:1;break;case xs:Math.abs(Math.floor(t.x)%2)===1?t.x=Math.ceil(t.x)-t.x:t.x=t.x-Math.floor(t.x);break}if(t.y<0||t.y>1)switch(this.wrapT){case Ms:t.y=t.y-Math.floor(t.y);break;case zi:t.y=t.y<0?0:1;break;case xs:Math.abs(Math.floor(t.y)%2)===1?t.y=Math.ceil(t.y)-t.y:t.y=t.y-Math.floor(t.y);break}return this.flipY&&(t.y=1-t.y),t}set needsUpdate(t){t===!0&&(this.version++,this.source.needsUpdate=!0)}set needsPMREMUpdate(t){t===!0&&this.pmremVersion++}};li.DEFAULT_IMAGE=null;li.DEFAULT_MAPPING=Kl;li.DEFAULT_ANISOTROPY=1;var sh=class{constructor(t=0,i=0,r=0,a=1){this.x=t,this.y=i,this.z=r,this.w=a}get width(){return this.z}set width(t){this.z=t}get height(){return this.w}set height(t){this.w=t}set(t,i,r,a){return this.x=t,this.y=i,this.z=r,this.w=a,this}setScalar(t){return this.x=t,this.y=t,this.z=t,this.w=t,this}setX(t){return this.x=t,this}setY(t){return this.y=t,this}setZ(t){return this.z=t,this}setW(t){return this.w=t,this}setComponent(t,i){switch(t){case 0:this.x=i;break;case 1:this.y=i;break;case 2:this.z=i;break;case 3:this.w=i;break;default:throw new Error("THREE.Vector4: index is out of range: "+t)}return this}getComponent(t){switch(t){case 0:return this.x;case 1:return this.y;case 2:return this.z;case 3:return this.w;default:throw new Error("THREE.Vector4: index is out of range: "+t)}}clone(){return new this.constructor(this.x,this.y,this.z,this.w)}copy(t){return this.x=t.x,this.y=t.y,this.z=t.z,this.w=t.w!==void 0?t.w:1,this}add(t){return this.x+=t.x,this.y+=t.y,this.z+=t.z,this.w+=t.w,this}addScalar(t){return this.x+=t,this.y+=t,this.z+=t,this.w+=t,this}addVectors(t,i){return this.x=t.x+i.x,this.y=t.y+i.y,this.z=t.z+i.z,this.w=t.w+i.w,this}addScaledVector(t,i){return this.x+=t.x*i,this.y+=t.y*i,this.z+=t.z*i,this.w+=t.w*i,this}sub(t){return this.x-=t.x,this.y-=t.y,this.z-=t.z,this.w-=t.w,this}subScalar(t){return this.x-=t,this.y-=t,this.z-=t,this.w-=t,this}subVectors(t,i){return this.x=t.x-i.x,this.y=t.y-i.y,this.z=t.z-i.z,this.w=t.w-i.w,this}multiply(t){return this.x*=t.x,this.y*=t.y,this.z*=t.z,this.w*=t.w,this}multiplyScalar(t){return this.x*=t,this.y*=t,this.z*=t,this.w*=t,this}applyMatrix4(t){let i=this.x,r=this.y,a=this.z,n=this.w,s=t.elements;return this.x=s[0]*i+s[4]*r+s[8]*a+s[12]*n,this.y=s[1]*i+s[5]*r+s[9]*a+s[13]*n,this.z=s[2]*i+s[6]*r+s[10]*a+s[14]*n,this.w=s[3]*i+s[7]*r+s[11]*a+s[15]*n,this}divide(t){return this.x/=t.x,this.y/=t.y,this.z/=t.z,this.w/=t.w,this}divideScalar(t){return this.multiplyScalar(1/t)}setAxisAngleFromQuaternion(t){this.w=2*Math.acos(t.w);let i=Math.sqrt(1-t.w*t.w);return i<1e-4?(this.x=1,this.y=0,this.z=0):(this.x=t.x/i,this.y=t.y/i,this.z=t.z/i),this}setAxisAngleFromRotationMatrix(t){let i,r,a,n,s=t.elements,o=s[0],l=s[4],h=s[8],u=s[1],p=s[5],c=s[9],A=s[2],_=s[6],M=s[10];if(Math.abs(l-u)<.01&&Math.abs(h-A)<.01&&Math.abs(c-_)<.01){if(Math.abs(l+u)<.1&&Math.abs(h+A)<.1&&Math.abs(c+_)<.1&&Math.abs(o+p+M-3)<.1)return this.set(1,0,0,0),this;i=Math.PI;let d=(o+1)/2,w=(p+1)/2,b=(M+1)/2,x=(l+u)/4,E=(h+A)/4,T=(c+_)/4;return d>w&&d>b?d<.01?(r=0,a=.707106781,n=.707106781):(r=Math.sqrt(d),a=x/r,n=E/r):w>b?w<.01?(r=.707106781,a=0,n=.707106781):(a=Math.sqrt(w),r=x/a,n=T/a):b<.01?(r=.707106781,a=.707106781,n=0):(n=Math.sqrt(b),r=E/n,a=T/n),this.set(r,a,n,i),this}let f=Math.sqrt((_-c)*(_-c)+(h-A)*(h-A)+(u-l)*(u-l));return Math.abs(f)<.001&&(f=1),this.x=(_-c)/f,this.y=(h-A)/f,this.z=(u-l)/f,this.w=Math.acos((o+p+M-1)/2),this}setFromMatrixPosition(t){let i=t.elements;return this.x=i[12],this.y=i[13],this.z=i[14],this.w=i[15],this}min(t){return this.x=Math.min(this.x,t.x),this.y=Math.min(this.y,t.y),this.z=Math.min(this.z,t.z),this.w=Math.min(this.w,t.w),this}max(t){return this.x=Math.max(this.x,t.x),this.y=Math.max(this.y,t.y),this.z=Math.max(this.z,t.z),this.w=Math.max(this.w,t.w),this}clamp(t,i){return this.x=nt(this.x,t.x,i.x),this.y=nt(this.y,t.y,i.y),this.z=nt(this.z,t.z,i.z),this.w=nt(this.w,t.w,i.w),this}clampScalar(t,i){return this.x=nt(this.x,t,i),this.y=nt(this.y,t,i),this.z=nt(this.z,t,i),this.w=nt(this.w,t,i),this}clampLength(t,i){let r=this.length();return this.divideScalar(r||1).multiplyScalar(nt(r,t,i))}floor(){return this.x=Math.floor(this.x),this.y=Math.floor(this.y),this.z=Math.floor(this.z),this.w=Math.floor(this.w),this}ceil(){return this.x=Math.ceil(this.x),this.y=Math.ceil(this.y),this.z=Math.ceil(this.z),this.w=Math.ceil(this.w),this}round(){return this.x=Math.round(this.x),this.y=Math.round(this.y),this.z=Math.round(this.z),this.w=Math.round(this.w),this}roundToZero(){return this.x=Math.trunc(this.x),this.y=Math.trunc(this.y),this.z=Math.trunc(this.z),this.w=Math.trunc(this.w),this}negate(){return this.x=-this.x,this.y=-this.y,this.z=-this.z,this.w=-this.w,this}dot(t){return this.x*t.x+this.y*t.y+this.z*t.z+this.w*t.w}lengthSq(){return this.x*this.x+this.y*this.y+this.z*this.z+this.w*this.w}length(){return Math.sqrt(this.x*this.x+this.y*this.y+this.z*this.z+this.w*this.w)}manhattanLength(){return Math.abs(this.x)+Math.abs(this.y)+Math.abs(this.z)+Math.abs(this.w)}normalize(){return this.divideScalar(this.length()||1)}setLength(t){return this.normalize().multiplyScalar(t)}lerp(t,i){return this.x+=(t.x-this.x)*i,this.y+=(t.y-this.y)*i,this.z+=(t.z-this.z)*i,this.w+=(t.w-this.w)*i,this}lerpVectors(t,i,r){return this.x=t.x+(i.x-t.x)*r,this.y=t.y+(i.y-t.y)*r,this.z=t.z+(i.z-t.z)*r,this.w=t.w+(i.w-t.w)*r,this}equals(t){return t.x===this.x&&t.y===this.y&&t.z===this.z&&t.w===this.w}fromArray(t,i=0){return this.x=t[i],this.y=t[i+1],this.z=t[i+2],this.w=t[i+3],this}toArray(t=[],i=0){return t[i]=this.x,t[i+1]=this.y,t[i+2]=this.z,t[i+3]=this.w,t}fromBufferAttribute(t,i){return this.x=t.getX(i),this.y=t.getY(i),this.z=t.getZ(i),this.w=t.getW(i),this}random(){return this.x=Math.random(),this.y=Math.random(),this.z=Math.random(),this.w=Math.random(),this}*[Symbol.iterator](){yield this.x,yield this.y,yield this.z,yield this.w}};sh.prototype.isVector4=!0;var Dt=sh,Vc=class extends pr{constructor(e=1,t=1,i={}){super(),i=Object.assign({generateMipmaps:!1,internalFormat:null,minFilter:zt,depthBuffer:!0,stencilBuffer:!1,resolveColorBuffer:!0,resolveDepthBuffer:!0,resolveStencilBuffer:!0,storeMultisampledColorBuffer:!0,storeMultisampledDepthBuffer:!0,storeMultisampledStencilBuffer:!0,depthTexture:null,samples:0,count:1,depth:1,multiview:!1,useArrayDepthTexture:!1},i),this.isRenderTarget=!0,this.width=e,this.height=t,this.depth=i.depth,this.scissor=new Dt(0,0,e,t),this.scissorTest=!1,this.viewport=new Dt(0,0,e,t),this.textures=[];let r={width:e,height:t,depth:i.depth},a=new li(r),n=i.count;for(let s=0;s<n;s++)this.textures[s]=a.clone(),this.textures[s].isRenderTargetTexture=!0,this.textures[s].renderTarget=this;this._setTextureOptions(i),this.depthBuffer=i.depthBuffer,this.stencilBuffer=i.stencilBuffer,this.resolveColorBuffer=i.resolveColorBuffer,this.resolveDepthBuffer=i.resolveDepthBuffer,this.resolveStencilBuffer=i.resolveStencilBuffer,this.storeMultisampledColorBuffer=i.storeMultisampledColorBuffer,this.storeMultisampledDepthBuffer=i.storeMultisampledDepthBuffer,this.storeMultisampledStencilBuffer=i.storeMultisampledStencilBuffer,this._depthTexture=null,this.depthTexture=i.depthTexture,this.samples=i.samples,this.multiview=i.multiview,this.useArrayDepthTexture=i.useArrayDepthTexture}_setTextureOptions(e={}){let t={minFilter:zt,generateMipmaps:!1,flipY:!1,internalFormat:null};e.mapping!==void 0&&(t.mapping=e.mapping),e.wrapS!==void 0&&(t.wrapS=e.wrapS),e.wrapT!==void 0&&(t.wrapT=e.wrapT),e.wrapR!==void 0&&(t.wrapR=e.wrapR),e.magFilter!==void 0&&(t.magFilter=e.magFilter),e.minFilter!==void 0&&(t.minFilter=e.minFilter),e.format!==void 0&&(t.format=e.format),e.type!==void 0&&(t.type=e.type),e.anisotropy!==void 0&&(t.anisotropy=e.anisotropy),e.colorSpace!==void 0&&(t.colorSpace=e.colorSpace),e.flipY!==void 0&&(t.flipY=e.flipY),e.generateMipmaps!==void 0&&(t.generateMipmaps=e.generateMipmaps),e.internalFormat!==void 0&&(t.internalFormat=e.internalFormat);for(let i=0;i<this.textures.length;i++)this.textures[i].setValues(t)}get texture(){return this.textures[0]}set texture(e){this.textures[0]=e}set depthTexture(e){this._depthTexture!==null&&this._depthTexture.renderTarget===this&&(this._depthTexture.renderTarget=null),e!==null&&e.renderTarget===null&&(e.renderTarget=this),this._depthTexture=e}get depthTexture(){return this._depthTexture}setSize(e,t,i=1){if(this.width!==e||this.height!==t||this.depth!==i){this.width=e,this.height=t,this.depth=i;for(let r=0,a=this.textures.length;r<a;r++)this.textures[r].image.width=e,this.textures[r].image.height=t,this.textures[r].image.depth=i,this.textures[r].isData3DTexture!==!0&&(this.textures[r].isArrayTexture=this.textures[r].image.depth>1);this.dispose()}this.viewport.set(0,0,e,t),this.scissor.set(0,0,e,t)}clone(){return new this.constructor().copy(this)}copy(e){this.width=e.width,this.height=e.height,this.depth=e.depth,this.scissor.copy(e.scissor),this.scissorTest=e.scissorTest,this.viewport.copy(e.viewport),this.textures.length=0;for(let t=0,i=e.textures.length;t<i;t++){this.textures[t]=e.textures[t].clone(),this.textures[t].isRenderTargetTexture=!0,this.textures[t].renderTarget=this;let r=Object.assign({},e.textures[t].image);this.textures[t].source=new Mo(r)}if(this.depthBuffer=e.depthBuffer,this.stencilBuffer=e.stencilBuffer,this.resolveColorBuffer=e.resolveColorBuffer,this.resolveDepthBuffer=e.resolveDepthBuffer,this.resolveStencilBuffer=e.resolveStencilBuffer,this.storeMultisampledColorBuffer=e.storeMultisampledColorBuffer,this.storeMultisampledDepthBuffer=e.storeMultisampledDepthBuffer,this.storeMultisampledStencilBuffer=e.storeMultisampledStencilBuffer,e.depthTexture!==null)if(e.depthTexture.renderTarget===e){let t=e.depthTexture.clone();t.renderTarget=null,this.depthTexture=t}else this.depthTexture=e.depthTexture;return this.samples=e.samples,this.multiview=e.multiview,this.useArrayDepthTexture=e.useArrayDepthTexture,this}dispose(){this.dispatchEvent({type:"dispose"})}},vi=class extends Vc{constructor(e=1,t=1,i={}){super(e,t,i),this.isWebGLRenderTarget=!0}},oh=class extends li{constructor(e=null,t=1,i=1,r=1){super(null),this.isDataArrayTexture=!0,this.image={data:e,width:t,height:i,depth:r},this.magFilter=Ft,this.minFilter=Ft,this.wrapR=zi,this.generateMipmaps=!1,this.flipY=!1,this.unpackAlignment=1,this.layerUpdates=new Set}copy(e){return super.copy(e),this.wrapR=e.wrapR,this}addLayerUpdate(e){this.layerUpdates.add(e)}clearLayerUpdates(){this.layerUpdates.clear()}},kc=class extends li{constructor(e=null,t=1,i=1,r=1){super(null),this.isData3DTexture=!0,this.image={data:e,width:t,height:i,depth:r},this.magFilter=Ft,this.minFilter=Ft,this.wrapR=zi,this.generateMipmaps=!1,this.flipY=!1,this.unpackAlignment=1}copy(e){return super.copy(e),this.wrapR=e.wrapR,this}},lh=class hh{constructor(t,i,r,a,n,s,o,l,h,u,p,c,A,_,M,f){this.elements=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1],t!==void 0&&this.set(t,i,r,a,n,s,o,l,h,u,p,c,A,_,M,f)}set(t,i,r,a,n,s,o,l,h,u,p,c,A,_,M,f){let d=this.elements;return d[0]=t,d[4]=i,d[8]=r,d[12]=a,d[1]=n,d[5]=s,d[9]=o,d[13]=l,d[2]=h,d[6]=u,d[10]=p,d[14]=c,d[3]=A,d[7]=_,d[11]=M,d[15]=f,this}identity(){return this.set(1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1),this}clone(){return new hh().fromArray(this.elements)}copy(t){let i=this.elements,r=t.elements;return i[0]=r[0],i[1]=r[1],i[2]=r[2],i[3]=r[3],i[4]=r[4],i[5]=r[5],i[6]=r[6],i[7]=r[7],i[8]=r[8],i[9]=r[9],i[10]=r[10],i[11]=r[11],i[12]=r[12],i[13]=r[13],i[14]=r[14],i[15]=r[15],this}copyPosition(t){let i=this.elements,r=t.elements;return i[12]=r[12],i[13]=r[13],i[14]=r[14],this}setFromMatrix3(t){let i=t.elements;return this.set(i[0],i[3],i[6],0,i[1],i[4],i[7],0,i[2],i[5],i[8],0,0,0,0,1),this}extractBasis(t,i,r){return this.determinantAffine()===0?(t.set(1,0,0),i.set(0,1,0),r.set(0,0,1),this):(t.setFromMatrixColumn(this,0),i.setFromMatrixColumn(this,1),r.setFromMatrixColumn(this,2),this)}makeBasis(t,i,r){return this.set(t.x,i.x,r.x,0,t.y,i.y,r.y,0,t.z,i.z,r.z,0,0,0,0,1),this}extractRotation(t){if(t.determinantAffine()===0)return this.identity();let i=this.elements,r=t.elements,a=1/vr.setFromMatrixColumn(t,0).length(),n=1/vr.setFromMatrixColumn(t,1).length(),s=1/vr.setFromMatrixColumn(t,2).length();return i[0]=r[0]*a,i[1]=r[1]*a,i[2]=r[2]*a,i[3]=0,i[4]=r[4]*n,i[5]=r[5]*n,i[6]=r[6]*n,i[7]=0,i[8]=r[8]*s,i[9]=r[9]*s,i[10]=r[10]*s,i[11]=0,i[12]=0,i[13]=0,i[14]=0,i[15]=1,this}makeRotationFromEuler(t){let i=this.elements,r=t.x,a=t.y,n=t.z,s=Math.cos(r),o=Math.sin(r),l=Math.cos(a),h=Math.sin(a),u=Math.cos(n),p=Math.sin(n);if(t.order==="XYZ"){let c=s*u,A=s*p,_=o*u,M=o*p;i[0]=l*u,i[4]=-l*p,i[8]=h,i[1]=A+_*h,i[5]=c-M*h,i[9]=-o*l,i[2]=M-c*h,i[6]=_+A*h,i[10]=s*l}else if(t.order==="YXZ"){let c=l*u,A=l*p,_=h*u,M=h*p;i[0]=c+M*o,i[4]=_*o-A,i[8]=s*h,i[1]=s*p,i[5]=s*u,i[9]=-o,i[2]=A*o-_,i[6]=M+c*o,i[10]=s*l}else if(t.order==="ZXY"){let c=l*u,A=l*p,_=h*u,M=h*p;i[0]=c-M*o,i[4]=-s*p,i[8]=_+A*o,i[1]=A+_*o,i[5]=s*u,i[9]=M-c*o,i[2]=-s*h,i[6]=o,i[10]=s*l}else if(t.order==="ZYX"){let c=s*u,A=s*p,_=o*u,M=o*p;i[0]=l*u,i[4]=_*h-A,i[8]=c*h+M,i[1]=l*p,i[5]=M*h+c,i[9]=A*h-_,i[2]=-h,i[6]=o*l,i[10]=s*l}else if(t.order==="YZX"){let c=s*l,A=s*h,_=o*l,M=o*h;i[0]=l*u,i[4]=M-c*p,i[8]=_*p+A,i[1]=p,i[5]=s*u,i[9]=-o*u,i[2]=-h*u,i[6]=A*p+_,i[10]=c-M*p}else if(t.order==="XZY"){let c=s*l,A=s*h,_=o*l,M=o*h;i[0]=l*u,i[4]=-p,i[8]=h*u,i[1]=c*p+M,i[5]=s*u,i[9]=A*p-_,i[2]=_*p-A,i[6]=o*u,i[10]=M*p+c}return i[3]=0,i[7]=0,i[11]=0,i[12]=0,i[13]=0,i[14]=0,i[15]=1,this}makeRotationFromQuaternion(t){return this.compose(Wc,t,Qc)}lookAt(t,i,r){let a=this.elements;return $t.subVectors(t,i),$t.lengthSq()===0&&($t.z=1),$t.normalize(),Qi.crossVectors(r,$t),Qi.lengthSq()===0&&(Math.abs(r.z)===1?$t.x+=1e-4:$t.z+=1e-4,$t.normalize(),Qi.crossVectors(r,$t)),Qi.normalize(),Ia.crossVectors($t,Qi),a[0]=Qi.x,a[4]=Ia.x,a[8]=$t.x,a[1]=Qi.y,a[5]=Ia.y,a[9]=$t.y,a[2]=Qi.z,a[6]=Ia.z,a[10]=$t.z,this}multiply(t){return this.multiplyMatrices(this,t)}premultiply(t){return this.multiplyMatrices(t,this)}multiplyMatrices(t,i){let r=t.elements,a=i.elements,n=this.elements,s=r[0],o=r[4],l=r[8],h=r[12],u=r[1],p=r[5],c=r[9],A=r[13],_=r[2],M=r[6],f=r[10],d=r[14],w=r[3],b=r[7],x=r[11],E=r[15],T=a[0],C=a[4],m=a[8],S=a[12],H=a[1],I=a[5],L=a[9],Q=a[13],D=a[2],O=a[6],q=a[10],k=a[14],de=a[3],X=a[7],K=a[11],re=a[15];return n[0]=s*T+o*H+l*D+h*de,n[4]=s*C+o*I+l*O+h*X,n[8]=s*m+o*L+l*q+h*K,n[12]=s*S+o*Q+l*k+h*re,n[1]=u*T+p*H+c*D+A*de,n[5]=u*C+p*I+c*O+A*X,n[9]=u*m+p*L+c*q+A*K,n[13]=u*S+p*Q+c*k+A*re,n[2]=_*T+M*H+f*D+d*de,n[6]=_*C+M*I+f*O+d*X,n[10]=_*m+M*L+f*q+d*K,n[14]=_*S+M*Q+f*k+d*re,n[3]=w*T+b*H+x*D+E*de,n[7]=w*C+b*I+x*O+E*X,n[11]=w*m+b*L+x*q+E*K,n[15]=w*S+b*Q+x*k+E*re,this}multiplyScalar(t){let i=this.elements;return i[0]*=t,i[4]*=t,i[8]*=t,i[12]*=t,i[1]*=t,i[5]*=t,i[9]*=t,i[13]*=t,i[2]*=t,i[6]*=t,i[10]*=t,i[14]*=t,i[3]*=t,i[7]*=t,i[11]*=t,i[15]*=t,this}determinant(){let t=this.elements,i=t[0],r=t[4],a=t[8],n=t[12],s=t[1],o=t[5],l=t[9],h=t[13],u=t[2],p=t[6],c=t[10],A=t[14],_=t[3],M=t[7],f=t[11],d=t[15],w=l*A-h*c,b=o*A-h*p,x=o*c-l*p,E=s*A-h*u,T=s*c-l*u,C=s*p-o*u;return i*(M*w-f*b+d*x)-r*(_*w-f*E+d*T)+a*(_*b-M*E+d*C)-n*(_*x-M*T+f*C)}determinantAffine(){let t=this.elements,i=t[0],r=t[4],a=t[8],n=t[1],s=t[5],o=t[9],l=t[2],h=t[6],u=t[10];return i*(s*u-o*h)-r*(n*u-o*l)+a*(n*h-s*l)}transpose(){let t=this.elements,i;return i=t[1],t[1]=t[4],t[4]=i,i=t[2],t[2]=t[8],t[8]=i,i=t[6],t[6]=t[9],t[9]=i,i=t[3],t[3]=t[12],t[12]=i,i=t[7],t[7]=t[13],t[13]=i,i=t[11],t[11]=t[14],t[14]=i,this}setPosition(t,i,r){let a=this.elements;return t.isVector3?(a[12]=t.x,a[13]=t.y,a[14]=t.z):(a[12]=t,a[13]=i,a[14]=r),this}invert(){let t=this.elements,i=t[0],r=t[1],a=t[2],n=t[3],s=t[4],o=t[5],l=t[6],h=t[7],u=t[8],p=t[9],c=t[10],A=t[11],_=t[12],M=t[13],f=t[14],d=t[15],w=i*o-r*s,b=i*l-a*s,x=i*h-n*s,E=r*l-a*o,T=r*h-n*o,C=a*h-n*l,m=u*M-p*_,S=u*f-c*_,H=u*d-A*_,I=p*f-c*M,L=p*d-A*M,Q=c*d-A*f,D=w*Q-b*L+x*I+E*H-T*S+C*m;if(D===0)return this.set(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0);let O=1/D;return t[0]=(o*Q-l*L+h*I)*O,t[1]=(a*L-r*Q-n*I)*O,t[2]=(M*C-f*T+d*E)*O,t[3]=(c*T-p*C-A*E)*O,t[4]=(l*H-s*Q-h*S)*O,t[5]=(i*Q-a*H+n*S)*O,t[6]=(f*x-_*C-d*b)*O,t[7]=(u*C-c*x+A*b)*O,t[8]=(s*L-o*H+h*m)*O,t[9]=(r*H-i*L-n*m)*O,t[10]=(_*T-M*x+d*w)*O,t[11]=(p*x-u*T-A*w)*O,t[12]=(o*S-s*I-l*m)*O,t[13]=(i*I-r*S+a*m)*O,t[14]=(M*b-_*E-f*w)*O,t[15]=(u*E-p*b+c*w)*O,this}scale(t){let i=this.elements,r=t.x,a=t.y,n=t.z;return i[0]*=r,i[4]*=a,i[8]*=n,i[1]*=r,i[5]*=a,i[9]*=n,i[2]*=r,i[6]*=a,i[10]*=n,i[3]*=r,i[7]*=a,i[11]*=n,this}getMaxScaleOnAxis(){let t=this.elements,i=t[0]*t[0]+t[1]*t[1]+t[2]*t[2],r=t[4]*t[4]+t[5]*t[5]+t[6]*t[6],a=t[8]*t[8]+t[9]*t[9]+t[10]*t[10];return Math.sqrt(Math.max(i,r,a))}makeTranslation(t,i,r){return t.isVector3?this.set(1,0,0,t.x,0,1,0,t.y,0,0,1,t.z,0,0,0,1):this.set(1,0,0,t,0,1,0,i,0,0,1,r,0,0,0,1),this}makeRotationX(t){let i=Math.cos(t),r=Math.sin(t);return this.set(1,0,0,0,0,i,-r,0,0,r,i,0,0,0,0,1),this}makeRotationY(t){let i=Math.cos(t),r=Math.sin(t);return this.set(i,0,r,0,0,1,0,0,-r,0,i,0,0,0,0,1),this}makeRotationZ(t){let i=Math.cos(t),r=Math.sin(t);return this.set(i,-r,0,0,r,i,0,0,0,0,1,0,0,0,0,1),this}makeRotationAxis(t,i){let r=Math.cos(i),a=Math.sin(i),n=1-r,s=t.x,o=t.y,l=t.z,h=n*s,u=n*o;return this.set(h*s+r,h*o-a*l,h*l+a*o,0,h*o+a*l,u*o+r,u*l-a*s,0,h*l-a*o,u*l+a*s,n*l*l+r,0,0,0,0,1),this}makeScale(t,i,r){return this.set(t,0,0,0,0,i,0,0,0,0,r,0,0,0,0,1),this}makeShear(t,i,r,a,n,s){return this.set(1,r,n,0,t,1,s,0,i,a,1,0,0,0,0,1),this}compose(t,i,r){let a=this.elements,n=i._x,s=i._y,o=i._z,l=i._w,h=n+n,u=s+s,p=o+o,c=n*h,A=n*u,_=n*p,M=s*u,f=s*p,d=o*p,w=l*h,b=l*u,x=l*p,E=r.x,T=r.y,C=r.z;return a[0]=(1-(M+d))*E,a[1]=(A+x)*E,a[2]=(_-b)*E,a[3]=0,a[4]=(A-x)*T,a[5]=(1-(c+d))*T,a[6]=(f+w)*T,a[7]=0,a[8]=(_+b)*C,a[9]=(f-w)*C,a[10]=(1-(c+M))*C,a[11]=0,a[12]=t.x,a[13]=t.y,a[14]=t.z,a[15]=1,this}decompose(t,i,r){let a=this.elements;t.x=a[12],t.y=a[13],t.z=a[14];let n=this.determinantAffine();if(n===0)return r.set(1,1,1),i.identity(),this;let s=vr.set(a[0],a[1],a[2]).length(),o=vr.set(a[4],a[5],a[6]).length(),l=vr.set(a[8],a[9],a[10]).length();n<0&&(s=-s),ui.copy(this);let h=1/s,u=1/o,p=1/l;return ui.elements[0]*=h,ui.elements[1]*=h,ui.elements[2]*=h,ui.elements[4]*=u,ui.elements[5]*=u,ui.elements[6]*=u,ui.elements[8]*=p,ui.elements[9]*=p,ui.elements[10]*=p,i.setFromRotationMatrix(ui),r.x=s,r.y=o,r.z=l,this}makePerspective(t,i,r,a,n,s,o=wi,l=!1){let h=this.elements,u=2*n/(i-t),p=2*n/(r-a),c=(i+t)/(i-t),A=(r+a)/(r-a),_,M;if(l)_=n/(s-n),M=s*n/(s-n);else if(o===wi)_=-(s+n)/(s-n),M=-2*s*n/(s-n);else if(o===ga)_=-s/(s-n),M=-s*n/(s-n);else throw new Error("THREE.Matrix4.makePerspective(): Invalid coordinate system: "+o);return h[0]=u,h[4]=0,h[8]=c,h[12]=0,h[1]=0,h[5]=p,h[9]=A,h[13]=0,h[2]=0,h[6]=0,h[10]=_,h[14]=M,h[3]=0,h[7]=0,h[11]=-1,h[15]=0,this}makeOrthographic(t,i,r,a,n,s,o=wi,l=!1){let h=this.elements,u=2/(i-t),p=2/(r-a),c=-(i+t)/(i-t),A=-(r+a)/(r-a),_,M;if(l)_=1/(s-n),M=s/(s-n);else if(o===wi)_=-2/(s-n),M=-(s+n)/(s-n);else if(o===ga)_=-1/(s-n),M=-n/(s-n);else throw new Error("THREE.Matrix4.makeOrthographic(): Invalid coordinate system: "+o);return h[0]=u,h[4]=0,h[8]=0,h[12]=c,h[1]=0,h[5]=p,h[9]=0,h[13]=A,h[2]=0,h[6]=0,h[10]=_,h[14]=M,h[3]=0,h[7]=0,h[11]=0,h[15]=1,this}equals(t){let i=this.elements,r=t.elements;for(let a=0;a<16;a++)if(i[a]!==r[a])return!1;return!0}fromArray(t,i=0){for(let r=0;r<16;r++)this.elements[r]=t[r+i];return this}toArray(t=[],i=0){let r=this.elements;return t[i]=r[0],t[i+1]=r[1],t[i+2]=r[2],t[i+3]=r[3],t[i+4]=r[4],t[i+5]=r[5],t[i+6]=r[6],t[i+7]=r[7],t[i+8]=r[8],t[i+9]=r[9],t[i+10]=r[10],t[i+11]=r[11],t[i+12]=r[12],t[i+13]=r[13],t[i+14]=r[14],t[i+15]=r[15],t}};lh.prototype.isMatrix4=!0;var xt=lh,vr=new F,ui=new xt,Wc=new F(0,0,0),Qc=new F(1,1,1),Qi=new F,Ia=new F,$t=new F,Vo=new xt,ko=new Ti,zr=class ch{constructor(t=0,i=0,r=0,a=ch.DEFAULT_ORDER){this.isEuler=!0,this._x=t,this._y=i,this._z=r,this._order=a}get x(){return this._x}set x(t){this._x=t,this._onChangeCallback()}get y(){return this._y}set y(t){this._y=t,this._onChangeCallback()}get z(){return this._z}set z(t){this._z=t,this._onChangeCallback()}get order(){return this._order}set order(t){this._order=t,this._onChangeCallback()}set(t,i,r,a=this._order){return this._x=t,this._y=i,this._z=r,this._order=a,this._onChangeCallback(),this}clone(){return new this.constructor(this._x,this._y,this._z,this._order)}copy(t){return this._x=t._x,this._y=t._y,this._z=t._z,this._order=t._order,this._onChangeCallback(),this}setFromRotationMatrix(t,i=this._order,r=!0){let a=t.elements,n=a[0],s=a[4],o=a[8],l=a[1],h=a[5],u=a[9],p=a[2],c=a[6],A=a[10];switch(i){case"XYZ":this._y=Math.asin(nt(o,-1,1)),Math.abs(o)<.9999999?(this._x=Math.atan2(-u,A),this._z=Math.atan2(-s,n)):(this._x=Math.atan2(c,h),this._z=0);break;case"YXZ":this._x=Math.asin(-nt(u,-1,1)),Math.abs(u)<.9999999?(this._y=Math.atan2(o,A),this._z=Math.atan2(l,h)):(this._y=Math.atan2(-p,n),this._z=0);break;case"ZXY":this._x=Math.asin(nt(c,-1,1)),Math.abs(c)<.9999999?(this._y=Math.atan2(-p,A),this._z=Math.atan2(-s,h)):(this._y=0,this._z=Math.atan2(l,n));break;case"ZYX":this._y=Math.asin(-nt(p,-1,1)),Math.abs(p)<.9999999?(this._x=Math.atan2(c,A),this._z=Math.atan2(l,n)):(this._x=0,this._z=Math.atan2(-s,h));break;case"YZX":this._z=Math.asin(nt(l,-1,1)),Math.abs(l)<.9999999?(this._x=Math.atan2(-u,h),this._y=Math.atan2(-p,n)):(this._x=0,this._y=Math.atan2(o,A));break;case"XZY":this._z=Math.asin(-nt(s,-1,1)),Math.abs(s)<.9999999?(this._x=Math.atan2(c,h),this._y=Math.atan2(o,n)):(this._x=Math.atan2(-u,A),this._y=0);break;default:Qe("Euler: .setFromRotationMatrix() encountered an unknown order: "+i)}return this._order=i,r===!0&&this._onChangeCallback(),this}setFromQuaternion(t,i,r){return Vo.makeRotationFromQuaternion(t),this.setFromRotationMatrix(Vo,i,r)}setFromVector3(t,i=this._order){return this.set(t.x,t.y,t.z,i)}reorder(t){return ko.setFromEuler(this),this.setFromQuaternion(ko,t)}equals(t){return t._x===this._x&&t._y===this._y&&t._z===this._z&&t._order===this._order}fromArray(t){return this._x=t[0],this._y=t[1],this._z=t[2],t[3]!==void 0&&(this._order=t[3]),this._onChangeCallback(),this}toArray(t=[],i=0){return t[i]=this._x,t[i+1]=this._y,t[i+2]=this._z,t[i+3]=this._order,t}_onChange(t){return this._onChangeCallback=t,this}_onChangeCallback(){}*[Symbol.iterator](){yield this._x,yield this._y,yield this._z,yield this._order}};zr.DEFAULT_ORDER="XYZ";var uh=class{constructor(){this.mask=1}set(e){this.mask=(1<<e|0)>>>0}enable(e){this.mask|=1<<e|0}enableAll(){this.mask=-1}toggle(e){this.mask^=1<<e|0}disable(e){this.mask&=~(1<<e|0)}disableAll(){this.mask=0}test(e){return(this.mask&e.mask)!==0}isEnabled(e){return(this.mask&(1<<e|0))!==0}},Xc=0,Wo=new F,_r=new Ti,Ni=new xt,La=new F,Yr=new F,jc=new F,Yc=new Ti,Qo=new F(1,0,0),Xo=new F(0,1,0),jo=new F(0,0,1),Yo={type:"added"},Kc={type:"removed"},Mr={type:"childadded",child:null},zn={type:"childremoved",child:null},oi=class An extends pr{constructor(){super(),this.isObject3D=!0,Object.defineProperty(this,"id",{value:Xc++}),this.uuid=kr(),this.name="",this.type="Object3D",this.parent=null,this.children=[],this.up=An.DEFAULT_UP.clone();let t=new F,i=new zr,r=new Ti,a=new F(1,1,1);function n(){r.setFromEuler(i,!1)}function s(){i.setFromQuaternion(r,void 0,!1)}i._onChange(n),r._onChange(s),Object.defineProperties(this,{position:{configurable:!0,enumerable:!0,value:t},rotation:{configurable:!0,enumerable:!0,value:i},quaternion:{configurable:!0,enumerable:!0,value:r},scale:{configurable:!0,enumerable:!0,value:a},modelViewMatrix:{value:new xt},normalMatrix:{value:new et}}),this.matrix=new xt,this.matrixWorld=new xt,this.matrixAutoUpdate=An.DEFAULT_MATRIX_AUTO_UPDATE,this.matrixWorldAutoUpdate=An.DEFAULT_MATRIX_WORLD_AUTO_UPDATE,this.matrixWorldNeedsUpdate=!1,this.layers=new uh,this.visible=!0,this.castShadow=!1,this.receiveShadow=!1,this.frustumCulled=!0,this.renderOrder=0,this.animations=[],this.customDepthMaterial=void 0,this.customDistanceMaterial=void 0,this.static=!1,this.userData={},this.pivot=null}onBeforeShadow(){}onAfterShadow(){}onBeforeRender(){}onAfterRender(){}applyMatrix4(t){this.matrixAutoUpdate&&this.updateMatrix(),this.matrix.premultiply(t),this.matrix.decompose(this.position,this.quaternion,this.scale)}applyQuaternion(t){return this.quaternion.premultiply(t),this}setRotationFromAxisAngle(t,i){this.quaternion.setFromAxisAngle(t,i)}setRotationFromEuler(t){this.quaternion.setFromEuler(t,!0)}setRotationFromMatrix(t){this.quaternion.setFromRotationMatrix(t)}setRotationFromQuaternion(t){this.quaternion.copy(t)}rotateOnAxis(t,i){return _r.setFromAxisAngle(t,i),this.quaternion.multiply(_r),this}rotateOnWorldAxis(t,i){return _r.setFromAxisAngle(t,i),this.quaternion.premultiply(_r),this}rotateX(t){return this.rotateOnAxis(Qo,t)}rotateY(t){return this.rotateOnAxis(Xo,t)}rotateZ(t){return this.rotateOnAxis(jo,t)}translateOnAxis(t,i){return Wo.copy(t).applyQuaternion(this.quaternion),this.position.add(Wo.multiplyScalar(i)),this}translateX(t){return this.translateOnAxis(Qo,t)}translateY(t){return this.translateOnAxis(Xo,t)}translateZ(t){return this.translateOnAxis(jo,t)}localToWorld(t){return this.updateWorldMatrix(!0,!1),t.applyMatrix4(this.matrixWorld)}worldToLocal(t){return this.updateWorldMatrix(!0,!1),t.applyMatrix4(Ni.copy(this.matrixWorld).invert())}lookAt(t,i,r){t.isVector3?La.copy(t):La.set(t,i,r);let a=this.parent;this.updateWorldMatrix(!0,!1),Yr.setFromMatrixPosition(this.matrixWorld),this.isCamera||this.isLight?Ni.lookAt(Yr,La,this.up):Ni.lookAt(La,Yr,this.up),this.quaternion.setFromRotationMatrix(Ni),a&&(Ni.extractRotation(a.matrixWorld),_r.setFromRotationMatrix(Ni),this.quaternion.premultiply(_r.invert()))}add(t){if(arguments.length>1){for(let i=0;i<arguments.length;i++)this.add(arguments[i]);return this}return t===this?(Xe("Object3D.add: object can't be added as a child of itself.",t),this):(t&&t.isObject3D?(t.removeFromParent(),t.parent=this,this.children.push(t),t.dispatchEvent(Yo),Mr.child=t,this.dispatchEvent(Mr),Mr.child=null):Xe("Object3D.add: object not an instance of THREE.Object3D.",t),this)}remove(t){if(arguments.length>1){for(let r=0;r<arguments.length;r++)this.remove(arguments[r]);return this}let i=this.children.indexOf(t);return i!==-1&&(t.parent=null,this.children.splice(i,1),t.dispatchEvent(Kc),zn.child=t,this.dispatchEvent(zn),zn.child=null),this}removeFromParent(){let t=this.parent;return t!==null&&t.remove(this),this}clear(){return this.remove(...this.children)}attach(t){return this.updateWorldMatrix(!0,!1),Ni.copy(this.matrixWorld).invert(),t.parent!==null&&(t.parent.updateWorldMatrix(!0,!1),Ni.multiply(t.parent.matrixWorld)),t.applyMatrix4(Ni),t.removeFromParent(),t.parent=this,this.children.push(t),t.updateWorldMatrix(!1,!0),t.dispatchEvent(Yo),Mr.child=t,this.dispatchEvent(Mr),Mr.child=null,this}getObjectById(t){return this.getObjectByProperty("id",t)}getObjectByName(t){return this.getObjectByProperty("name",t)}getObjectByProperty(t,i){if(this[t]===i)return this;for(let r=0,a=this.children.length;r<a;r++){let n=this.children[r].getObjectByProperty(t,i);if(n!==void 0)return n}}getObjectsByProperty(t,i,r=[]){this[t]===i&&r.push(this);let a=this.children;for(let n=0,s=a.length;n<s;n++)a[n].getObjectsByProperty(t,i,r);return r}getWorldPosition(t){return this.updateWorldMatrix(!0,!1),t.setFromMatrixPosition(this.matrixWorld)}getWorldQuaternion(t){return this.updateWorldMatrix(!0,!1),this.matrixWorld.decompose(Yr,t,jc),t}getWorldScale(t){return this.updateWorldMatrix(!0,!1),this.matrixWorld.decompose(Yr,Yc,t),t}getWorldDirection(t){this.updateWorldMatrix(!0,!1);let i=this.matrixWorld.elements;return t.set(i[8],i[9],i[10]).normalize()}raycast(){}intersectsFrustum(){}traverse(t){t(this);let i=this.children;for(let r=0,a=i.length;r<a;r++)i[r].traverse(t)}traverseVisible(t){if(this.visible===!1)return;t(this);let i=this.children;for(let r=0,a=i.length;r<a;r++)i[r].traverseVisible(t)}traverseAncestors(t){let i=this.parent;i!==null&&(t(i),i.traverseAncestors(t))}updateMatrix(){this.matrix.compose(this.position,this.quaternion,this.scale);let t=this.pivot;if(t!==null){let i=t.x,r=t.y,a=t.z,n=this.matrix.elements;n[12]+=i-n[0]*i-n[4]*r-n[8]*a,n[13]+=r-n[1]*i-n[5]*r-n[9]*a,n[14]+=a-n[2]*i-n[6]*r-n[10]*a}this.matrixWorldNeedsUpdate=!0}updateMatrixWorld(t){this.matrixAutoUpdate&&this.updateMatrix(),(this.matrixWorldNeedsUpdate||t)&&(this.matrixWorldAutoUpdate===!0&&(this.parent===null?this.matrixWorld.copy(this.matrix):this.matrixWorld.multiplyMatrices(this.parent.matrixWorld,this.matrix)),this.matrixWorldNeedsUpdate=!1,t=!0);let i=this.children;for(let r=0,a=i.length;r<a;r++)i[r].updateMatrixWorld(t)}updateWorldMatrix(t,i,r=!1){let a=this.parent;if(t===!0&&a!==null&&a.updateWorldMatrix(!0,!1),this.matrixAutoUpdate&&this.updateMatrix(),(this.matrixWorldNeedsUpdate||r)&&(this.matrixWorldAutoUpdate===!0&&(this.parent===null?this.matrixWorld.copy(this.matrix):this.matrixWorld.multiplyMatrices(this.parent.matrixWorld,this.matrix)),this.matrixWorldNeedsUpdate=!1,r=!0),i===!0){let n=this.children;for(let s=0,o=n.length;s<o;s++)n[s].updateWorldMatrix(!1,!0,r)}}toJSON(t){let i=t===void 0||typeof t=="string",r={};i&&(t={geometries:{},materials:{},textures:{},images:{},shapes:{},skeletons:{},animations:{},nodes:{}},r.metadata={version:4.7,type:"Object",generator:"Object3D.toJSON"});let a={};a.uuid=this.uuid,a.type=this.type,a.name=this.name,a.castShadow=this.castShadow,a.receiveShadow=this.receiveShadow,a.visible=this.visible,a.frustumCulled=this.frustumCulled,a.renderOrder=this.renderOrder,a.static=this.static,a.matrixAutoUpdate=this.matrixAutoUpdate,Object.keys(this.userData).length>0&&(a.userData=this.userData),a.layers=this.layers.mask,a.matrix=this.matrix.toArray(),a.up=this.up.toArray(),this.pivot!==null&&(a.pivot=this.pivot.toArray()),this.morphTargetDictionary!==void 0&&(a.morphTargetDictionary=Object.assign({},this.morphTargetDictionary)),this.morphTargetInfluences!==void 0&&(a.morphTargetInfluences=this.morphTargetInfluences.slice()),this.isInstancedMesh&&(a.type="InstancedMesh",a.count=this.count,a.instanceMatrix=this.instanceMatrix.toJSON(),this.instanceColor!==null&&(a.instanceColor=this.instanceColor.toJSON())),this.isBatchedMesh&&(a.type="BatchedMesh",a.perObjectFrustumCulled=this.perObjectFrustumCulled,a.sortObjects=this.sortObjects,a.drawRanges=this._drawRanges,a.reservedRanges=this._reservedRanges,a.geometryInfo=this._geometryInfo.map(o=>({...o,boundingBox:o.boundingBox?o.boundingBox.toJSON():void 0,boundingSphere:o.boundingSphere?o.boundingSphere.toJSON():void 0})),a.instanceInfo=this._instanceInfo.map(o=>({...o})),a.availableInstanceIds=this._availableInstanceIds.slice(),a.availableGeometryIds=this._availableGeometryIds.slice(),a.nextIndexStart=this._nextIndexStart,a.nextVertexStart=this._nextVertexStart,a.geometryCount=this._geometryCount,a.maxInstanceCount=this._maxInstanceCount,a.maxVertexCount=this._maxVertexCount,a.maxIndexCount=this._maxIndexCount,a.geometryInitialized=this._geometryInitialized,a.matricesTexture=this._matricesTexture.toJSON(t),a.indirectTexture=this._indirectTexture.toJSON(t),this._colorsTexture!==null&&(a.colorsTexture=this._colorsTexture.toJSON(t)),this.boundingSphere!==null&&(a.boundingSphere=this.boundingSphere.toJSON()),this.boundingBox!==null&&(a.boundingBox=this.boundingBox.toJSON()));function n(o,l){return o[l.uuid]===void 0&&(o[l.uuid]=l.toJSON(t)),l.uuid}if(this.isScene)this.background&&(this.background.isColor?a.background=this.background.toJSON():this.background.isTexture&&(a.background=this.background.toJSON(t).uuid)),this.environment&&this.environment.isTexture&&this.environment.isRenderTargetTexture!==!0&&(a.environment=this.environment.toJSON(t).uuid);else if(this.isMesh||this.isLine||this.isPoints){a.geometry=n(t.geometries,this.geometry);let o=this.geometry.parameters;if(o!==void 0&&o.shapes!==void 0){let l=o.shapes;if(Array.isArray(l))for(let h=0,u=l.length;h<u;h++){let p=l[h];n(t.shapes,p)}else n(t.shapes,l)}}if(this.isSkinnedMesh&&(a.bindMode=this.bindMode,a.bindMatrix=this.bindMatrix.toArray(),this.skeleton!==void 0&&(n(t.skeletons,this.skeleton),a.skeleton=this.skeleton.uuid)),this.material!==void 0)if(Array.isArray(this.material)){let o=[];for(let l=0,h=this.material.length;l<h;l++)o.push(n(t.materials,this.material[l]));a.material=o}else a.material=n(t.materials,this.material);if(this.children.length>0){a.children=[];for(let o=0;o<this.children.length;o++)a.children.push(this.children[o].toJSON(t).object)}if(this.animations.length>0){a.animations=[];for(let o=0;o<this.animations.length;o++){let l=this.animations[o];a.animations.push(n(t.animations,l))}}if(i){let o=s(t.geometries),l=s(t.materials),h=s(t.textures),u=s(t.images),p=s(t.shapes),c=s(t.skeletons),A=s(t.animations),_=s(t.nodes);o.length>0&&(r.geometries=o),l.length>0&&(r.materials=l),h.length>0&&(r.textures=h),u.length>0&&(r.images=u),p.length>0&&(r.shapes=p),c.length>0&&(r.skeletons=c),A.length>0&&(r.animations=A),_.length>0&&(r.nodes=_)}return r.object=a,r;function s(o){let l=[];for(let h in o){let u=o[h];delete u.metadata,l.push(u)}return l}}clone(t){return new this.constructor().copy(this,t)}copy(t,i=!0){if(this.name=t.name,this.up.copy(t.up),this.position.copy(t.position),this.rotation.order=t.rotation.order,this.quaternion.copy(t.quaternion),this.scale.copy(t.scale),this.pivot=t.pivot!==null?t.pivot.clone():null,this.matrix.copy(t.matrix),this.matrixWorld.copy(t.matrixWorld),this.matrixAutoUpdate=t.matrixAutoUpdate,this.matrixWorldAutoUpdate=t.matrixWorldAutoUpdate,this.matrixWorldNeedsUpdate=t.matrixWorldNeedsUpdate,this.layers.mask=t.layers.mask,this.visible=t.visible,this.castShadow=t.castShadow,this.receiveShadow=t.receiveShadow,this.frustumCulled=t.frustumCulled,this.renderOrder=t.renderOrder,this.static=t.static,this.animations=t.animations.slice(),this.userData=JSON.parse(JSON.stringify(t.userData)),i===!0)for(let r=0;r<t.children.length;r++){let a=t.children[r];this.add(a.clone())}return this}dispose(){this.dispatchEvent({type:"dispose"})}};oi.DEFAULT_UP=new F(0,1,0);oi.DEFAULT_MATRIX_AUTO_UPDATE=!0;oi.DEFAULT_MATRIX_WORLD_AUTO_UPDATE=!0;var yi=class extends oi{constructor(){super(),this.isGroup=!0,this.type="Group"}},Jc={type:"move"},Gn=class{constructor(){this._targetRay=null,this._grip=null,this._hand=null}getHandSpace(){return this._hand===null&&(this._hand=new yi,this._hand.matrixAutoUpdate=!1,this._hand.visible=!1,this._hand.joints={},this._hand.inputState={pinching:!1}),this._hand}getTargetRaySpace(){return this._targetRay===null&&(this._targetRay=new yi,this._targetRay.matrixAutoUpdate=!1,this._targetRay.visible=!1,this._targetRay.hasLinearVelocity=!1,this._targetRay.linearVelocity=new F,this._targetRay.hasAngularVelocity=!1,this._targetRay.angularVelocity=new F),this._targetRay}getGripSpace(){return this._grip===null&&(this._grip=new yi,this._grip.matrixAutoUpdate=!1,this._grip.visible=!1,this._grip.hasLinearVelocity=!1,this._grip.linearVelocity=new F,this._grip.hasAngularVelocity=!1,this._grip.angularVelocity=new F,this._grip.eventsEnabled=!1),this._grip}dispatchEvent(e){return this._targetRay!==null&&this._targetRay.dispatchEvent(e),this._grip!==null&&this._grip.dispatchEvent(e),this._hand!==null&&this._hand.dispatchEvent(e),this}connect(e){if(e&&e.hand){let t=this._hand;if(t)for(let i of e.hand.values())this._getHandJoint(t,i)}return this.dispatchEvent({type:"connected",data:e}),this}disconnect(e){return this.dispatchEvent({type:"disconnected",data:e}),this._targetRay!==null&&(this._targetRay.visible=!1),this._grip!==null&&(this._grip.visible=!1),this._hand!==null&&(this._hand.visible=!1),this}update(e,t,i){let r=null,a=null,n=null,s=this._targetRay,o=this._grip,l=this._hand;if(e&&t.session.visibilityState!=="visible-blurred"){if(l&&e.hand){n=!0;for(let _ of e.hand.values()){let M=t.getJointPose(_,i),f=this._getHandJoint(l,_);M!==null&&(f.matrix.fromArray(M.transform.matrix),f.matrix.decompose(f.position,f.rotation,f.scale),f.matrixWorldNeedsUpdate=!0,f.jointRadius=M.radius),f.visible=M!==null}let h=l.joints["index-finger-tip"],u=l.joints["thumb-tip"],p=h.position.distanceTo(u.position),c=.02,A=.005;l.inputState.pinching&&p>c+A?(l.inputState.pinching=!1,this.dispatchEvent({type:"pinchend",handedness:e.handedness,target:this})):!l.inputState.pinching&&p<=c-A&&(l.inputState.pinching=!0,this.dispatchEvent({type:"pinchstart",handedness:e.handedness,target:this}))}else o!==null&&e.gripSpace&&(a=t.getPose(e.gripSpace,i),a!==null&&(o.matrix.fromArray(a.transform.matrix),o.matrix.decompose(o.position,o.rotation,o.scale),o.matrixWorldNeedsUpdate=!0,a.linearVelocity?(o.hasLinearVelocity=!0,o.linearVelocity.copy(a.linearVelocity)):o.hasLinearVelocity=!1,a.angularVelocity?(o.hasAngularVelocity=!0,o.angularVelocity.copy(a.angularVelocity)):o.hasAngularVelocity=!1,o.eventsEnabled&&o.dispatchEvent({type:"gripUpdated",data:e,target:this})));s!==null&&(r=t.getPose(e.targetRaySpace,i),r===null&&a!==null&&(r=a),r!==null&&(s.matrix.fromArray(r.transform.matrix),s.matrix.decompose(s.position,s.rotation,s.scale),s.matrixWorldNeedsUpdate=!0,r.linearVelocity?(s.hasLinearVelocity=!0,s.linearVelocity.copy(r.linearVelocity)):s.hasLinearVelocity=!1,r.angularVelocity?(s.hasAngularVelocity=!0,s.angularVelocity.copy(r.angularVelocity)):s.hasAngularVelocity=!1,this.dispatchEvent(Jc)))}return s!==null&&(s.visible=r!==null),o!==null&&(o.visible=a!==null),l!==null&&(l.visible=n!==null),this}_getHandJoint(e,t){if(e.joints[t.jointName]===void 0){let i=new yi;i.matrixAutoUpdate=!1,i.visible=!1,e.joints[t.jointName]=i,e.add(i)}return e.joints[t.jointName]}},dh={aliceblue:15792383,antiquewhite:16444375,aqua:65535,aquamarine:8388564,azure:15794175,beige:16119260,bisque:16770244,black:0,blanchedalmond:16772045,blue:255,blueviolet:9055202,brown:10824234,burlywood:14596231,cadetblue:6266528,chartreuse:8388352,chocolate:13789470,coral:16744272,cornflowerblue:6591981,cornsilk:16775388,crimson:14423100,cyan:65535,darkblue:139,darkcyan:35723,darkgoldenrod:12092939,darkgray:11119017,darkgreen:25600,darkgrey:11119017,darkkhaki:12433259,darkmagenta:9109643,darkolivegreen:5597999,darkorange:16747520,darkorchid:10040012,darkred:9109504,darksalmon:15308410,darkseagreen:9419919,darkslateblue:4734347,darkslategray:3100495,darkslategrey:3100495,darkturquoise:52945,darkviolet:9699539,deeppink:16716947,deepskyblue:49151,dimgray:6908265,dimgrey:6908265,dodgerblue:2003199,firebrick:11674146,floralwhite:16775920,forestgreen:2263842,fuchsia:16711935,gainsboro:14474460,ghostwhite:16316671,gold:16766720,goldenrod:14329120,gray:8421504,green:32768,greenyellow:11403055,grey:8421504,honeydew:15794160,hotpink:16738740,indianred:13458524,indigo:4915330,ivory:16777200,khaki:15787660,lavender:15132410,lavenderblush:16773365,lawngreen:8190976,lemonchiffon:16775885,lightblue:11393254,lightcoral:15761536,lightcyan:14745599,lightgoldenrodyellow:16448210,lightgray:13882323,lightgreen:9498256,lightgrey:13882323,lightpink:16758465,lightsalmon:16752762,lightseagreen:2142890,lightskyblue:8900346,lightslategray:7833753,lightslategrey:7833753,lightsteelblue:11584734,lightyellow:16777184,lime:65280,limegreen:3329330,linen:16445670,magenta:16711935,maroon:8388608,mediumaquamarine:6737322,mediumblue:205,mediumorchid:12211667,mediumpurple:9662683,mediumseagreen:3978097,mediumslateblue:8087790,mediumspringgreen:64154,mediumturquoise:4772300,mediumvioletred:13047173,midnightblue:1644912,mintcream:16121850,mistyrose:16770273,moccasin:16770229,navajowhite:16768685,navy:128,oldlace:16643558,olive:8421376,olivedrab:7048739,orange:16753920,orangered:16729344,orchid:14315734,palegoldenrod:15657130,palegreen:10025880,paleturquoise:11529966,palevioletred:14381203,papayawhip:16773077,peachpuff:16767673,peru:13468991,pink:16761035,plum:14524637,powderblue:11591910,purple:8388736,rebeccapurple:6697881,red:16711680,rosybrown:12357519,royalblue:4286945,saddlebrown:9127187,salmon:16416882,sandybrown:16032864,seagreen:3050327,seashell:16774638,sienna:10506797,silver:12632256,skyblue:8900331,slateblue:6970061,slategray:7372944,slategrey:7372944,snow:16775930,springgreen:65407,steelblue:4620980,tan:13808780,teal:32896,thistle:14204888,tomato:16737095,turquoise:4251856,violet:15631086,wheat:16113331,white:16777215,whitesmoke:16119285,yellow:16776960,yellowgreen:10145074},Xi={h:0,s:0,l:0},Na={h:0,s:0,l:0};function Vn(e,t,i){return i<0&&(i+=1),i>1&&(i-=1),i<1/6?e+(t-e)*6*i:i<1/2?t:i<2/3?e+(t-e)*6*(2/3-i):e}var Ze=class{constructor(e,t,i){return this.isColor=!0,this.r=1,this.g=1,this.b=1,this.set(e,t,i)}set(e,t,i){if(t===void 0&&i===void 0){let r=e;r&&r.isColor?this.copy(r):typeof r=="number"?this.setHex(r):typeof r=="string"&&this.setStyle(r)}else this.setRGB(e,t,i);return this}setScalar(e){return this.r=e,this.g=e,this.b=e,this}setHex(e,t=ti){return e=Math.floor(e),this.r=(e>>16&255)/255,this.g=(e>>8&255)/255,this.b=(e&255)/255,dt.colorSpaceToWorking(this,t),this}setRGB(e,t,i,r=dt.workingColorSpace){return this.r=e,this.g=t,this.b=i,dt.colorSpaceToWorking(this,r),this}setHSL(e,t,i,r=dt.workingColorSpace){if(e=Fc(e,1),t=nt(t,0,1),i=nt(i,0,1),t===0)this.r=this.g=this.b=i;else{let a=i<=.5?i*(1+t):i+t-i*t,n=2*i-a;this.r=Vn(n,a,e+1/3),this.g=Vn(n,a,e),this.b=Vn(n,a,e-1/3)}return dt.colorSpaceToWorking(this,r),this}setStyle(e,t=ti){function i(a){a!==void 0&&parseFloat(a)<1&&Qe("Color: Alpha component of "+e+" will be ignored.")}let r;if(r=/^(\w+)\(([^\)]*)\)/.exec(e)){let a,n=r[1],s=r[2];switch(n){case"rgb":case"rgba":if(a=/^\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*(?:,\s*(\d*\.?\d+)\s*)?$/.exec(s))return i(a[4]),this.setRGB(Math.min(255,parseInt(a[1],10))/255,Math.min(255,parseInt(a[2],10))/255,Math.min(255,parseInt(a[3],10))/255,t);if(a=/^\s*(\d+)\%\s*,\s*(\d+)\%\s*,\s*(\d+)\%\s*(?:,\s*(\d*\.?\d+)\s*)?$/.exec(s))return i(a[4]),this.setRGB(Math.min(100,parseInt(a[1],10))/100,Math.min(100,parseInt(a[2],10))/100,Math.min(100,parseInt(a[3],10))/100,t);break;case"hsl":case"hsla":if(a=/^\s*(\d*\.?\d+)\s*,\s*(\d*\.?\d+)\%\s*,\s*(\d*\.?\d+)\%\s*(?:,\s*(\d*\.?\d+)\s*)?$/.exec(s))return i(a[4]),this.setHSL(parseFloat(a[1])/360,parseFloat(a[2])/100,parseFloat(a[3])/100,t);break;default:Qe("Color: Unknown color model "+e)}}else if(r=/^\#([A-Fa-f\d]+)$/.exec(e)){let a=r[1],n=a.length;if(n===3)return this.setRGB(parseInt(a.charAt(0),16)/15,parseInt(a.charAt(1),16)/15,parseInt(a.charAt(2),16)/15,t);if(n===6)return this.setHex(parseInt(a,16),t);Qe("Color: Invalid hex color "+e)}else if(e&&e.length>0)return this.setColorName(e,t);return this}setColorName(e,t=ti){let i=dh[e.toLowerCase()];return i!==void 0?this.setHex(i,t):Qe("Color: Unknown color "+e),this}clone(){return new this.constructor(this.r,this.g,this.b)}copy(e){return this.r=e.r,this.g=e.g,this.b=e.b,this}copySRGBToLinear(e){return this.r=Vi(e.r),this.g=Vi(e.g),this.b=Vi(e.b),this}copyLinearToSRGB(e){return this.r=Fr(e.r),this.g=Fr(e.g),this.b=Fr(e.b),this}convertSRGBToLinear(){return this.copySRGBToLinear(this),this}convertLinearToSRGB(){return this.copyLinearToSRGB(this),this}getHex(e=ti){return dt.workingToColorSpace(Ht.copy(this),e),Math.round(nt(Ht.r*255,0,255))*65536+Math.round(nt(Ht.g*255,0,255))*256+Math.round(nt(Ht.b*255,0,255))}getHexString(e=ti){return("000000"+this.getHex(e).toString(16)).slice(-6)}getHSL(e,t=dt.workingColorSpace){dt.workingToColorSpace(Ht.copy(this),t);let i=Ht.r,r=Ht.g,a=Ht.b,n=Math.max(i,r,a),s=Math.min(i,r,a),o,l,h=(s+n)/2;if(s===n)o=0,l=0;else{let u=n-s;switch(l=h<=.5?u/(n+s):u/(2-n-s),n){case i:o=(r-a)/u+(r<a?6:0);break;case r:o=(a-i)/u+2;break;case a:o=(i-r)/u+4;break}o/=6}return e.h=o,e.s=l,e.l=h,e}getRGB(e,t=dt.workingColorSpace){return dt.workingToColorSpace(Ht.copy(this),t),e.r=Ht.r,e.g=Ht.g,e.b=Ht.b,e}getStyle(e=ti){dt.workingToColorSpace(Ht.copy(this),e);let t=Ht.r,i=Ht.g,r=Ht.b;return e!==ti?`color(${e} ${t.toFixed(3)} ${i.toFixed(3)} ${r.toFixed(3)})`:`rgb(${Math.round(t*255)},${Math.round(i*255)},${Math.round(r*255)})`}offsetHSL(e,t,i){return this.getHSL(Xi),this.setHSL(Xi.h+e,Xi.s+t,Xi.l+i)}add(e){return this.r+=e.r,this.g+=e.g,this.b+=e.b,this}addColors(e,t){return this.r=e.r+t.r,this.g=e.g+t.g,this.b=e.b+t.b,this}addScalar(e){return this.r+=e,this.g+=e,this.b+=e,this}sub(e){return this.r=Math.max(0,this.r-e.r),this.g=Math.max(0,this.g-e.g),this.b=Math.max(0,this.b-e.b),this}multiply(e){return this.r*=e.r,this.g*=e.g,this.b*=e.b,this}multiplyScalar(e){return this.r*=e,this.g*=e,this.b*=e,this}lerp(e,t){return this.r+=(e.r-this.r)*t,this.g+=(e.g-this.g)*t,this.b+=(e.b-this.b)*t,this}lerpColors(e,t,i){return this.r=e.r+(t.r-e.r)*i,this.g=e.g+(t.g-e.g)*i,this.b=e.b+(t.b-e.b)*i,this}lerpHSL(e,t){this.getHSL(Xi),e.getHSL(Na);let i=Un(Xi.h,Na.h,t),r=Un(Xi.s,Na.s,t),a=Un(Xi.l,Na.l,t);return this.setHSL(i,r,a),this}setFromVector3(e){return this.r=e.x,this.g=e.y,this.b=e.z,this}applyMatrix3(e){let t=this.r,i=this.g,r=this.b,a=e.elements;return this.r=a[0]*t+a[3]*i+a[6]*r,this.g=a[1]*t+a[4]*i+a[7]*r,this.b=a[2]*t+a[5]*i+a[8]*r,this}equals(e){return e.r===this.r&&e.g===this.g&&e.b===this.b}fromArray(e,t=0){return this.r=e[t],this.g=e[t+1],this.b=e[t+2],this}toArray(e=[],t=0){return e[t]=this.r,e[t+1]=this.g,e[t+2]=this.b,e}fromBufferAttribute(e,t){return this.r=e.getX(t),this.g=e.getY(t),this.b=e.getZ(t),this}toJSON(){return this.getHex()}*[Symbol.iterator](){yield this.r,yield this.g,yield this.b}},Ht=new Ze;Ze.NAMES=dh;var to=class extends oi{constructor(){super(),this.isScene=!0,this.type="Scene",this.background=null,this.environment=null,this.fog=null,this.backgroundBlurriness=0,this.backgroundIntensity=1,this.backgroundRotation=new zr,this.environmentIntensity=1,this.environmentRotation=new zr,this.overrideMaterial=null,typeof __THREE_DEVTOOLS__<"u"&&__THREE_DEVTOOLS__.dispatchEvent(new CustomEvent("observe",{detail:this}))}copy(e,t){return super.copy(e,t),e.background!==null&&(this.background=e.background.clone()),e.environment!==null&&(this.environment=e.environment.clone()),e.fog!==null&&(this.fog=e.fog.clone()),this.backgroundBlurriness=e.backgroundBlurriness,this.backgroundIntensity=e.backgroundIntensity,this.backgroundRotation.copy(e.backgroundRotation),this.environmentIntensity=e.environmentIntensity,this.environmentRotation.copy(e.environmentRotation),e.overrideMaterial!==null&&(this.overrideMaterial=e.overrideMaterial.clone()),this.matrixAutoUpdate=e.matrixAutoUpdate,this}toJSON(e){let t=super.toJSON(e);return this.fog!==null&&(t.object.fog=this.fog.toJSON()),t.object.backgroundBlurriness=this.backgroundBlurriness,t.object.backgroundIntensity=this.backgroundIntensity,t.object.backgroundRotation=this.backgroundRotation.toArray(),t.object.environmentIntensity=this.environmentIntensity,t.object.environmentRotation=this.environmentRotation.toArray(),t}},di=new F,Ui=new F,kn=new F,Bi=new F,xr=new F,Sr=new F,Ko=new F,Wn=new F,Qn=new F,Xn=new F,jn=new Dt,Yn=new Dt,Kn=new Dt,Kr=class Lr{constructor(t=new F,i=new F,r=new F){this.a=t,this.b=i,this.c=r}static getNormal(t,i,r,a){a.subVectors(r,i),di.subVectors(t,i),a.cross(di);let n=a.lengthSq();return n>0?a.multiplyScalar(1/Math.sqrt(n)):a.set(0,0,0)}static getBarycoord(t,i,r,a,n){di.subVectors(a,i),Ui.subVectors(r,i),kn.subVectors(t,i);let s=di.dot(di),o=di.dot(Ui),l=di.dot(kn),h=Ui.dot(Ui),u=Ui.dot(kn),p=s*h-o*o;if(p===0)return n.set(0,0,0),null;let c=1/p,A=(h*l-o*u)*c,_=(s*u-o*l)*c;return n.set(1-A-_,_,A)}static containsPoint(t,i,r,a){return this.getBarycoord(t,i,r,a,Bi)===null?!1:Bi.x>=0&&Bi.y>=0&&Bi.x+Bi.y<=1}static getInterpolation(t,i,r,a,n,s,o,l){return this.getBarycoord(t,i,r,a,Bi)===null?(l.x=0,l.y=0,"z"in l&&(l.z=0),"w"in l&&(l.w=0),null):(l.setScalar(0),l.addScaledVector(n,Bi.x),l.addScaledVector(s,Bi.y),l.addScaledVector(o,Bi.z),l)}static getInterpolatedAttribute(t,i,r,a,n,s){return jn.setScalar(0),Yn.setScalar(0),Kn.setScalar(0),jn.fromBufferAttribute(t,i),Yn.fromBufferAttribute(t,r),Kn.fromBufferAttribute(t,a),s.setScalar(0),s.addScaledVector(jn,n.x),s.addScaledVector(Yn,n.y),s.addScaledVector(Kn,n.z),s}static isFrontFacing(t,i,r,a){return di.subVectors(r,i),Ui.subVectors(t,i),di.cross(Ui).dot(a)<0}set(t,i,r){return this.a.copy(t),this.b.copy(i),this.c.copy(r),this}setFromPointsAndIndices(t,i,r,a){return this.a.copy(t[i]),this.b.copy(t[r]),this.c.copy(t[a]),this}setFromAttributeAndIndices(t,i,r,a){return this.a.fromBufferAttribute(t,i),this.b.fromBufferAttribute(t,r),this.c.fromBufferAttribute(t,a),this}clone(){return new this.constructor().copy(this)}copy(t){return this.a.copy(t.a),this.b.copy(t.b),this.c.copy(t.c),this}getArea(){return di.subVectors(this.c,this.b),Ui.subVectors(this.a,this.b),di.cross(Ui).length()*.5}getMidpoint(t){return t.addVectors(this.a,this.b).add(this.c).multiplyScalar(1/3)}getNormal(t){return Lr.getNormal(this.a,this.b,this.c,t)}getPlane(t){return t.setFromCoplanarPoints(this.a,this.b,this.c)}getBarycoord(t,i){return Lr.getBarycoord(t,this.a,this.b,this.c,i)}getInterpolation(t,i,r,a,n){return Lr.getInterpolation(t,this.a,this.b,this.c,i,r,a,n)}containsPoint(t){return Lr.containsPoint(t,this.a,this.b,this.c)}isFrontFacing(t){return Lr.isFrontFacing(this.a,this.b,this.c,t)}intersectsBox(t){return t.intersectsTriangle(this)}closestPointToPoint(t,i){let r=this.a,a=this.b,n=this.c,s,o;xr.subVectors(a,r),Sr.subVectors(n,r),Wn.subVectors(t,r);let l=xr.dot(Wn),h=Sr.dot(Wn);if(l<=0&&h<=0)return i.copy(r);Qn.subVectors(t,a);let u=xr.dot(Qn),p=Sr.dot(Qn);if(u>=0&&p<=u)return i.copy(a);let c=l*p-u*h;if(c<=0&&l>=0&&u<=0)return s=l/(l-u),i.copy(r).addScaledVector(xr,s);Xn.subVectors(t,n);let A=xr.dot(Xn),_=Sr.dot(Xn);if(_>=0&&A<=_)return i.copy(n);let M=A*h-l*_;if(M<=0&&h>=0&&_<=0)return o=h/(h-_),i.copy(r).addScaledVector(Sr,o);let f=u*_-A*p;if(f<=0&&p-u>=0&&A-_>=0)return Ko.subVectors(n,a),o=(p-u)/(p-u+(A-_)),i.copy(a).addScaledVector(Ko,o);let d=1/(f+M+c);return s=M*d,o=c*d,i.copy(r).addScaledVector(xr,s).addScaledVector(Sr,o)}equals(t){return t.a.equals(this.a)&&t.b.equals(this.b)&&t.c.equals(this.c)}},Ar=class{constructor(e=new F(1/0,1/0,1/0),t=new F(-1/0,-1/0,-1/0)){this.isBox3=!0,this.min=e,this.max=t}set(e,t){return this.min.copy(e),this.max.copy(t),this}setFromArray(e){this.makeEmpty();for(let t=0,i=e.length;t<i;t+=3)this.expandByPoint(pi.fromArray(e,t));return this}setFromBufferAttribute(e){this.makeEmpty();for(let t=0,i=e.count;t<i;t++)this.expandByPoint(pi.fromBufferAttribute(e,t));return this}setFromPoints(e){this.makeEmpty();for(let t=0,i=e.length;t<i;t++)this.expandByPoint(e[t]);return this}setFromCenterAndSize(e,t){let i=pi.copy(t).multiplyScalar(.5);return this.min.copy(e).sub(i),this.max.copy(e).add(i),this}setFromObject(e,t=!1){return this.makeEmpty(),this.expandByObject(e,t)}clone(){return new this.constructor().copy(this)}copy(e){return this.min.copy(e.min),this.max.copy(e.max),this}makeEmpty(){return this.min.x=this.min.y=this.min.z=1/0,this.max.x=this.max.y=this.max.z=-1/0,this}isEmpty(){return this.max.x<this.min.x||this.max.y<this.min.y||this.max.z<this.min.z}getCenter(e){return this.isEmpty()?e.set(0,0,0):e.addVectors(this.min,this.max).multiplyScalar(.5)}getSize(e){return this.isEmpty()?e.set(0,0,0):e.subVectors(this.max,this.min)}expandByPoint(e){return this.min.min(e),this.max.max(e),this}expandByVector(e){return this.min.sub(e),this.max.add(e),this}expandByScalar(e){return this.min.addScalar(-e),this.max.addScalar(e),this}expandByObject(e,t=!1){e.updateWorldMatrix(!1,!1);let i=e.geometry;if(i!==void 0){let a=i.getAttribute("position");if(t===!0&&a!==void 0&&e.isInstancedMesh!==!0)for(let n=0,s=a.count;n<s;n++)e.isMesh===!0?e.getVertexPosition(n,pi):pi.fromBufferAttribute(a,n),pi.applyMatrix4(e.matrixWorld),this.expandByPoint(pi);else e.boundingBox!==void 0?(e.boundingBox===null&&e.computeBoundingBox(),Ua.copy(e.boundingBox)):(i.boundingBox===null&&i.computeBoundingBox(),Ua.copy(i.boundingBox)),Ua.applyMatrix4(e.matrixWorld),this.union(Ua)}let r=e.children;for(let a=0,n=r.length;a<n;a++)this.expandByObject(r[a],t);return this}containsPoint(e){return e.x>=this.min.x&&e.x<=this.max.x&&e.y>=this.min.y&&e.y<=this.max.y&&e.z>=this.min.z&&e.z<=this.max.z}containsBox(e){return this.min.x<=e.min.x&&e.max.x<=this.max.x&&this.min.y<=e.min.y&&e.max.y<=this.max.y&&this.min.z<=e.min.z&&e.max.z<=this.max.z}getParameter(e,t){return t.set((e.x-this.min.x)/(this.max.x-this.min.x),(e.y-this.min.y)/(this.max.y-this.min.y),(e.z-this.min.z)/(this.max.z-this.min.z))}intersectsBox(e){return e.max.x>=this.min.x&&e.min.x<=this.max.x&&e.max.y>=this.min.y&&e.min.y<=this.max.y&&e.max.z>=this.min.z&&e.min.z<=this.max.z}intersectsSphere(e){return this.clampPoint(e.center,pi),pi.distanceToSquared(e.center)<=e.radius*e.radius}intersectsPlane(e){let t,i;return e.normal.x>0?(t=e.normal.x*this.min.x,i=e.normal.x*this.max.x):(t=e.normal.x*this.max.x,i=e.normal.x*this.min.x),e.normal.y>0?(t+=e.normal.y*this.min.y,i+=e.normal.y*this.max.y):(t+=e.normal.y*this.max.y,i+=e.normal.y*this.min.y),e.normal.z>0?(t+=e.normal.z*this.min.z,i+=e.normal.z*this.max.z):(t+=e.normal.z*this.max.z,i+=e.normal.z*this.min.z),t<=-e.constant&&i>=-e.constant}intersectsTriangle(e){if(this.isEmpty())return!1;this.getCenter(Jr),Ba.subVectors(this.max,Jr),yr.subVectors(e.a,Jr),Er.subVectors(e.b,Jr),wr.subVectors(e.c,Jr),ji.subVectors(Er,yr),Yi.subVectors(wr,Er),Zi.subVectors(yr,wr);let t=[0,-ji.z,ji.y,0,-Yi.z,Yi.y,0,-Zi.z,Zi.y,ji.z,0,-ji.x,Yi.z,0,-Yi.x,Zi.z,0,-Zi.x,-ji.y,ji.x,0,-Yi.y,Yi.x,0,-Zi.y,Zi.x,0];return!Jn(t,yr,Er,wr,Ba)||(t=[1,0,0,0,1,0,0,0,1],!Jn(t,yr,Er,wr,Ba))?!1:(Fa.crossVectors(ji,Yi),t=[Fa.x,Fa.y,Fa.z],Jn(t,yr,Er,wr,Ba))}clampPoint(e,t){return t.copy(e).clamp(this.min,this.max)}distanceToPoint(e){return this.clampPoint(e,pi).distanceTo(e)}getBoundingSphere(e){return this.isEmpty()?e.makeEmpty():(this.getCenter(e.center),e.radius=this.getSize(pi).length()*.5),e}intersect(e){return this.min.max(e.min),this.max.min(e.max),this.isEmpty()&&this.makeEmpty(),this}union(e){return this.min.min(e.min),this.max.max(e.max),this}applyMatrix4(e){return this.isEmpty()?this:(Fi[0].set(this.min.x,this.min.y,this.min.z).applyMatrix4(e),Fi[1].set(this.min.x,this.min.y,this.max.z).applyMatrix4(e),Fi[2].set(this.min.x,this.max.y,this.min.z).applyMatrix4(e),Fi[3].set(this.min.x,this.max.y,this.max.z).applyMatrix4(e),Fi[4].set(this.max.x,this.min.y,this.min.z).applyMatrix4(e),Fi[5].set(this.max.x,this.min.y,this.max.z).applyMatrix4(e),Fi[6].set(this.max.x,this.max.y,this.min.z).applyMatrix4(e),Fi[7].set(this.max.x,this.max.y,this.max.z).applyMatrix4(e),this.setFromPoints(Fi),this)}translate(e){return this.min.add(e),this.max.add(e),this}equals(e){return e.min.equals(this.min)&&e.max.equals(this.max)}toJSON(){return{min:this.min.toArray(),max:this.max.toArray()}}fromJSON(e){return this.min.fromArray(e.min),this.max.fromArray(e.max),this}},Fi=[new F,new F,new F,new F,new F,new F,new F,new F],pi=new F,Ua=new Ar,yr=new F,Er=new F,wr=new F,ji=new F,Yi=new F,Zi=new F,Jr=new F,Ba=new F,Fa=new F,$i=new F;function Jn(e,t,i,r,a){for(let n=0,s=e.length-3;n<=s;n+=3){$i.fromArray(e,n);let o=a.x*Math.abs($i.x)+a.y*Math.abs($i.y)+a.z*Math.abs($i.z),l=t.dot($i),h=i.dot($i),u=r.dot($i);if(Math.max(-Math.max(l,h,u),Math.min(l,h,u))>o)return!1}return!0}var It=new F,Oa=new _e,qc=0,bi=class extends pr{constructor(e,t,i=!1){if(super(),Array.isArray(e))throw new TypeError("THREE.BufferAttribute: array should be a Typed Array.");this.isBufferAttribute=!0,Object.defineProperty(this,"id",{value:qc++}),this.name="",this.array=e,this.itemSize=t,this.count=e!==void 0?e.length/t:0,this.normalized=i,this.usage=Dc,this.updateRanges=[],this.gpuType=fi,this.version=0}onUploadCallback(){}set needsUpdate(e){e===!0&&this.version++}setUsage(e){return this.usage=e,this}addUpdateRange(e,t){this.updateRanges.push({start:e,count:t})}clearUpdateRanges(){this.updateRanges.length=0}copy(e){return this.name=e.name,this.array=new e.array.constructor(e.array),this.itemSize=e.itemSize,this.count=e.count,this.normalized=e.normalized,this.usage=e.usage,this.gpuType=e.gpuType,this}copyAt(e,t,i){e*=this.itemSize,i*=t.itemSize;for(let r=0,a=this.itemSize;r<a;r++)this.array[e+r]=t.array[i+r];return this}copyArray(e){return this.array.set(e),this}applyMatrix3(e){if(this.itemSize===2)for(let t=0,i=this.count;t<i;t++)Oa.fromBufferAttribute(this,t),Oa.applyMatrix3(e),this.setXY(t,Oa.x,Oa.y);else if(this.itemSize===3)for(let t=0,i=this.count;t<i;t++)It.fromBufferAttribute(this,t),It.applyMatrix3(e),this.setXYZ(t,It.x,It.y,It.z);return this}applyMatrix4(e){for(let t=0,i=this.count;t<i;t++)It.fromBufferAttribute(this,t),It.applyMatrix4(e),this.setXYZ(t,It.x,It.y,It.z);return this}applyNormalMatrix(e){for(let t=0,i=this.count;t<i;t++)It.fromBufferAttribute(this,t),It.applyNormalMatrix(e),this.setXYZ(t,It.x,It.y,It.z);return this}transformDirection(e){for(let t=0,i=this.count;t<i;t++)It.fromBufferAttribute(this,t),It.transformDirection(e),this.setXYZ(t,It.x,It.y,It.z);return this}set(e,t=0){return this.array.set(e,t),this}getComponent(e,t){let i=this.array[e*this.itemSize+t];return this.normalized&&(i=jr(i,this.array)),i}setComponent(e,t,i){return this.normalized&&(i=Kt(i,this.array)),this.array[e*this.itemSize+t]=i,this}getX(e){let t=this.array[e*this.itemSize];return this.normalized&&(t=jr(t,this.array)),t}setX(e,t){return this.normalized&&(t=Kt(t,this.array)),this.array[e*this.itemSize]=t,this}getY(e){let t=this.array[e*this.itemSize+1];return this.normalized&&(t=jr(t,this.array)),t}setY(e,t){return this.normalized&&(t=Kt(t,this.array)),this.array[e*this.itemSize+1]=t,this}getZ(e){let t=this.array[e*this.itemSize+2];return this.normalized&&(t=jr(t,this.array)),t}setZ(e,t){return this.normalized&&(t=Kt(t,this.array)),this.array[e*this.itemSize+2]=t,this}getW(e){let t=this.array[e*this.itemSize+3];return this.normalized&&(t=jr(t,this.array)),t}setW(e,t){return this.normalized&&(t=Kt(t,this.array)),this.array[e*this.itemSize+3]=t,this}setXY(e,t,i){return e*=this.itemSize,this.normalized&&(t=Kt(t,this.array),i=Kt(i,this.array)),this.array[e+0]=t,this.array[e+1]=i,this}setXYZ(e,t,i,r){return e*=this.itemSize,this.normalized&&(t=Kt(t,this.array),i=Kt(i,this.array),r=Kt(r,this.array)),this.array[e+0]=t,this.array[e+1]=i,this.array[e+2]=r,this}setXYZW(e,t,i,r,a){return e*=this.itemSize,this.normalized&&(t=Kt(t,this.array),i=Kt(i,this.array),r=Kt(r,this.array),a=Kt(a,this.array)),this.array[e+0]=t,this.array[e+1]=i,this.array[e+2]=r,this.array[e+3]=a,this}onUpload(e){return this.onUploadCallback=e,this}clone(){return new this.constructor(this.array,this.itemSize).copy(this)}toJSON(){let e={itemSize:this.itemSize,type:this.array.constructor.name,array:Array.from(this.array),normalized:this.normalized};return e.name=this.name,e.usage=this.usage,e.gpuType=this.gpuType,e}dispose(){this.dispatchEvent({type:"dispose"})}},ph=class extends bi{constructor(e,t,i){super(new Uint16Array(e),t,i)}},Ah=class extends bi{constructor(e,t,i){super(new Uint32Array(e),t,i)}},St=class extends bi{constructor(e,t,i){super(new Float32Array(e),t,i)}},Zc=new Ar,qr=new F,qn=new F,ya=class{constructor(e=new F,t=-1){this.isSphere=!0,this.center=e,this.radius=t}set(e,t){return this.center.copy(e),this.radius=t,this}setFromPoints(e,t){let i=this.center;t!==void 0?i.copy(t):Zc.setFromPoints(e).getCenter(i);let r=0;for(let a=0,n=e.length;a<n;a++)r=Math.max(r,i.distanceToSquared(e[a]));return this.radius=Math.sqrt(r),this}copy(e){return this.center.copy(e.center),this.radius=e.radius,this}isEmpty(){return this.radius<0}makeEmpty(){return this.center.set(0,0,0),this.radius=-1,this}containsPoint(e){return e.distanceToSquared(this.center)<=this.radius*this.radius}distanceToPoint(e){return e.distanceTo(this.center)-this.radius}intersectsSphere(e){let t=this.radius+e.radius;return e.center.distanceToSquared(this.center)<=t*t}intersectsBox(e){return e.intersectsSphere(this)}intersectsPlane(e){return Math.abs(e.distanceToPoint(this.center))<=this.radius}clampPoint(e,t){let i=this.center.distanceToSquared(e);return t.copy(e),i>this.radius*this.radius&&(t.sub(this.center).normalize(),t.multiplyScalar(this.radius).add(this.center)),t}getBoundingBox(e){return this.isEmpty()?(e.makeEmpty(),e):(e.set(this.center,this.center),e.expandByScalar(this.radius),e)}applyMatrix4(e){return this.center.applyMatrix4(e),this.radius=this.radius*e.getMaxScaleOnAxis(),this}translate(e){return this.center.add(e),this}expandByPoint(e){if(this.isEmpty())return this.center.copy(e),this.radius=0,this;qr.subVectors(e,this.center);let t=qr.lengthSq();if(t>this.radius*this.radius){let i=Math.sqrt(t),r=(i-this.radius)*.5;this.center.addScaledVector(qr,r/i),this.radius+=r}return this}union(e){return e.isEmpty()?this:this.isEmpty()?(this.copy(e),this):(this.center.equals(e.center)===!0?this.radius=Math.max(this.radius,e.radius):(qn.subVectors(e.center,this.center).setLength(e.radius),this.expandByPoint(qr.copy(e.center).add(qn)),this.expandByPoint(qr.copy(e.center).sub(qn))),this)}equals(e){return e.center.equals(this.center)&&e.radius===this.radius}clone(){return new this.constructor().copy(this)}toJSON(){return{radius:this.radius,center:this.center.toArray()}}fromJSON(e){return this.radius=e.radius,this.center.fromArray(e.center),this}},$c=0,ni=new xt,Zn=new oi,Tr=new F,ei=new Ar,Zr=new Ar,Bt=new F,Jt=class fh extends pr{constructor(){super(),this.isBufferGeometry=!0,Object.defineProperty(this,"id",{value:$c++}),this.uuid=kr(),this.name="",this.type="BufferGeometry",this.index=null,this.indirect=null,this.indirectOffset=0,this.attributes={},this.morphAttributes={},this.morphTargetsRelative=!1,this.groups=[],this.boundingBox=null,this.boundingSphere=null,this.drawRange={start:0,count:1/0},this.userData={},this._transformed=!1}getIndex(){return this.index}setIndex(t){return Array.isArray(t)?this.index=new(Ic(t)?Ah:ph)(t,1):this.index=t,this}setIndirect(t,i=0){return this.indirect=t,this.indirectOffset=i,this}getIndirect(){return this.indirect}getAttribute(t){return this.attributes[t]}setAttribute(t,i){return this.attributes[t]=i,this}deleteAttribute(t){return delete this.attributes[t],this}hasAttribute(t){return this.attributes[t]!==void 0}addGroup(t,i,r=0){this.groups.push({start:t,count:i,materialIndex:r})}clearGroups(){this.groups=[]}setDrawRange(t,i){this.drawRange.start=t,this.drawRange.count=i}applyMatrix4(t){let i=this.attributes.position;i!==void 0&&(i.applyMatrix4(t),i.needsUpdate=!0);let r=this.attributes.normal;if(r!==void 0){let n=new et().getNormalMatrix(t);r.applyNormalMatrix(n),r.needsUpdate=!0}let a=this.attributes.tangent;return a!==void 0&&(a.transformDirection(t),a.needsUpdate=!0),this.boundingBox!==null&&this.computeBoundingBox(),this.boundingSphere!==null&&this.computeBoundingSphere(),this._transformed=!0,this}applyQuaternion(t){return ni.makeRotationFromQuaternion(t),this.applyMatrix4(ni),this}rotateX(t){return ni.makeRotationX(t),this.applyMatrix4(ni),this}rotateY(t){return ni.makeRotationY(t),this.applyMatrix4(ni),this}rotateZ(t){return ni.makeRotationZ(t),this.applyMatrix4(ni),this}translate(t,i,r){return ni.makeTranslation(t,i,r),this.applyMatrix4(ni),this}scale(t,i,r){return ni.makeScale(t,i,r),this.applyMatrix4(ni),this}lookAt(t){return Zn.lookAt(t),Zn.updateMatrix(),this.applyMatrix4(Zn.matrix),this}center(){return this.computeBoundingBox(),this.boundingBox.getCenter(Tr).negate(),this.translate(Tr.x,Tr.y,Tr.z),this}setFromPoints(t){let i=this.getAttribute("position");if(i===void 0){let r=[];for(let a=0,n=t.length;a<n;a++){let s=t[a];r.push(s.x,s.y,s.z||0)}this.setAttribute("position",new St(r,3))}else{let r=Math.min(t.length,i.count);for(let a=0;a<r;a++){let n=t[a];i.setXYZ(a,n.x,n.y,n.z||0)}t.length>i.count&&Qe("BufferGeometry: Buffer size too small for points data. Use .dispose() and create a new geometry."),i.needsUpdate=!0}return this}computeBoundingBox(){this.boundingBox===null&&(this.boundingBox=new Ar);let t=this.attributes.position,i=this.morphAttributes.position;if(t&&t.isGLBufferAttribute){Xe("BufferGeometry.computeBoundingBox(): GLBufferAttribute requires a manual bounding box.",this),this.boundingBox.set(new F(-1/0,-1/0,-1/0),new F(1/0,1/0,1/0));return}if(t!==void 0){if(this.boundingBox.setFromBufferAttribute(t),i)for(let r=0,a=i.length;r<a;r++){let n=i[r];ei.setFromBufferAttribute(n),this.morphTargetsRelative?(Bt.addVectors(this.boundingBox.min,ei.min),this.boundingBox.expandByPoint(Bt),Bt.addVectors(this.boundingBox.max,ei.max),this.boundingBox.expandByPoint(Bt)):(this.boundingBox.expandByPoint(ei.min),this.boundingBox.expandByPoint(ei.max))}}else this.boundingBox.makeEmpty();(isNaN(this.boundingBox.min.x)||isNaN(this.boundingBox.min.y)||isNaN(this.boundingBox.min.z))&&Xe('BufferGeometry.computeBoundingBox(): Computed min/max have NaN values. The "position" attribute is likely to have NaN values.',this)}computeBoundingSphere(){this.boundingSphere===null&&(this.boundingSphere=new ya);let t=this.attributes.position,i=this.morphAttributes.position;if(t&&t.isGLBufferAttribute){Xe("BufferGeometry.computeBoundingSphere(): GLBufferAttribute requires a manual bounding sphere.",this),this.boundingSphere.set(new F,1/0);return}if(t){let r=this.boundingSphere.center;if(ei.setFromBufferAttribute(t),i)for(let n=0,s=i.length;n<s;n++){let o=i[n];Zr.setFromBufferAttribute(o),this.morphTargetsRelative?(Bt.addVectors(ei.min,Zr.min),ei.expandByPoint(Bt),Bt.addVectors(ei.max,Zr.max),ei.expandByPoint(Bt)):(ei.expandByPoint(Zr.min),ei.expandByPoint(Zr.max))}ei.getCenter(r);let a=0;for(let n=0,s=t.count;n<s;n++)Bt.fromBufferAttribute(t,n),a=Math.max(a,r.distanceToSquared(Bt));if(i)for(let n=0,s=i.length;n<s;n++){let o=i[n],l=this.morphTargetsRelative;for(let h=0,u=o.count;h<u;h++)Bt.fromBufferAttribute(o,h),l&&(Tr.fromBufferAttribute(t,h),Bt.add(Tr)),a=Math.max(a,r.distanceToSquared(Bt))}this.boundingSphere.radius=Math.sqrt(a),isNaN(this.boundingSphere.radius)&&Xe('BufferGeometry.computeBoundingSphere(): Computed radius is NaN. The "position" attribute is likely to have NaN values.',this)}}computeTangents(){let t=this.index,i=this.attributes;if(t===null||i.position===void 0||i.normal===void 0||i.uv===void 0){Xe("BufferGeometry: .computeTangents() failed. Missing required attributes (index, position, normal or uv)");return}let r=i.position,a=i.normal,n=i.uv,s=this.getAttribute("tangent");(s===void 0||s.count!==r.count)&&(s=new bi(new Float32Array(4*r.count),4),this.setAttribute("tangent",s));let o=[],l=[];for(let m=0;m<r.count;m++)o[m]=new F,l[m]=new F;let h=new F,u=new F,p=new F,c=new _e,A=new _e,_=new _e,M=new F,f=new F;function d(m,S,H){h.fromBufferAttribute(r,m),u.fromBufferAttribute(r,S),p.fromBufferAttribute(r,H),c.fromBufferAttribute(n,m),A.fromBufferAttribute(n,S),_.fromBufferAttribute(n,H),u.sub(h),p.sub(h),A.sub(c),_.sub(c);let I=1/(A.x*_.y-_.x*A.y);isFinite(I)&&(M.copy(u).multiplyScalar(_.y).addScaledVector(p,-A.y).multiplyScalar(I),f.copy(p).multiplyScalar(A.x).addScaledVector(u,-_.x).multiplyScalar(I),o[m].add(M),o[S].add(M),o[H].add(M),l[m].add(f),l[S].add(f),l[H].add(f))}let w=this.groups;w.length===0&&(w=[{start:0,count:t.count}]);for(let m=0,S=w.length;m<S;++m){let H=w[m],I=H.start,L=H.count;for(let Q=I,D=I+L;Q<D;Q+=3)d(t.getX(Q+0),t.getX(Q+1),t.getX(Q+2))}let b=new F,x=new F,E=new F,T=new F;function C(m){E.fromBufferAttribute(a,m),T.copy(E);let S=o[m];b.copy(S),b.sub(E.multiplyScalar(E.dot(S))).normalize(),x.crossVectors(T,S);let H=x.dot(l[m])<0?-1:1;s.setXYZW(m,b.x,b.y,b.z,H)}for(let m=0,S=w.length;m<S;++m){let H=w[m],I=H.start,L=H.count;for(let Q=I,D=I+L;Q<D;Q+=3)C(t.getX(Q+0)),C(t.getX(Q+1)),C(t.getX(Q+2))}this._transformed=!0}computeVertexNormals(){let t=this.index,i=this.getAttribute("position");if(i!==void 0){let r=this.getAttribute("normal");if(r===void 0||r.count!==i.count)r=new bi(new Float32Array(i.count*3),3),this.setAttribute("normal",r);else for(let c=0,A=r.count;c<A;c++)r.setXYZ(c,0,0,0);let a=new F,n=new F,s=new F,o=new F,l=new F,h=new F,u=new F,p=new F;if(t)for(let c=0,A=t.count;c<A;c+=3){let _=t.getX(c+0),M=t.getX(c+1),f=t.getX(c+2);a.fromBufferAttribute(i,_),n.fromBufferAttribute(i,M),s.fromBufferAttribute(i,f),u.subVectors(s,n),p.subVectors(a,n),u.cross(p),o.fromBufferAttribute(r,_),l.fromBufferAttribute(r,M),h.fromBufferAttribute(r,f),o.add(u),l.add(u),h.add(u),r.setXYZ(_,o.x,o.y,o.z),r.setXYZ(M,l.x,l.y,l.z),r.setXYZ(f,h.x,h.y,h.z)}else for(let c=0,A=i.count;c<A;c+=3)a.fromBufferAttribute(i,c+0),n.fromBufferAttribute(i,c+1),s.fromBufferAttribute(i,c+2),u.subVectors(s,n),p.subVectors(a,n),u.cross(p),r.setXYZ(c+0,u.x,u.y,u.z),r.setXYZ(c+1,u.x,u.y,u.z),r.setXYZ(c+2,u.x,u.y,u.z);this.normalizeNormals(),r.needsUpdate=!0}}normalizeNormals(){let t=this.attributes.normal;for(let i=0,r=t.count;i<r;i++)Bt.fromBufferAttribute(t,i),Bt.normalize(),t.setXYZ(i,Bt.x,Bt.y,Bt.z)}toNonIndexed(){function t(o,l){let h=o.array,u=o.itemSize,p=o.normalized,c=new h.constructor(l.length*u),A=0,_=0;for(let M=0,f=l.length;M<f;M++){o.isInterleavedBufferAttribute?A=l[M]*o.data.stride+o.offset:A=l[M]*u;for(let d=0;d<u;d++)c[_++]=h[A++]}return new bi(c,u,p)}if(this.index===null)return Qe("BufferGeometry.toNonIndexed(): BufferGeometry is already non-indexed."),this;let i=new fh,r=this.index.array,a=this.attributes;for(let o in a){let l=a[o],h=t(l,r);i.setAttribute(o,h)}let n=this.morphAttributes;for(let o in n){let l=[],h=n[o];for(let u=0,p=h.length;u<p;u++){let c=h[u],A=t(c,r);l.push(A)}i.morphAttributes[o]=l}i.morphTargetsRelative=this.morphTargetsRelative;let s=this.groups;for(let o=0,l=s.length;o<l;o++){let h=s[o];i.addGroup(h.start,h.count,h.materialIndex)}return i}toJSON(){let t={metadata:{version:4.7,type:"BufferGeometry",generator:"BufferGeometry.toJSON"}};if(t.uuid=this.uuid,t.type=this.parameters!==void 0&&this._transformed===!0?"BufferGeometry":this.type,t.name=this.name,Object.keys(this.userData).length>0&&(t.userData=this.userData),this.parameters!==void 0&&this._transformed!==!0){let l=this.parameters;for(let h in l)l[h]!==void 0&&(t[h]=l[h]);return t}t.data={attributes:{}};let i=this.index;i!==null&&(t.data.index={type:i.array.constructor.name,array:Array.prototype.slice.call(i.array)});let r=this.attributes;for(let l in r){let h=r[l];t.data.attributes[l]=h.toJSON(t.data)}let a={},n=!1;for(let l in this.morphAttributes){let h=this.morphAttributes[l],u=[];for(let p=0,c=h.length;p<c;p++){let A=h[p];u.push(A.toJSON(t.data))}u.length>0&&(a[l]=u,n=!0)}n&&(t.data.morphAttributes=a,t.data.morphTargetsRelative=this.morphTargetsRelative);let s=this.groups;s.length>0&&(t.data.groups=JSON.parse(JSON.stringify(s)));let o=this.boundingSphere;return o!==null&&(t.data.boundingSphere=o.toJSON()),t}clone(){return new this.constructor().copy(this)}copy(t){this.index=null,this.attributes={},this.morphAttributes={},this.groups=[],this.boundingBox=null,this.boundingSphere=null;let i={};this.name=t.name;let r=t.index;r!==null&&this.setIndex(r.clone());let a=t.attributes;for(let h in a){let u=a[h];this.setAttribute(h,u.clone(i))}let n=t.morphAttributes;for(let h in n){let u=[],p=n[h];for(let c=0,A=p.length;c<A;c++)u.push(p[c].clone(i));this.morphAttributes[h]=u}this.morphTargetsRelative=t.morphTargetsRelative;let s=t.groups;for(let h=0,u=s.length;h<u;h++){let p=s[h];this.addGroup(p.start,p.count,p.materialIndex)}let o=t.boundingBox;o!==null&&(this.boundingBox=o.clone());let l=t.boundingSphere;return l!==null&&(this.boundingSphere=l.clone()),this.drawRange.start=t.drawRange.start,this.drawRange.count=t.drawRange.count,this.userData=t.userData,this._transformed=t._transformed,this}dispose(){this.dispatchEvent({type:"dispose"})}},$n=new F,eu=new F,tu=new et,Ji=class{constructor(e=new F(1,0,0),t=0){this.isPlane=!0,this.normal=e,this.constant=t}set(e,t){return this.normal.copy(e),this.constant=t,this}setComponents(e,t,i,r){return this.normal.set(e,t,i),this.constant=r,this}setFromNormalAndCoplanarPoint(e,t){return this.normal.copy(e),this.constant=-t.dot(this.normal),this}setFromCoplanarPoints(e,t,i){let r=$n.subVectors(i,t).cross(eu.subVectors(e,t)).normalize();return this.setFromNormalAndCoplanarPoint(r,e),this}copy(e){return this.normal.copy(e.normal),this.constant=e.constant,this}normalize(){let e=1/this.normal.length();return this.normal.multiplyScalar(e),this.constant*=e,this}negate(){return this.constant*=-1,this.normal.negate(),this}distanceToPoint(e){return this.normal.dot(e)+this.constant}distanceToSphere(e){return this.distanceToPoint(e.center)-e.radius}projectPoint(e,t){return t.copy(e).addScaledVector(this.normal,-this.distanceToPoint(e))}intersectLine(e,t,i=!0){let r=e.delta($n),a=this.normal.dot(r);if(a===0)return this.distanceToPoint(e.start)===0?t.copy(e.start):null;let n=-(e.start.dot(this.normal)+this.constant)/a;return i===!0&&(n<0||n>1)?null:t.copy(e.start).addScaledVector(r,n)}intersectsLine(e){let t=this.distanceToPoint(e.start),i=this.distanceToPoint(e.end);return t<0&&i>0||i<0&&t>0}intersectsBox(e){return e.intersectsPlane(this)}intersectsSphere(e){return e.intersectsPlane(this)}coplanarPoint(e){return e.copy(this.normal).multiplyScalar(-this.constant)}applyMatrix4(e,t){let i=t||tu.getNormalMatrix(e),r=this.coplanarPoint($n).applyMatrix4(e),a=this.normal.applyMatrix3(i).normalize();return this.constant=-r.dot(a),this}translate(e){return this.constant-=e.dot(this.normal),this}equals(e){return e.normal.equals(this.normal)&&e.constant===this.constant}clone(){return new this.constructor().copy(this)}toJSON(){return{normal:this.normal.toArray(),constant:this.constant}}fromJSON(e){return this.normal.fromArray(e.normal),this.constant=e.constant,this}},iu=0,Ea=class extends pr{constructor(){super(),this.isMaterial=!0,Object.defineProperty(this,"id",{value:iu++}),this.uuid=kr(),this.name="",this.type="Material",this.blending=ca,this.side=hr,this.vertexColors=!1,this.opacity=1,this.transparent=!1,this.alphaHash=!1,this.blendSrc=zl,this.blendDst=Gl,this.blendEquation=Ir,this.blendSrcAlpha=null,this.blendDstAlpha=null,this.blendEquationAlpha=null,this.blendColor=new Ze(0,0,0),this.blendAlpha=0,this.depthFunc=Aa,this.depthTest=!0,this.depthWrite=!0,this.stencilWriteMask=255,this.stencilFunc=Ec,this.stencilRef=0,this.stencilFuncMask=255,this.stencilFail=In,this.stencilZFail=In,this.stencilZPass=In,this.stencilWrite=!1,this.clippingPlanes=null,this.clipIntersection=!1,this.clipShadows=!1,this.shadowSide=null,this.colorWrite=!0,this.precision=null,this.polygonOffset=!1,this.polygonOffsetFactor=0,this.polygonOffsetUnits=0,this.dithering=!1,this.alphaToCoverage=!1,this.premultipliedAlpha=!1,this.forceSinglePass=!1,this.allowOverride=!0,this.visible=!0,this.toneMapped=!0,this.userData={},this.version=0,this._alphaTest=0}get alphaTest(){return this._alphaTest}set alphaTest(e){this._alphaTest>0!=e>0&&this.version++,this._alphaTest=e}onBeforeRender(){}onBeforeCompile(){}customProgramCacheKey(){return this.onBeforeCompile.toString()}setValues(e){if(e!==void 0)for(let t in e){let i=e[t];if(i===void 0){Qe(`Material: parameter '${t}' has value of undefined.`);continue}let r=this[t];if(r===void 0){Qe(`Material: '${t}' is not a property of THREE.${this.type}.`);continue}r&&r.isColor?r.set(i):r&&r.isVector2&&i&&i.isVector2||r&&r.isEuler&&i&&i.isEuler||r&&r.isVector3&&i&&i.isVector3?r.copy(i):this[t]=i}}toJSON(e){let t=e===void 0||typeof e=="string";t&&(e={textures:{},images:{}});let i={metadata:{version:4.7,type:"Material",generator:"Material.toJSON"}};i.uuid=this.uuid,i.type=this.type,i.blending=this.blending,i.side=this.side,i.shadowSide=this.shadowSide,i.vertexColors=this.vertexColors,i.opacity=this.opacity,i.transparent=this.transparent,i.blendSrc=this.blendSrc,i.blendDst=this.blendDst,i.blendEquation=this.blendEquation,i.blendSrcAlpha=this.blendSrcAlpha,i.blendDstAlpha=this.blendDstAlpha,i.blendEquationAlpha=this.blendEquationAlpha,i.blendColor=this.blendColor.getHex(),i.blendAlpha=this.blendAlpha,i.depthFunc=this.depthFunc,i.depthTest=this.depthTest,i.depthWrite=this.depthWrite,i.colorWrite=this.colorWrite,i.clipIntersection=this.clipIntersection,i.clipShadows=this.clipShadows,i.stencilWriteMask=this.stencilWriteMask,i.stencilFunc=this.stencilFunc,i.stencilRef=this.stencilRef,i.stencilFuncMask=this.stencilFuncMask,i.stencilFail=this.stencilFail,i.stencilZFail=this.stencilZFail,i.stencilZPass=this.stencilZPass,i.stencilWrite=this.stencilWrite,i.polygonOffset=this.polygonOffset,i.polygonOffsetFactor=this.polygonOffsetFactor,i.polygonOffsetUnits=this.polygonOffsetUnits,i.dithering=this.dithering,i.alphaTest=this.alphaTest,i.alphaHash=this.alphaHash,i.alphaToCoverage=this.alphaToCoverage,i.premultipliedAlpha=this.premultipliedAlpha,i.forceSinglePass=this.forceSinglePass,i.allowOverride=this.allowOverride,i.visible=this.visible,i.toneMapped=this.toneMapped,i.name=this.name,this.color&&this.color.isColor&&(i.color=this.color.getHex()),this.roughness!==void 0&&(i.roughness=this.roughness),this.metalness!==void 0&&(i.metalness=this.metalness),this.sheen!==void 0&&(i.sheen=this.sheen),this.sheenColor&&this.sheenColor.isColor&&(i.sheenColor=this.sheenColor.getHex()),this.sheenRoughness!==void 0&&(i.sheenRoughness=this.sheenRoughness),this.emissive&&this.emissive.isColor&&(i.emissive=this.emissive.getHex()),this.emissiveIntensity!==void 0&&(i.emissiveIntensity=this.emissiveIntensity),this.specular&&this.specular.isColor&&(i.specular=this.specular.getHex()),this.specularIntensity!==void 0&&(i.specularIntensity=this.specularIntensity),this.specularColor&&this.specularColor.isColor&&(i.specularColor=this.specularColor.getHex()),this.shininess!==void 0&&(i.shininess=this.shininess),this.clearcoat!==void 0&&(i.clearcoat=this.clearcoat),this.clearcoatRoughness!==void 0&&(i.clearcoatRoughness=this.clearcoatRoughness),this.clearcoatMap&&this.clearcoatMap.isTexture&&(i.clearcoatMap=this.clearcoatMap.toJSON(e).uuid),this.clearcoatRoughnessMap&&this.clearcoatRoughnessMap.isTexture&&(i.clearcoatRoughnessMap=this.clearcoatRoughnessMap.toJSON(e).uuid),this.clearcoatNormalMap&&this.clearcoatNormalMap.isTexture&&(i.clearcoatNormalMap=this.clearcoatNormalMap.toJSON(e).uuid,i.clearcoatNormalScale=this.clearcoatNormalScale.toArray()),this.sheenColorMap&&this.sheenColorMap.isTexture&&(i.sheenColorMap=this.sheenColorMap.toJSON(e).uuid),this.sheenRoughnessMap&&this.sheenRoughnessMap.isTexture&&(i.sheenRoughnessMap=this.sheenRoughnessMap.toJSON(e).uuid),this.dispersion!==void 0&&(i.dispersion=this.dispersion),this.retroreflectivity!==void 0&&(i.retroreflectivity=this.retroreflectivity),this.iridescence!==void 0&&(i.iridescence=this.iridescence),this.iridescenceIOR!==void 0&&(i.iridescenceIOR=this.iridescenceIOR),this.iridescenceThicknessRange!==void 0&&(i.iridescenceThicknessRange=this.iridescenceThicknessRange),this.iridescenceMap&&this.iridescenceMap.isTexture&&(i.iridescenceMap=this.iridescenceMap.toJSON(e).uuid),this.iridescenceThicknessMap&&this.iridescenceThicknessMap.isTexture&&(i.iridescenceThicknessMap=this.iridescenceThicknessMap.toJSON(e).uuid),this.anisotropy!==void 0&&(i.anisotropy=this.anisotropy),this.anisotropyRotation!==void 0&&(i.anisotropyRotation=this.anisotropyRotation),this.anisotropyMap&&this.anisotropyMap.isTexture&&(i.anisotropyMap=this.anisotropyMap.toJSON(e).uuid),this.map&&this.map.isTexture&&(i.map=this.map.toJSON(e).uuid),this.matcap&&this.matcap.isTexture&&(i.matcap=this.matcap.toJSON(e).uuid),this.alphaMap&&this.alphaMap.isTexture&&(i.alphaMap=this.alphaMap.toJSON(e).uuid),this.lightMap&&this.lightMap.isTexture&&(i.lightMap=this.lightMap.toJSON(e).uuid,i.lightMapIntensity=this.lightMapIntensity),this.aoMap&&this.aoMap.isTexture&&(i.aoMap=this.aoMap.toJSON(e).uuid,i.aoMapIntensity=this.aoMapIntensity),this.bumpMap&&this.bumpMap.isTexture&&(i.bumpMap=this.bumpMap.toJSON(e).uuid,i.bumpScale=this.bumpScale),this.normalMap&&this.normalMap.isTexture&&(i.normalMap=this.normalMap.toJSON(e).uuid,i.normalMapType=this.normalMapType,i.normalScale=this.normalScale.toArray()),this.displacementMap&&this.displacementMap.isTexture&&(i.displacementMap=this.displacementMap.toJSON(e).uuid,i.displacementScale=this.displacementScale,i.displacementBias=this.displacementBias),this.roughnessMap&&this.roughnessMap.isTexture&&(i.roughnessMap=this.roughnessMap.toJSON(e).uuid),this.metalnessMap&&this.metalnessMap.isTexture&&(i.metalnessMap=this.metalnessMap.toJSON(e).uuid),this.emissiveMap&&this.emissiveMap.isTexture&&(i.emissiveMap=this.emissiveMap.toJSON(e).uuid),this.specularMap&&this.specularMap.isTexture&&(i.specularMap=this.specularMap.toJSON(e).uuid),this.specularIntensityMap&&this.specularIntensityMap.isTexture&&(i.specularIntensityMap=this.specularIntensityMap.toJSON(e).uuid),this.specularColorMap&&this.specularColorMap.isTexture&&(i.specularColorMap=this.specularColorMap.toJSON(e).uuid),this.envMap&&this.envMap.isTexture&&(i.envMap=this.envMap.toJSON(e).uuid,this.combine!==void 0&&(i.combine=this.combine)),this.envMapRotation!==void 0&&(i.envMapRotation=this.envMapRotation.toArray()),this.envMapIntensity!==void 0&&(i.envMapIntensity=this.envMapIntensity),this.reflectivity!==void 0&&(i.reflectivity=this.reflectivity),this.refractionRatio!==void 0&&(i.refractionRatio=this.refractionRatio),this.gradientMap&&this.gradientMap.isTexture&&(i.gradientMap=this.gradientMap.toJSON(e).uuid),this.transmission!==void 0&&(i.transmission=this.transmission),this.transmissionMap&&this.transmissionMap.isTexture&&(i.transmissionMap=this.transmissionMap.toJSON(e).uuid),this.thickness!==void 0&&(i.thickness=this.thickness),this.thicknessMap&&this.thicknessMap.isTexture&&(i.thicknessMap=this.thicknessMap.toJSON(e).uuid),this.attenuationDistance!==void 0&&(i.attenuationDistance=this.attenuationDistance),this.attenuationColor!==void 0&&(i.attenuationColor=this.attenuationColor.getHex()),this.size!==void 0&&(i.size=this.size),this.sizeAttenuation!==void 0&&(i.sizeAttenuation=this.sizeAttenuation),Array.isArray(this.clippingPlanes)&&this.clippingPlanes.length>0&&(i.clippingPlanes=this.clippingPlanes.map(a=>a.toJSON())),this.rotation!==void 0&&(i.rotation=this.rotation),this.depthPacking!==void 0&&(i.depthPacking=this.depthPacking),this.linewidth!==void 0&&(i.linewidth=this.linewidth),this.linecap!==void 0&&(i.linecap=this.linecap),this.linejoin!==void 0&&(i.linejoin=this.linejoin),this.dashSize!==void 0&&(i.dashSize=this.dashSize),this.gapSize!==void 0&&(i.gapSize=this.gapSize),this.scale!==void 0&&(i.scale=this.scale),this.wireframe!==void 0&&(i.wireframe=this.wireframe),this.wireframeLinewidth!==void 0&&(i.wireframeLinewidth=this.wireframeLinewidth),this.wireframeLinecap!==void 0&&(i.wireframeLinecap=this.wireframeLinecap),this.wireframeLinejoin!==void 0&&(i.wireframeLinejoin=this.wireframeLinejoin),this.flatShading!==void 0&&(i.flatShading=this.flatShading),this.fog!==void 0&&(i.fog=this.fog),Object.keys(this.userData).length>0&&(i.userData=this.userData);function r(a){let n=[];for(let s in a){let o=a[s];delete o.metadata,n.push(o)}return n}if(t){let a=r(e.textures),n=r(e.images);a.length>0&&(i.textures=a),n.length>0&&(i.images=n)}return i}fromJSON(e,t){if(e.uuid!==void 0&&(this.uuid=e.uuid),e.name!==void 0&&(this.name=e.name),e.color!==void 0&&this.color!==void 0&&this.color.setHex(e.color),e.roughness!==void 0&&(this.roughness=e.roughness),e.metalness!==void 0&&(this.metalness=e.metalness),e.sheen!==void 0&&(this.sheen=e.sheen),e.sheenColor!==void 0&&(this.sheenColor=new Ze().setHex(e.sheenColor)),e.sheenRoughness!==void 0&&(this.sheenRoughness=e.sheenRoughness),e.emissive!==void 0&&this.emissive!==void 0&&this.emissive.setHex(e.emissive),e.specular!==void 0&&this.specular!==void 0&&this.specular.setHex(e.specular),e.specularIntensity!==void 0&&(this.specularIntensity=e.specularIntensity),e.specularColor!==void 0&&this.specularColor!==void 0&&this.specularColor.setHex(e.specularColor),e.shininess!==void 0&&(this.shininess=e.shininess),e.clearcoat!==void 0&&(this.clearcoat=e.clearcoat),e.clearcoatRoughness!==void 0&&(this.clearcoatRoughness=e.clearcoatRoughness),e.dispersion!==void 0&&(this.dispersion=e.dispersion),e.retroreflectivity!==void 0&&(this.retroreflectivity=e.retroreflectivity),e.iridescence!==void 0&&(this.iridescence=e.iridescence),e.iridescenceIOR!==void 0&&(this.iridescenceIOR=e.iridescenceIOR),e.iridescenceThicknessRange!==void 0&&(this.iridescenceThicknessRange=e.iridescenceThicknessRange),e.transmission!==void 0&&(this.transmission=e.transmission),e.thickness!==void 0&&(this.thickness=e.thickness),e.attenuationDistance!==void 0&&(this.attenuationDistance=e.attenuationDistance),e.attenuationColor!==void 0&&this.attenuationColor!==void 0&&this.attenuationColor.setHex(e.attenuationColor),e.anisotropy!==void 0&&(this.anisotropy=e.anisotropy),e.anisotropyRotation!==void 0&&(this.anisotropyRotation=e.anisotropyRotation),e.fog!==void 0&&(this.fog=e.fog),e.flatShading!==void 0&&(this.flatShading=e.flatShading),e.blending!==void 0&&(this.blending=e.blending),e.combine!==void 0&&(this.combine=e.combine),e.side!==void 0&&(this.side=e.side),e.shadowSide!==void 0&&(this.shadowSide=e.shadowSide),e.opacity!==void 0&&(this.opacity=e.opacity),e.transparent!==void 0&&(this.transparent=e.transparent),e.alphaTest!==void 0&&(this.alphaTest=e.alphaTest),e.alphaHash!==void 0&&(this.alphaHash=e.alphaHash),e.depthFunc!==void 0&&(this.depthFunc=e.depthFunc),e.depthTest!==void 0&&(this.depthTest=e.depthTest),e.depthWrite!==void 0&&(this.depthWrite=e.depthWrite),e.colorWrite!==void 0&&(this.colorWrite=e.colorWrite),e.clippingPlanes!==void 0&&(this.clippingPlanes=e.clippingPlanes.map(i=>new Ji().fromJSON(i))),e.clipIntersection!==void 0&&(this.clipIntersection=e.clipIntersection),e.clipShadows!==void 0&&(this.clipShadows=e.clipShadows),e.depthPacking!==void 0&&(this.depthPacking=e.depthPacking),e.blendSrc!==void 0&&(this.blendSrc=e.blendSrc),e.blendDst!==void 0&&(this.blendDst=e.blendDst),e.blendEquation!==void 0&&(this.blendEquation=e.blendEquation),e.blendSrcAlpha!==void 0&&(this.blendSrcAlpha=e.blendSrcAlpha),e.blendDstAlpha!==void 0&&(this.blendDstAlpha=e.blendDstAlpha),e.blendEquationAlpha!==void 0&&(this.blendEquationAlpha=e.blendEquationAlpha),e.blendColor!==void 0&&this.blendColor!==void 0&&this.blendColor.setHex(e.blendColor),e.blendAlpha!==void 0&&(this.blendAlpha=e.blendAlpha),e.stencilWriteMask!==void 0&&(this.stencilWriteMask=e.stencilWriteMask),e.stencilFunc!==void 0&&(this.stencilFunc=e.stencilFunc),e.stencilRef!==void 0&&(this.stencilRef=e.stencilRef),e.stencilFuncMask!==void 0&&(this.stencilFuncMask=e.stencilFuncMask),e.stencilFail!==void 0&&(this.stencilFail=e.stencilFail),e.stencilZFail!==void 0&&(this.stencilZFail=e.stencilZFail),e.stencilZPass!==void 0&&(this.stencilZPass=e.stencilZPass),e.stencilWrite!==void 0&&(this.stencilWrite=e.stencilWrite),e.wireframe!==void 0&&(this.wireframe=e.wireframe),e.wireframeLinewidth!==void 0&&(this.wireframeLinewidth=e.wireframeLinewidth),e.wireframeLinecap!==void 0&&(this.wireframeLinecap=e.wireframeLinecap),e.wireframeLinejoin!==void 0&&(this.wireframeLinejoin=e.wireframeLinejoin),e.rotation!==void 0&&(this.rotation=e.rotation),e.linewidth!==void 0&&(this.linewidth=e.linewidth),e.linecap!==void 0&&(this.linecap=e.linecap),e.linejoin!==void 0&&(this.linejoin=e.linejoin),e.dashSize!==void 0&&(this.dashSize=e.dashSize),e.gapSize!==void 0&&(this.gapSize=e.gapSize),e.scale!==void 0&&(this.scale=e.scale),e.polygonOffset!==void 0&&(this.polygonOffset=e.polygonOffset),e.polygonOffsetFactor!==void 0&&(this.polygonOffsetFactor=e.polygonOffsetFactor),e.polygonOffsetUnits!==void 0&&(this.polygonOffsetUnits=e.polygonOffsetUnits),e.dithering!==void 0&&(this.dithering=e.dithering),e.alphaToCoverage!==void 0&&(this.alphaToCoverage=e.alphaToCoverage),e.premultipliedAlpha!==void 0&&(this.premultipliedAlpha=e.premultipliedAlpha),e.forceSinglePass!==void 0&&(this.forceSinglePass=e.forceSinglePass),e.allowOverride!==void 0&&(this.allowOverride=e.allowOverride),e.visible!==void 0&&(this.visible=e.visible),e.toneMapped!==void 0&&(this.toneMapped=e.toneMapped),e.userData!==void 0&&(this.userData=e.userData),e.vertexColors!==void 0&&(typeof e.vertexColors=="number"?this.vertexColors=e.vertexColors>0:this.vertexColors=e.vertexColors),e.size!==void 0&&(this.size=e.size),e.sizeAttenuation!==void 0&&(this.sizeAttenuation=e.sizeAttenuation),e.map!==void 0&&(this.map=t[e.map]||null),e.matcap!==void 0&&(this.matcap=t[e.matcap]||null),e.alphaMap!==void 0&&(this.alphaMap=t[e.alphaMap]||null),e.bumpMap!==void 0&&(this.bumpMap=t[e.bumpMap]||null),e.bumpScale!==void 0&&(this.bumpScale=e.bumpScale),e.normalMap!==void 0&&(this.normalMap=t[e.normalMap]||null),e.normalMapType!==void 0&&(this.normalMapType=e.normalMapType),e.normalScale!==void 0){let i=e.normalScale;Array.isArray(i)===!1&&(i=[i,i]),this.normalScale=new _e().fromArray(i)}return e.displacementMap!==void 0&&(this.displacementMap=t[e.displacementMap]||null),e.displacementScale!==void 0&&(this.displacementScale=e.displacementScale),e.displacementBias!==void 0&&(this.displacementBias=e.displacementBias),e.roughnessMap!==void 0&&(this.roughnessMap=t[e.roughnessMap]||null),e.metalnessMap!==void 0&&(this.metalnessMap=t[e.metalnessMap]||null),e.emissiveMap!==void 0&&(this.emissiveMap=t[e.emissiveMap]||null),e.emissiveIntensity!==void 0&&(this.emissiveIntensity=e.emissiveIntensity),e.specularMap!==void 0&&(this.specularMap=t[e.specularMap]||null),e.specularIntensityMap!==void 0&&(this.specularIntensityMap=t[e.specularIntensityMap]||null),e.specularColorMap!==void 0&&(this.specularColorMap=t[e.specularColorMap]||null),e.envMap!==void 0&&(this.envMap=t[e.envMap]||null),e.envMapRotation!==void 0&&this.envMapRotation.fromArray(e.envMapRotation),e.envMapIntensity!==void 0&&(this.envMapIntensity=e.envMapIntensity),e.reflectivity!==void 0&&(this.reflectivity=e.reflectivity),e.refractionRatio!==void 0&&(this.refractionRatio=e.refractionRatio),e.lightMap!==void 0&&(this.lightMap=t[e.lightMap]||null),e.lightMapIntensity!==void 0&&(this.lightMapIntensity=e.lightMapIntensity),e.aoMap!==void 0&&(this.aoMap=t[e.aoMap]||null),e.aoMapIntensity!==void 0&&(this.aoMapIntensity=e.aoMapIntensity),e.gradientMap!==void 0&&(this.gradientMap=t[e.gradientMap]||null),e.clearcoatMap!==void 0&&(this.clearcoatMap=t[e.clearcoatMap]||null),e.clearcoatRoughnessMap!==void 0&&(this.clearcoatRoughnessMap=t[e.clearcoatRoughnessMap]||null),e.clearcoatNormalMap!==void 0&&(this.clearcoatNormalMap=t[e.clearcoatNormalMap]||null),e.clearcoatNormalScale!==void 0&&(this.clearcoatNormalScale=new _e().fromArray(e.clearcoatNormalScale)),e.iridescenceMap!==void 0&&(this.iridescenceMap=t[e.iridescenceMap]||null),e.iridescenceThicknessMap!==void 0&&(this.iridescenceThicknessMap=t[e.iridescenceThicknessMap]||null),e.transmissionMap!==void 0&&(this.transmissionMap=t[e.transmissionMap]||null),e.thicknessMap!==void 0&&(this.thicknessMap=t[e.thicknessMap]||null),e.anisotropyMap!==void 0&&(this.anisotropyMap=t[e.anisotropyMap]||null),e.sheenColorMap!==void 0&&(this.sheenColorMap=t[e.sheenColorMap]||null),e.sheenRoughnessMap!==void 0&&(this.sheenRoughnessMap=t[e.sheenRoughnessMap]||null),this}clone(){return new this.constructor().copy(this)}copy(e){this.name=e.name,this.blending=e.blending,this.side=e.side,this.vertexColors=e.vertexColors,this.opacity=e.opacity,this.transparent=e.transparent,this.blendSrc=e.blendSrc,this.blendDst=e.blendDst,this.blendEquation=e.blendEquation,this.blendSrcAlpha=e.blendSrcAlpha,this.blendDstAlpha=e.blendDstAlpha,this.blendEquationAlpha=e.blendEquationAlpha,this.blendColor.copy(e.blendColor),this.blendAlpha=e.blendAlpha,this.depthFunc=e.depthFunc,this.depthTest=e.depthTest,this.depthWrite=e.depthWrite,this.stencilWriteMask=e.stencilWriteMask,this.stencilFunc=e.stencilFunc,this.stencilRef=e.stencilRef,this.stencilFuncMask=e.stencilFuncMask,this.stencilFail=e.stencilFail,this.stencilZFail=e.stencilZFail,this.stencilZPass=e.stencilZPass,this.stencilWrite=e.stencilWrite;let t=e.clippingPlanes,i=null;if(t!==null){let r=t.length;i=new Array(r);for(let a=0;a!==r;++a)i[a]=t[a].clone()}return this.clippingPlanes=i,this.clipIntersection=e.clipIntersection,this.clipShadows=e.clipShadows,this.shadowSide=e.shadowSide,this.colorWrite=e.colorWrite,this.precision=e.precision,this.polygonOffset=e.polygonOffset,this.polygonOffsetFactor=e.polygonOffsetFactor,this.polygonOffsetUnits=e.polygonOffsetUnits,this.dithering=e.dithering,this.alphaTest=e.alphaTest,this.alphaHash=e.alphaHash,this.alphaToCoverage=e.alphaToCoverage,this.premultipliedAlpha=e.premultipliedAlpha,this.forceSinglePass=e.forceSinglePass,this.allowOverride=e.allowOverride,this.visible=e.visible,this.toneMapped=e.toneMapped,this.userData=JSON.parse(JSON.stringify(e.userData)),this}dispose(){this.dispatchEvent({type:"dispose"})}set needsUpdate(e){e===!0&&this.version++}},Oi=new F,es=new F,Ha=new F,za=new F,mh=class{constructor(e=new F,t=new F(0,0,-1)){this.origin=e,this.direction=t}set(e,t){return this.origin.copy(e),this.direction.copy(t),this}copy(e){return this.origin.copy(e.origin),this.direction.copy(e.direction),this}at(e,t){return t.copy(this.origin).addScaledVector(this.direction,e)}lookAt(e){return this.direction.copy(e).sub(this.origin).normalize(),this}recast(e){return this.origin.copy(this.at(e,Oi)),this}closestPointToPoint(e,t){t.subVectors(e,this.origin);let i=t.dot(this.direction);return i<0?t.copy(this.origin):t.copy(this.origin).addScaledVector(this.direction,i)}distanceToPoint(e){return Math.sqrt(this.distanceSqToPoint(e))}distanceSqToPoint(e){let t=Oi.subVectors(e,this.origin).dot(this.direction);return t<0?this.origin.distanceToSquared(e):(Oi.copy(this.origin).addScaledVector(this.direction,t),Oi.distanceToSquared(e))}distanceSqToSegment(e,t,i,r){es.copy(e).add(t).multiplyScalar(.5),Ha.copy(t).sub(e).normalize(),za.copy(this.origin).sub(es);let a=e.distanceTo(t)*.5,n=-this.direction.dot(Ha),s=za.dot(this.direction),o=-za.dot(Ha),l=za.lengthSq(),h=Math.abs(1-n*n),u,p,c,A;if(h>0)if(u=n*o-s,p=n*s-o,A=a*h,u>=0)if(p>=-A)if(p<=A){let _=1/h;u*=_,p*=_,c=u*(u+n*p+2*s)+p*(n*u+p+2*o)+l}else p=a,u=Math.max(0,-(n*p+s)),c=-u*u+p*(p+2*o)+l;else p=-a,u=Math.max(0,-(n*p+s)),c=-u*u+p*(p+2*o)+l;else p<=-A?(u=Math.max(0,-(-n*a+s)),p=u>0?-a:Math.min(Math.max(-a,-o),a),c=-u*u+p*(p+2*o)+l):p<=A?(u=0,p=Math.min(Math.max(-a,-o),a),c=p*(p+2*o)+l):(u=Math.max(0,-(n*a+s)),p=u>0?a:Math.min(Math.max(-a,-o),a),c=-u*u+p*(p+2*o)+l);else p=n>0?-a:a,u=Math.max(0,-(n*p+s)),c=-u*u+p*(p+2*o)+l;return i&&i.copy(this.origin).addScaledVector(this.direction,u),r&&r.copy(es).addScaledVector(Ha,p),c}intersectSphere(e,t){if(e.radius<0)return null;Oi.subVectors(e.center,this.origin);let i=Oi.dot(this.direction),r=Oi.dot(Oi)-i*i,a=e.radius*e.radius;if(r>a)return null;let n=Math.sqrt(a-r),s=i-n,o=i+n;return o<0?null:s<0?this.at(o,t):this.at(s,t)}intersectsSphere(e){return e.radius<0?!1:this.distanceSqToPoint(e.center)<=e.radius*e.radius}distanceToPlane(e){let t=e.normal.dot(this.direction);if(t===0)return e.distanceToPoint(this.origin)===0?0:null;let i=-(this.origin.dot(e.normal)+e.constant)/t;return i>=0?i:null}intersectPlane(e,t){let i=this.distanceToPlane(e);return i===null?null:this.at(i,t)}intersectsPlane(e){let t=e.distanceToPoint(this.origin);return t===0||e.normal.dot(this.direction)*t<0}intersectBox(e,t){let i,r,a,n,s,o,l=1/this.direction.x,h=1/this.direction.y,u=1/this.direction.z,p=this.origin;return l>=0?(i=(e.min.x-p.x)*l,r=(e.max.x-p.x)*l):(i=(e.max.x-p.x)*l,r=(e.min.x-p.x)*l),h>=0?(a=(e.min.y-p.y)*h,n=(e.max.y-p.y)*h):(a=(e.max.y-p.y)*h,n=(e.min.y-p.y)*h),i>n||a>r||((a>i||isNaN(i))&&(i=a),(n<r||isNaN(r))&&(r=n),u>=0?(s=(e.min.z-p.z)*u,o=(e.max.z-p.z)*u):(s=(e.max.z-p.z)*u,o=(e.min.z-p.z)*u),i>o||s>r)||((s>i||i!==i)&&(i=s),(o<r||r!==r)&&(r=o),r<0)?null:this.at(i>=0?i:r,t)}intersectsBox(e){return this.intersectBox(e,Oi)!==null}intersectTriangle(e,t,i,r,a){let n=this.origin,s=this.direction,o=s.x,l=s.y,h=s.z,u=e.x-n.x,p=e.y-n.y,c=e.z-n.z,A=t.x-n.x,_=t.y-n.y,M=t.z-n.z,f=i.x-n.x,d=i.y-n.y,w=i.z-n.z,b=Math.abs(o),x=Math.abs(l),E=Math.abs(h),T,C,m,S,H,I,L,Q,D,O,q,k;if(b>=x&&b>=E?(m=o,I=u,D=A,k=f,o>=0?(T=l,C=h,S=p,H=c,L=_,Q=M,O=d,q=w):(T=h,C=l,S=c,H=p,L=M,Q=_,O=w,q=d)):x>=E?(m=l,I=p,D=_,k=d,l>=0?(T=h,C=o,S=c,H=u,L=M,Q=A,O=w,q=f):(T=o,C=h,S=u,H=c,L=A,Q=M,O=f,q=w)):(m=h,I=c,D=M,k=w,h>=0?(T=o,C=l,S=u,H=p,L=A,Q=_,O=f,q=d):(T=l,C=o,S=p,H=u,L=_,Q=A,O=d,q=f)),m===0)return null;let de=T/m,X=C/m,K=1/m,re=S-de*I,ke=H-X*I,Ne=L-de*D,mt=Q-X*D,Ye=O-de*k,j=q-X*k,ae=Ye*mt-j*Ne,J=re*j-ke*Ye,we=Ne*ke-mt*re;if(r){if(ae<0||J<0||we<0)return null}else if((ae<0||J<0||we<0)&&(ae>0||J>0||we>0))return null;let Fe=ae+J+we;if(Fe===0)return null;let ge=K*(ae*I+J*D+we*k);return(Fe>0?ge<0:ge>0)?null:this.at(ge/Fe,a)}applyMatrix4(e){return this.origin.applyMatrix4(e),this.direction.transformDirection(e),this}equals(e){return e.origin.equals(this.origin)&&e.direction.equals(this.direction)}clone(){return new this.constructor().copy(this)}},va=class extends Ea{constructor(e){super(),this.isMeshBasicMaterial=!0,this.type="MeshBasicMaterial",this.color=new Ze(16777215),this.map=null,this.lightMap=null,this.lightMapIntensity=1,this.aoMap=null,this.aoMapIntensity=1,this.specularMap=null,this.alphaMap=null,this.envMap=null,this.envMapRotation=new zr,this.combine=Vl,this.reflectivity=1,this.refractionRatio=.98,this.wireframe=!1,this.wireframeLinewidth=1,this.wireframeLinecap="round",this.wireframeLinejoin="round",this.fog=!0,this.setValues(e)}copy(e){return super.copy(e),this.color.copy(e.color),this.map=e.map,this.lightMap=e.lightMap,this.lightMapIntensity=e.lightMapIntensity,this.aoMap=e.aoMap,this.aoMapIntensity=e.aoMapIntensity,this.specularMap=e.specularMap,this.alphaMap=e.alphaMap,this.envMap=e.envMap,this.envMapRotation.copy(e.envMapRotation),this.combine=e.combine,this.reflectivity=e.reflectivity,this.refractionRatio=e.refractionRatio,this.wireframe=e.wireframe,this.wireframeLinewidth=e.wireframeLinewidth,this.wireframeLinecap=e.wireframeLinecap,this.wireframeLinejoin=e.wireframeLinejoin,this.fog=e.fog,this}},Jo=new xt,er=new mh,Ga=new ya,qo=new F,Va=new F,ka=new F,Wa=new F,ts=new F,Qa=new F,Zo=new F,Xa=new F,Lt=class extends oi{constructor(e=new Jt,t=new va){super(),this.isMesh=!0,this.type="Mesh",this.geometry=e,this.material=t,this.morphTargetDictionary=void 0,this.morphTargetInfluences=void 0,this.count=1,this.updateMorphTargets()}copy(e,t){return super.copy(e,t),e.morphTargetInfluences!==void 0&&(this.morphTargetInfluences=e.morphTargetInfluences.slice()),e.morphTargetDictionary!==void 0&&(this.morphTargetDictionary=Object.assign({},e.morphTargetDictionary)),this.material=Array.isArray(e.material)?e.material.slice():e.material,this.geometry=e.geometry,this}updateMorphTargets(){let e=this.geometry.morphAttributes,t=Object.keys(e);if(t.length>0){let i=e[t[0]];if(i!==void 0){this.morphTargetInfluences=[],this.morphTargetDictionary={};for(let r=0,a=i.length;r<a;r++){let n=i[r].name||String(r);this.morphTargetInfluences.push(0),this.morphTargetDictionary[n]=r}}}}getVertexPosition(e,t){let i=this.geometry,r=i.attributes.position,a=i.morphAttributes.position,n=i.morphTargetsRelative;t.fromBufferAttribute(r,e);let s=this.morphTargetInfluences;if(a&&s){Qa.set(0,0,0);for(let o=0,l=a.length;o<l;o++){let h=s[o],u=a[o];h!==0&&(ts.fromBufferAttribute(u,e),n?Qa.addScaledVector(ts,h):Qa.addScaledVector(ts.sub(t),h))}t.add(Qa)}return t}intersectsFrustum(e){return e.intersectsObject(this)}raycast(e,t){let i=this.geometry,r=this.material,a=this.matrixWorld;r!==void 0&&(i.boundingSphere===null&&i.computeBoundingSphere(),Ga.copy(i.boundingSphere),Ga.applyMatrix4(a),er.copy(e.ray).recast(e.near),!(Ga.containsPoint(er.origin)===!1&&(er.intersectSphere(Ga,qo)===null||er.origin.distanceToSquared(qo)>(e.far-e.near)**2))&&(Jo.copy(a).invert(),er.copy(e.ray).applyMatrix4(Jo),!(i.boundingBox!==null&&er.intersectsBox(i.boundingBox)===!1)&&this._computeIntersections(e,t,er)))}_computeIntersections(e,t,i){let r,a=this.geometry,n=this.material,s=a.index,o=a.attributes.position,l=a.attributes.uv,h=a.attributes.uv1,u=a.attributes.normal,p=a.groups,c=a.drawRange;if(s!==null)if(Array.isArray(n))for(let A=0,_=p.length;A<_;A++){let M=p[A],f=n[M.materialIndex],d=Math.max(M.start,c.start),w=Math.min(s.count,Math.min(M.start+M.count,c.start+c.count));for(let b=d,x=w;b<x;b+=3){let E=s.getX(b),T=s.getX(b+1),C=s.getX(b+2);r=ja(this,f,e,i,l,h,u,E,T,C),r&&(r.faceIndex=Math.floor(b/3),r.face.materialIndex=M.materialIndex,t.push(r))}}else{let A=Math.max(0,c.start),_=Math.min(s.count,c.start+c.count);for(let M=A,f=_;M<f;M+=3){let d=s.getX(M),w=s.getX(M+1),b=s.getX(M+2);r=ja(this,n,e,i,l,h,u,d,w,b),r&&(r.faceIndex=Math.floor(M/3),t.push(r))}}else if(o!==void 0)if(Array.isArray(n))for(let A=0,_=p.length;A<_;A++){let M=p[A],f=n[M.materialIndex],d=Math.max(M.start,c.start),w=Math.min(o.count,Math.min(M.start+M.count,c.start+c.count));for(let b=d,x=w;b<x;b+=3){let E=b,T=b+1,C=b+2;r=ja(this,f,e,i,l,h,u,E,T,C),r&&(r.faceIndex=Math.floor(b/3),r.face.materialIndex=M.materialIndex,t.push(r))}}else{let A=Math.max(0,c.start),_=Math.min(o.count,c.start+c.count);for(let M=A,f=_;M<f;M+=3){let d=M,w=M+1,b=M+2;r=ja(this,n,e,i,l,h,u,d,w,b),r&&(r.faceIndex=Math.floor(M/3),t.push(r))}}}};function ru(e,t,i,r,a,n,s,o){let l;if(t.side===Xt?l=r.intersectTriangle(s,n,a,!0,o):l=r.intersectTriangle(a,n,s,t.side===hr,o),l===null)return null;Xa.copy(o),Xa.applyMatrix4(e.matrixWorld);let h=i.ray.origin.distanceTo(Xa);return h<i.near||h>i.far?null:{distance:h,point:Xa.clone(),object:e}}function ja(e,t,i,r,a,n,s,o,l,h){e.getVertexPosition(o,Va),e.getVertexPosition(l,ka),e.getVertexPosition(h,Wa);let u=ru(e,t,i,r,Va,ka,Wa,Zo);if(u){let p=new F;Kr.getBarycoord(Zo,Va,ka,Wa,p),a&&(u.uv=Kr.getInterpolatedAttribute(a,o,l,h,p,new _e)),n&&(u.uv1=Kr.getInterpolatedAttribute(n,o,l,h,p,new _e)),s&&(u.normal=Kr.getInterpolatedAttribute(s,o,l,h,p,new F),u.normal.dot(r.direction)>0&&u.normal.multiplyScalar(-1));let c={a:o,b:l,c:h,normal:new F,materialIndex:0};Kr.getNormal(Va,ka,Wa,c.normal),u.face=c,u.barycoord=p}return u}var gh=class extends li{constructor(e=null,t=1,i=1,r,a,n,s,o,l=Ft,h=Ft,u,p){super(null,n,s,o,l,h,r,a,u,p),this.isDataTexture=!0,this.image={data:e,width:t,height:i},this.generateMipmaps=!1,this.flipY=!1,this.unpackAlignment=1}},yn=class extends bi{constructor(e,t,i,r=1){super(e,t,i),this.isInstancedBufferAttribute=!0,this.meshPerAttribute=r}copy(e){return super.copy(e),this.meshPerAttribute=e.meshPerAttribute,this}toJSON(){let e=super.toJSON();return e.meshPerAttribute=this.meshPerAttribute,e.isInstancedBufferAttribute=!0,e}},br=new xt,$o=new xt,Ya=[],el=new Ar,au=new xt,$r=new Lt,ea=new ya,tl=class extends Lt{constructor(e,t,i){super(e,t),this.isInstancedMesh=!0,this.instanceMatrix=new yn(new Float32Array(i*16),16),this.instanceColor=null,this.morphTexture=null,this.count=i,this.boundingBox=null,this.boundingSphere=null;for(let r=0;r<i;r++)this.setMatrixAt(r,au)}computeBoundingBox(){let e=this.geometry,t=this.count;this.boundingBox===null&&(this.boundingBox=new Ar),e.boundingBox===null&&e.computeBoundingBox(),this.boundingBox.makeEmpty();for(let i=0;i<t;i++)this.getMatrixAt(i,br),el.copy(e.boundingBox).applyMatrix4(br),this.boundingBox.union(el)}computeBoundingSphere(){let e=this.geometry,t=this.count;this.boundingSphere===null&&(this.boundingSphere=new ya),e.boundingSphere===null&&e.computeBoundingSphere(),this.boundingSphere.makeEmpty();for(let i=0;i<t;i++)this.getMatrixAt(i,br),ea.copy(e.boundingSphere).applyMatrix4(br),this.boundingSphere.union(ea)}copy(e,t){return super.copy(e,t),this.instanceMatrix.copy(e.instanceMatrix),e.morphTexture!==null&&(this.morphTexture=e.morphTexture.clone()),e.instanceColor!==null&&(this.instanceColor=e.instanceColor.clone()),this.count=e.count,e.boundingBox!==null&&(this.boundingBox=e.boundingBox.clone()),e.boundingSphere!==null&&(this.boundingSphere=e.boundingSphere.clone()),this}getColorAt(e,t){return this.instanceColor===null?t.setRGB(1,1,1):t.fromArray(this.instanceColor.array,e*3)}getMatrixAt(e,t){return t.fromArray(this.instanceMatrix.array,e*16)}getMorphAt(e,t){let i=t.morphTargetInfluences,r=this.morphTexture.source.data.data,a=i.length+1,n=e*a+1;for(let s=0;s<i.length;s++)i[s]=r[n+s]}raycast(e,t){let i=this.matrixWorld,r=this.count;if($r.geometry=this.geometry,$r.material=this.material,$r.material!==void 0&&(this.boundingSphere===null&&this.computeBoundingSphere(),ea.copy(this.boundingSphere),ea.applyMatrix4(i),e.ray.intersectsSphere(ea)!==!1))for(let a=0;a<r;a++){this.getMatrixAt(a,br),$o.multiplyMatrices(i,br),$r.matrixWorld=$o,$r.raycast(e,Ya);for(let n=0,s=Ya.length;n<s;n++){let o=Ya[n];o.instanceId=a,o.object=this,t.push(o)}Ya.length=0}}setColorAt(e,t){return this.instanceColor===null&&(this.instanceColor=new yn(new Float32Array(this.instanceMatrix.count*3).fill(1),3)),t.toArray(this.instanceColor.array,e*3),this}setMatrixAt(e,t){return t.toArray(this.instanceMatrix.array,e*16),this}setMorphAt(e,t){let i=t.morphTargetInfluences,r=i.length+1;this.morphTexture===null&&(this.morphTexture=new gh(new Float32Array(r*this.count),r,this.count,Ao,fi));let a=this.morphTexture.source.data.data,n=0;for(let l=0;l<i.length;l++)n+=i[l];let s=this.geometry.morphTargetsRelative?1:1-n,o=r*e;return a[o]=s,a.set(i,o+1),this}updateMorphTargets(){}dispose(){super.dispose(),this.morphTexture!==null&&(this.morphTexture.dispose(),this.morphTexture=null)}},tr=new ya,nu=new _e(.5,.5),Ka=new F,xo=class{constructor(e=new Ji,t=new Ji,i=new Ji,r=new Ji,a=new Ji,n=new Ji){this.planes=[e,t,i,r,a,n]}set(e,t,i,r,a,n){let s=this.planes;return s[0].copy(e),s[1].copy(t),s[2].copy(i),s[3].copy(r),s[4].copy(a),s[5].copy(n),this}copy(e){let t=this.planes;for(let i=0;i<6;i++)t[i].copy(e.planes[i]);return this}setFromProjectionMatrix(e,t=wi,i=!1){let r=this.planes,a=e.elements,n=a[0],s=a[1],o=a[2],l=a[3],h=a[4],u=a[5],p=a[6],c=a[7],A=a[8],_=a[9],M=a[10],f=a[11],d=a[12],w=a[13],b=a[14],x=a[15];if(r[0].setComponents(l-n,c-h,f-A,x-d).normalize(),r[1].setComponents(l+n,c+h,f+A,x+d).normalize(),r[2].setComponents(l+s,c+u,f+_,x+w).normalize(),r[3].setComponents(l-s,c-u,f-_,x-w).normalize(),i)r[4].setComponents(o,p,M,b).normalize(),r[5].setComponents(l-o,c-p,f-M,x-b).normalize();else if(r[4].setComponents(l-o,c-p,f-M,x-b).normalize(),t===wi)r[5].setComponents(l+o,c+p,f+M,x+b).normalize();else if(t===ga)r[5].setComponents(o,p,M,b).normalize();else throw new Error("THREE.Frustum.setFromProjectionMatrix(): Invalid coordinate system: "+t);return this}intersectsObject(e){if(e.boundingSphere!==void 0)e.boundingSphere===null&&e.computeBoundingSphere(),tr.copy(e.boundingSphere).applyMatrix4(e.matrixWorld);else{let t=e.geometry;t.boundingSphere===null&&t.computeBoundingSphere(),tr.copy(t.boundingSphere).applyMatrix4(e.matrixWorld)}return this.intersectsSphere(tr)}intersectsSprite(e){tr.center.set(0,0,0);let t=nu.distanceTo(e.center);return tr.radius=.7071067811865476+t,tr.applyMatrix4(e.matrixWorld),this.intersectsSphere(tr)}intersectsSphere(e){let t=this.planes,i=e.center,r=-e.radius;for(let a=0;a<6;a++)if(t[a].distanceToPoint(i)<r)return!1;return!0}intersectsBox(e){let t=this.planes;for(let i=0;i<6;i++){let r=t[i];if(Ka.x=r.normal.x>0?e.max.x:e.min.x,Ka.y=r.normal.y>0?e.max.y:e.min.y,Ka.z=r.normal.z>0?e.max.z:e.min.z,r.distanceToPoint(Ka)<0)return!1}return!0}containsPoint(e){let t=this.planes;for(let i=0;i<6;i++)if(t[i].distanceToPoint(e)<0)return!1;return!0}clone(){return new this.constructor().copy(this)}},vh=class extends li{constructor(e=[],t=cr,i,r,a,n,s,o,l,h){super(e,t,i,r,a,n,s,o,l,h),this.isCubeTexture=!0,this.flipY=!1}get images(){return this.image}set images(e){this.image=e}},il=class extends li{constructor(e,t,i,r,a,n,s,o,l){super(e,t,i,r,a,n,s,o,l),this.isCanvasTexture=!0,this.needsUpdate=!0}},_a=class extends li{constructor(e,t,i=Ci,r,a,n,s=Ft,o=Ft,l,h=ki,u=1){if(h!==ki&&h!==lr)throw new Error("THREE.DepthTexture: format must be either THREE.DepthFormat or THREE.DepthStencilFormat");let p={width:e,height:t,depth:u};super(p,r,a,n,s,o,h,i,l),this.isDepthTexture=!0,this.flipY=!1,this.generateMipmaps=!1,this.compareFunction=null}copy(e){return super.copy(e),this.source=new Mo(Object.assign({},e.image)),this.compareFunction=e.compareFunction,this}toJSON(e){let t=super.toJSON(e);return t.compareFunction=this.compareFunction,t}},su=class extends _a{constructor(e,t=Ci,i=cr,r,a,n=Ft,s=Ft,o,l=ki){let h={width:e,height:e,depth:1},u=[h,h,h,h,h,h];super(e,e,t,i,r,a,n,s,o,l),this.image=u,this.isCubeDepthTexture=!0,this.isCubeTexture=!0}get images(){return this.image}set images(e){this.image=e}},_h=class extends li{constructor(e=null){super(),this.sourceTexture=e,this.isExternalTexture=!0}copy(e){return super.copy(e),this.sourceTexture=e.sourceTexture,this}},wa=class Mh extends Jt{constructor(t=1,i=1,r=1,a=1,n=1,s=1){super(),this.type="BoxGeometry",this.parameters={width:t,height:i,depth:r,widthSegments:a,heightSegments:n,depthSegments:s};let o=this;a=Math.floor(a),n=Math.floor(n),s=Math.floor(s);let l=[],h=[],u=[],p=[],c=0,A=0;_("z","y","x",-1,-1,r,i,t,s,n,0),_("z","y","x",1,-1,r,i,-t,s,n,1),_("x","z","y",1,1,t,r,i,a,s,2),_("x","z","y",1,-1,t,r,-i,a,s,3),_("x","y","z",1,-1,t,i,r,a,n,4),_("x","y","z",-1,-1,t,i,-r,a,n,5),this.setIndex(l),this.setAttribute("position",new St(h,3)),this.setAttribute("normal",new St(u,3)),this.setAttribute("uv",new St(p,2));function _(M,f,d,w,b,x,E,T,C,m,S){let H=x/C,I=E/m,L=x/2,Q=E/2,D=T/2,O=C+1,q=m+1,k=0,de=0,X=new F;for(let K=0;K<q;K++){let re=K*I-Q;for(let ke=0;ke<O;ke++){let Ne=ke*H-L;X[M]=Ne*w,X[f]=re*b,X[d]=D,h.push(X.x,X.y,X.z),X[M]=0,X[f]=0,X[d]=T>0?1:-1,u.push(X.x,X.y,X.z),p.push(ke/C),p.push(1-K/m),k+=1}}for(let K=0;K<m;K++)for(let re=0;re<C;re++){let ke=c+re+O*K,Ne=c+re+O*(K+1),mt=c+(re+1)+O*(K+1),Ye=c+(re+1)+O*K;l.push(ke,Ne,Ye),l.push(Ne,mt,Ye),de+=6}o.addGroup(A,de,S),A+=de,c+=k}}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Mh(t.width,t.height,t.depth,t.widthSegments,t.heightSegments,t.depthSegments)}},ou=class xh extends Jt{constructor(t=1,i=1,r=4,a=8,n=1){super(),this.type="CapsuleGeometry",this.parameters={radius:t,height:i,capSegments:r,radialSegments:a,heightSegments:n},i=Math.max(0,i),r=Math.max(1,Math.floor(r)),a=Math.max(3,Math.floor(a)),n=Math.max(1,Math.floor(n));let s=[],o=[],l=[],h=[],u=i/2,p=Math.PI/2*t,c=i,A=2*p+c,_=r*2+n,M=a+1,f=new F,d=new F;for(let w=0;w<=_;w++){let b=0,x=0,E=0,T=0;if(w<=r){let S=w/r,H=S*Math.PI/2;x=-u-t*Math.cos(H),E=t*Math.sin(H),T=-t*Math.cos(H),b=S*p}else if(w<=r+n){let S=(w-r)/n;x=-u+S*i,E=t,T=0,b=p+S*c}else{let S=(w-r-n)/r,H=S*Math.PI/2;x=u+t*Math.sin(H),E=t*Math.cos(H),T=t*Math.sin(H),b=p+c+S*p}let C=Math.max(0,Math.min(1,b/A)),m=0;w===0?m=.5/a:w===_&&(m=-.5/a);for(let S=0;S<=a;S++){let H=S/a,I=H*Math.PI*2,L=Math.sin(I),Q=Math.cos(I);d.x=-E*Q,d.y=x,d.z=E*L,o.push(d.x,d.y,d.z),f.set(-E*Q,T,E*L),f.normalize(),l.push(f.x,f.y,f.z),h.push(H+m,C)}if(w>0){let S=(w-1)*M;for(let H=0;H<a;H++){let I=S+H,L=S+H+1,Q=w*M+H,D=w*M+H+1;s.push(I,L,Q),s.push(L,D,Q)}}}this.setIndex(s),this.setAttribute("position",new St(o,3)),this.setAttribute("normal",new St(l,3)),this.setAttribute("uv",new St(h,2))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new xh(t.radius,t.height,t.capSegments,t.radialSegments,t.heightSegments)}},lu=class Sh extends Jt{constructor(t=1,i=1,r=1,a=32,n=1,s=!1,o=0,l=Math.PI*2){super(),this.type="CylinderGeometry",this.parameters={radiusTop:t,radiusBottom:i,height:r,radialSegments:a,heightSegments:n,openEnded:s,thetaStart:o,thetaLength:l};let h=this;a=Math.floor(a),n=Math.floor(n);let u=[],p=[],c=[],A=[],_=0,M=[],f=r/2,d=0;w(),s===!1&&(t>0&&b(!0),i>0&&b(!1)),this.setIndex(u),this.setAttribute("position",new St(p,3)),this.setAttribute("normal",new St(c,3)),this.setAttribute("uv",new St(A,2));function w(){let x=new F,E=new F,T=0,C=(i-t)/r;for(let m=0;m<=n;m++){let S=[],H=m/n,I=H*(i-t)+t;for(let L=0;L<=a;L++){let Q=L/a,D=Q*l+o,O=Math.sin(D),q=Math.cos(D);E.x=I*O,E.y=-H*r+f,E.z=I*q,p.push(E.x,E.y,E.z),x.set(O,C,q).normalize(),c.push(x.x,x.y,x.z),A.push(Q,1-H),S.push(_++)}M.push(S)}for(let m=0;m<a;m++)for(let S=0;S<n;S++){let H=M[S][m],I=M[S+1][m],L=M[S+1][m+1],Q=M[S][m+1];(t>0||S!==0)&&(u.push(H,I,Q),T+=3),(i>0||S!==n-1)&&(u.push(I,L,Q),T+=3)}h.addGroup(d,T,0),d+=T}function b(x){let E=_,T=new _e,C=new F,m=0,S=x===!0?t:i,H=x===!0?1:-1;for(let L=1;L<=a;L++)p.push(0,f*H,0),c.push(0,H,0),A.push(.5,.5),_++;let I=_;for(let L=0;L<=a;L++){let Q=L/a*l+o,D=Math.cos(Q),O=Math.sin(Q);C.x=S*O,C.y=f*H,C.z=S*D,p.push(C.x,C.y,C.z),c.push(0,H,0),T.x=D*.5+.5,T.y=O*.5*H+.5,A.push(T.x,T.y),_++}for(let L=0;L<a;L++){let Q=E+L,D=I+L;x===!0?u.push(D,D+1,Q):u.push(D+1,D,Q),m+=3}h.addGroup(d,m,x===!0?1:2),d+=m}}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Sh(t.radiusTop,t.radiusBottom,t.height,t.radialSegments,t.heightSegments,t.openEnded,t.thetaStart,t.thetaLength)}},Di=class{constructor(){this.type="Curve",this.arcLengthDivisions=200,this.needsUpdate=!1,this.cacheArcLengths=null}getPoint(){Qe("Curve: .getPoint() not implemented.")}getPointAt(e,t){let i=this.getUtoTmapping(e);return this.getPoint(i,t)}getPoints(e=5){let t=[];for(let i=0;i<=e;i++)t.push(this.getPoint(i/e));return t}getSpacedPoints(e=5){let t=[];for(let i=0;i<=e;i++)t.push(this.getPointAt(i/e));return t}getLength(){let e=this.getLengths();return e[e.length-1]}getLengths(e=this.arcLengthDivisions){if(this.cacheArcLengths&&this.cacheArcLengths.length===e+1&&!this.needsUpdate)return this.cacheArcLengths;this.needsUpdate=!1;let t=[],i,r=this.getPoint(0),a=0;t.push(0);for(let n=1;n<=e;n++)i=this.getPoint(n/e),a+=i.distanceTo(r),t.push(a),r=i;return this.cacheArcLengths=t,t}updateArcLengths(){this.needsUpdate=!0,this.getLengths()}getUtoTmapping(e,t=null){let i=this.getLengths(),r=0,a=i.length,n;t?n=t:n=e*i[a-1];let s=0,o=a-1,l;for(;s<=o;)if(r=Math.floor(s+(o-s)/2),l=i[r]-n,l<0)s=r+1;else if(l>0)o=r-1;else{o=r;break}if(r=o,i[r]===n)return r/(a-1);let h=i[r],u=i[r+1]-h,p=(n-h)/u;return(r+p)/(a-1)}getTangent(e,t){let i=e-1e-4,r=e+1e-4;i<0&&(i=0),r>1&&(r=1);let a=this.getPoint(i),n=this.getPoint(r),s=t||(a.isVector2?new _e:new F);return s.copy(n).sub(a).normalize(),s}getTangentAt(e,t){let i=this.getUtoTmapping(e);return this.getTangent(i,t)}computeFrenetFrames(e,t=!1){let i=new F,r=[],a=[],n=[],s=new F,o=new xt;for(let c=0;c<=e;c++){let A=c/e;r[c]=this.getTangentAt(A,new F)}a[0]=new F,n[0]=new F;let l=Number.MAX_VALUE,h=Math.abs(r[0].x),u=Math.abs(r[0].y),p=Math.abs(r[0].z);h<=l&&(l=h,i.set(1,0,0)),u<=l&&(l=u,i.set(0,1,0)),p<=l&&i.set(0,0,1),s.crossVectors(r[0],i).normalize(),a[0].crossVectors(r[0],s),n[0].crossVectors(r[0],a[0]);for(let c=1;c<=e;c++){if(a[c]=a[c-1].clone(),n[c]=n[c-1].clone(),s.crossVectors(r[c-1],r[c]),s.length()>Number.EPSILON){s.normalize();let A=Math.acos(nt(r[c-1].dot(r[c]),-1,1));a[c].applyMatrix4(o.makeRotationAxis(s,A))}n[c].crossVectors(r[c],a[c])}if(t===!0){let c=Math.acos(nt(a[0].dot(a[e]),-1,1));c/=e,r[0].dot(s.crossVectors(a[0],a[e]))>0&&(c=-c);for(let A=1;A<=e;A++)a[A].applyMatrix4(o.makeRotationAxis(r[A],c*A)),n[A].crossVectors(r[A],a[A])}return{tangents:r,normals:a,binormals:n}}clone(){return new this.constructor().copy(this)}copy(e){return this.arcLengthDivisions=e.arcLengthDivisions,this}toJSON(){let e={metadata:{version:4.7,type:"Curve",generator:"Curve.toJSON"}};return e.arcLengthDivisions=this.arcLengthDivisions,e.type=this.type,e}fromJSON(e){return this.arcLengthDivisions=e.arcLengthDivisions,this}},So=class extends Di{constructor(e=0,t=0,i=1,r=1,a=0,n=Math.PI*2,s=!1,o=0){super(),this.isEllipseCurve=!0,this.type="EllipseCurve",this.aX=e,this.aY=t,this.xRadius=i,this.yRadius=r,this.aStartAngle=a,this.aEndAngle=n,this.aClockwise=s,this.aRotation=o}getPoint(e,t=new _e){let i=t,r=Math.PI*2,a=this.aEndAngle-this.aStartAngle,n=Math.abs(a)<Number.EPSILON;for(;a<0;)a+=r;for(;a>r;)a-=r;a<Number.EPSILON&&(n?a=0:a=r),this.aClockwise===!0&&!n&&(a===r?a=-r:a=a-r);let s=this.aStartAngle+e*a,o=this.aX+this.xRadius*Math.cos(s),l=this.aY+this.yRadius*Math.sin(s);if(this.aRotation!==0){let h=Math.cos(this.aRotation),u=Math.sin(this.aRotation),p=o-this.aX,c=l-this.aY;o=p*h-c*u+this.aX,l=p*u+c*h+this.aY}return i.set(o,l)}copy(e){return super.copy(e),this.aX=e.aX,this.aY=e.aY,this.xRadius=e.xRadius,this.yRadius=e.yRadius,this.aStartAngle=e.aStartAngle,this.aEndAngle=e.aEndAngle,this.aClockwise=e.aClockwise,this.aRotation=e.aRotation,this}toJSON(){let e=super.toJSON();return e.aX=this.aX,e.aY=this.aY,e.xRadius=this.xRadius,e.yRadius=this.yRadius,e.aStartAngle=this.aStartAngle,e.aEndAngle=this.aEndAngle,e.aClockwise=this.aClockwise,e.aRotation=this.aRotation,e}fromJSON(e){return super.fromJSON(e),this.aX=e.aX,this.aY=e.aY,this.xRadius=e.xRadius,this.yRadius=e.yRadius,this.aStartAngle=e.aStartAngle,this.aEndAngle=e.aEndAngle,this.aClockwise=e.aClockwise,this.aRotation=e.aRotation,this}},hu=class extends So{constructor(e,t,i,r,a,n){super(e,t,i,i,r,a,n),this.isArcCurve=!0,this.type="ArcCurve"}};function yo(){let e=0,t=0,i=0,r=0;function a(n,s,o,l){e=n,t=o,i=-3*n+3*s-2*o-l,r=2*n-2*s+o+l}return{initCatmullRom:function(n,s,o,l,h){a(s,o,h*(o-n),h*(l-s))},initNonuniformCatmullRom:function(n,s,o,l,h,u,p){let c=(s-n)/h-(o-n)/(h+u)+(o-s)/u,A=(o-s)/u-(l-s)/(u+p)+(l-o)/p;c*=u,A*=u,a(s,o,c,A)},calc:function(n){let s=n*n,o=s*n;return e+t*n+i*s+r*o}}}var rl=new F,al=new F,is=new yo,rs=new yo,as=new yo,cu=class extends Di{constructor(e=[],t=!1,i="centripetal",r=.5){super(),this.isCatmullRomCurve3=!0,this.type="CatmullRomCurve3",this.points=e,this.closed=t,this.curveType=i,this.tension=r}getPoint(e,t=new F){let i=t,r=this.points,a=r.length,n=(a-(this.closed?0:1))*e,s=Math.floor(n),o=n-s;this.closed?s+=s>0?0:(Math.floor(Math.abs(s)/a)+1)*a:o===0&&s===a-1&&(s=a-2,o=1);let l,h;this.closed||s>0?l=r[(s-1)%a]:(al.subVectors(r[0],r[1]).add(r[0]),l=al);let u=r[s%a],p=r[(s+1)%a];if(this.closed||s+2<a?h=r[(s+2)%a]:(rl.subVectors(r[a-1],r[a-2]).add(r[a-1]),h=rl),this.curveType==="centripetal"||this.curveType==="chordal"){let c=this.curveType==="chordal"?.5:.25,A=Math.pow(l.distanceToSquared(u),c),_=Math.pow(u.distanceToSquared(p),c),M=Math.pow(p.distanceToSquared(h),c);_<1e-4&&(_=1),A<1e-4&&(A=_),M<1e-4&&(M=_),is.initNonuniformCatmullRom(l.x,u.x,p.x,h.x,A,_,M),rs.initNonuniformCatmullRom(l.y,u.y,p.y,h.y,A,_,M),as.initNonuniformCatmullRom(l.z,u.z,p.z,h.z,A,_,M)}else this.curveType==="catmullrom"&&(is.initCatmullRom(l.x,u.x,p.x,h.x,this.tension),rs.initCatmullRom(l.y,u.y,p.y,h.y,this.tension),as.initCatmullRom(l.z,u.z,p.z,h.z,this.tension));return i.set(is.calc(o),rs.calc(o),as.calc(o)),i}copy(e){super.copy(e),this.points=[];for(let t=0,i=e.points.length;t<i;t++){let r=e.points[t];this.points.push(r.clone())}return this.closed=e.closed,this.curveType=e.curveType,this.tension=e.tension,this}toJSON(){let e=super.toJSON();e.points=[];for(let t=0,i=this.points.length;t<i;t++){let r=this.points[t];e.points.push(r.toArray())}return e.closed=this.closed,e.curveType=this.curveType,e.tension=this.tension,e}fromJSON(e){super.fromJSON(e),this.points=[];for(let t=0,i=e.points.length;t<i;t++){let r=e.points[t];this.points.push(new F().fromArray(r))}return this.closed=e.closed,this.curveType=e.curveType,this.tension=e.tension,this}};function nl(e,t,i,r,a){let n=(r-t)*.5,s=(a-i)*.5,o=e*e,l=e*o;return(2*i-2*r+n+s)*l+(-3*i+3*r-2*n-s)*o+n*e+i}function uu(e,t){let i=1-e;return i*i*t}function du(e,t){return 2*(1-e)*e*t}function pu(e,t){return e*e*t}function ua(e,t,i,r){return uu(e,t)+du(e,i)+pu(e,r)}function Au(e,t){let i=1-e;return i*i*i*t}function fu(e,t){let i=1-e;return 3*i*i*e*t}function mu(e,t){return 3*(1-e)*e*e*t}function gu(e,t){return e*e*e*t}function da(e,t,i,r,a){return Au(e,t)+fu(e,i)+mu(e,r)+gu(e,a)}var yh=class extends Di{constructor(e=new _e,t=new _e,i=new _e,r=new _e){super(),this.isCubicBezierCurve=!0,this.type="CubicBezierCurve",this.v0=e,this.v1=t,this.v2=i,this.v3=r}getPoint(e,t=new _e){let i=t,r=this.v0,a=this.v1,n=this.v2,s=this.v3;return i.set(da(e,r.x,a.x,n.x,s.x),da(e,r.y,a.y,n.y,s.y)),i}copy(e){return super.copy(e),this.v0.copy(e.v0),this.v1.copy(e.v1),this.v2.copy(e.v2),this.v3.copy(e.v3),this}toJSON(){let e=super.toJSON();return e.v0=this.v0.toArray(),e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e.v3=this.v3.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v0.fromArray(e.v0),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this.v3.fromArray(e.v3),this}},vu=class extends Di{constructor(e=new F,t=new F,i=new F,r=new F){super(),this.isCubicBezierCurve3=!0,this.type="CubicBezierCurve3",this.v0=e,this.v1=t,this.v2=i,this.v3=r}getPoint(e,t=new F){let i=t,r=this.v0,a=this.v1,n=this.v2,s=this.v3;return i.set(da(e,r.x,a.x,n.x,s.x),da(e,r.y,a.y,n.y,s.y),da(e,r.z,a.z,n.z,s.z)),i}copy(e){return super.copy(e),this.v0.copy(e.v0),this.v1.copy(e.v1),this.v2.copy(e.v2),this.v3.copy(e.v3),this}toJSON(){let e=super.toJSON();return e.v0=this.v0.toArray(),e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e.v3=this.v3.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v0.fromArray(e.v0),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this.v3.fromArray(e.v3),this}},Eh=class extends Di{constructor(e=new _e,t=new _e){super(),this.isLineCurve=!0,this.type="LineCurve",this.v1=e,this.v2=t}getPoint(e,t=new _e){let i=t;return e===1?i.copy(this.v2):(i.copy(this.v2).sub(this.v1),i.multiplyScalar(e).add(this.v1)),i}getPointAt(e,t){return this.getPoint(e,t)}getTangent(e,t=new _e){return t.subVectors(this.v2,this.v1).normalize()}getTangentAt(e,t){return this.getTangent(e,t)}copy(e){return super.copy(e),this.v1.copy(e.v1),this.v2.copy(e.v2),this}toJSON(){let e=super.toJSON();return e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this}},_u=class extends Di{constructor(e=new F,t=new F){super(),this.isLineCurve3=!0,this.type="LineCurve3",this.v1=e,this.v2=t}getPoint(e,t=new F){let i=t;return e===1?i.copy(this.v2):(i.copy(this.v2).sub(this.v1),i.multiplyScalar(e).add(this.v1)),i}getPointAt(e,t){return this.getPoint(e,t)}getTangent(e,t=new F){return t.subVectors(this.v2,this.v1).normalize()}getTangentAt(e,t){return this.getTangent(e,t)}copy(e){return super.copy(e),this.v1.copy(e.v1),this.v2.copy(e.v2),this}toJSON(){let e=super.toJSON();return e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this}},wh=class extends Di{constructor(e=new _e,t=new _e,i=new _e){super(),this.isQuadraticBezierCurve=!0,this.type="QuadraticBezierCurve",this.v0=e,this.v1=t,this.v2=i}getPoint(e,t=new _e){let i=t,r=this.v0,a=this.v1,n=this.v2;return i.set(ua(e,r.x,a.x,n.x),ua(e,r.y,a.y,n.y)),i}copy(e){return super.copy(e),this.v0.copy(e.v0),this.v1.copy(e.v1),this.v2.copy(e.v2),this}toJSON(){let e=super.toJSON();return e.v0=this.v0.toArray(),e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v0.fromArray(e.v0),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this}},Mu=class extends Di{constructor(e=new F,t=new F,i=new F){super(),this.isQuadraticBezierCurve3=!0,this.type="QuadraticBezierCurve3",this.v0=e,this.v1=t,this.v2=i}getPoint(e,t=new F){let i=t,r=this.v0,a=this.v1,n=this.v2;return i.set(ua(e,r.x,a.x,n.x),ua(e,r.y,a.y,n.y),ua(e,r.z,a.z,n.z)),i}copy(e){return super.copy(e),this.v0.copy(e.v0),this.v1.copy(e.v1),this.v2.copy(e.v2),this}toJSON(){let e=super.toJSON();return e.v0=this.v0.toArray(),e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v0.fromArray(e.v0),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this}},Th=class extends Di{constructor(e=[]){super(),this.isSplineCurve=!0,this.type="SplineCurve",this.points=e}getPoint(e,t=new _e){let i=t,r=this.points,a=(r.length-1)*e,n=Math.floor(a),s=a-n,o=r[n===0?n:n-1],l=r[n],h=r[n>r.length-2?r.length-1:n+1],u=r[n>r.length-3?r.length-1:n+2];return i.set(nl(s,o.x,l.x,h.x,u.x),nl(s,o.y,l.y,h.y,u.y)),i}copy(e){super.copy(e),this.points=[];for(let t=0,i=e.points.length;t<i;t++){let r=e.points[t];this.points.push(r.clone())}return this}toJSON(){let e=super.toJSON();e.points=[];for(let t=0,i=this.points.length;t<i;t++){let r=this.points[t];e.points.push(r.toArray())}return e}fromJSON(e){super.fromJSON(e),this.points=[];for(let t=0,i=e.points.length;t<i;t++){let r=e.points[t];this.points.push(new _e().fromArray(r))}return this}},io=Object.freeze({__proto__:null,ArcCurve:hu,CatmullRomCurve3:cu,CubicBezierCurve:yh,CubicBezierCurve3:vu,EllipseCurve:So,LineCurve:Eh,LineCurve3:_u,QuadraticBezierCurve:wh,QuadraticBezierCurve3:Mu,SplineCurve:Th}),xu=class extends Di{constructor(){super(),this.type="CurvePath",this.curves=[],this.autoClose=!1}add(e){this.curves.push(e)}closePath(){let e=this.curves[0].getPoint(0),t=this.curves[this.curves.length-1].getPoint(1);if(!e.equals(t)){let i=e.isVector2===!0?"LineCurve":"LineCurve3";this.curves.push(new io[i](t,e))}return this}getPoint(e,t){let i=e*this.getLength(),r=this.getCurveLengths(),a=0;for(;a<r.length;){if(r[a]>=i){let n=r[a]-i,s=this.curves[a],o=s.getLength(),l=o===0?0:1-n/o;return s.getPointAt(l,t)}a++}return null}getLength(){let e=this.getCurveLengths();return e[e.length-1]}updateArcLengths(){this.needsUpdate=!0,this.cacheLengths=null,this.getCurveLengths()}getCurveLengths(){if(this.cacheLengths&&this.cacheLengths.length===this.curves.length)return this.cacheLengths;let e=[],t=0;for(let i=0,r=this.curves.length;i<r;i++)t+=this.curves[i].getLength(),e.push(t);return this.cacheLengths=e,e}getSpacedPoints(e=40){let t=[];for(let i=0;i<=e;i++)t.push(this.getPoint(i/e));return this.autoClose&&t.push(t[0]),t}getPoints(e=12){let t=[],i;for(let r=0,a=this.curves;r<a.length;r++){let n=a[r],s=n.isEllipseCurve?e*2:n.isLineCurve||n.isLineCurve3?1:n.isSplineCurve?e*n.points.length:e,o=n.getPoints(s);for(let l=0;l<o.length;l++){let h=o[l];i&&i.equals(h)||(t.push(h),i=h)}}return this.autoClose&&t.length>1&&!t[t.length-1].equals(t[0])&&t.push(t[0]),t}copy(e){super.copy(e),this.curves=[];for(let t=0,i=e.curves.length;t<i;t++){let r=e.curves[t];this.curves.push(r.clone())}return this.autoClose=e.autoClose,this}toJSON(){let e=super.toJSON();e.autoClose=this.autoClose,e.curves=[];for(let t=0,i=this.curves.length;t<i;t++){let r=this.curves[t];e.curves.push(r.toJSON())}return e}fromJSON(e){super.fromJSON(e),this.autoClose=e.autoClose,this.curves=[];for(let t=0,i=e.curves.length;t<i;t++){let r=e.curves[t];this.curves.push(new io[r.type]().fromJSON(r))}return this}},sl=class extends xu{constructor(e){super(),this.type="Path",this.currentPoint=new _e,e&&this.setFromPoints(e)}setFromPoints(e){this.moveTo(e[0].x,e[0].y);for(let t=1,i=e.length;t<i;t++)this.lineTo(e[t].x,e[t].y);return this}moveTo(e,t){return this.currentPoint.set(e,t),this}lineTo(e,t){let i=new Eh(this.currentPoint.clone(),new _e(e,t));return this.curves.push(i),this.currentPoint.set(e,t),this}quadraticCurveTo(e,t,i,r){let a=new wh(this.currentPoint.clone(),new _e(e,t),new _e(i,r));return this.curves.push(a),this.currentPoint.set(i,r),this}bezierCurveTo(e,t,i,r,a,n){let s=new yh(this.currentPoint.clone(),new _e(e,t),new _e(i,r),new _e(a,n));return this.curves.push(s),this.currentPoint.set(a,n),this}splineThru(e){let t=[this.currentPoint.clone()].concat(e),i=new Th(t);return this.curves.push(i),this.currentPoint.copy(e[e.length-1]),this}arc(e,t,i,r,a,n){let s=this.currentPoint.x,o=this.currentPoint.y;return this.absarc(e+s,t+o,i,r,a,n),this}absarc(e,t,i,r,a,n){return this.absellipse(e,t,i,i,r,a,n),this}ellipse(e,t,i,r,a,n,s,o){let l=this.currentPoint.x,h=this.currentPoint.y;return this.absellipse(e+l,t+h,i,r,a,n,s,o),this}absellipse(e,t,i,r,a,n,s,o){let l=new So(e,t,i,r,a,n,s,o);if(this.curves.length>0){let u=l.getPoint(0);u.equals(this.currentPoint)||this.lineTo(u.x,u.y)}this.curves.push(l);let h=l.getPoint(1);return this.currentPoint.copy(h),this}copy(e){return super.copy(e),this.currentPoint.copy(e.currentPoint),this}toJSON(){let e=super.toJSON();return e.currentPoint=this.currentPoint.toArray(),e}fromJSON(e){return super.fromJSON(e),this.currentPoint.fromArray(e.currentPoint),this}},pa=class extends sl{constructor(e){super(e),this.uuid=kr(),this.type="Shape",this.holes=[]}getPointsHoles(e){let t=[];for(let i=0,r=this.holes.length;i<r;i++)t[i]=this.holes[i].getPoints(e);return t}extractPoints(e){return{shape:this.getPoints(e),holes:this.getPointsHoles(e)}}copy(e){super.copy(e),this.holes=[];for(let t=0,i=e.holes.length;t<i;t++){let r=e.holes[t];this.holes.push(r.clone())}return this}toJSON(){let e=super.toJSON();e.uuid=this.uuid,e.holes=[];for(let t=0,i=this.holes.length;t<i;t++){let r=this.holes[t];e.holes.push(r.toJSON())}return e}fromJSON(e){super.fromJSON(e),this.uuid=e.uuid,this.holes=[];for(let t=0,i=e.holes.length;t<i;t++){let r=e.holes[t];this.holes.push(new sl().fromJSON(r))}return this}};function Su(e,t,i=2){let r=t&&t.length,a=r?t[0]*i:e.length,n=bh(e,0,a,i,!0),s=[];if(!n||n.next===n.prev)return s;let o,l,h;if(r&&(n=bu(e,t,n,i)),e.length>80*i){o=e[0],l=e[1];let u=o,p=l;for(let c=i;c<a;c+=i){let A=e[c],_=e[c+1];A<o&&(o=A),_<l&&(l=_),A>u&&(u=A),_>p&&(p=_)}h=Math.max(u-o,p-l),h=h!==0?32767/h:0}return Ma(n,s,i,o,l,h,0),s}function bh(e,t,i,r,a){let n;if(a===Ou(e,t,i,r)>0)for(let s=t;s<i;s+=r)n=ol(s/r|0,e[s],e[s+1],n);else for(let s=i-r;s>=t;s-=r)n=ol(s/r|0,e[s],e[s+1],n);return n&&Gr(n,n.next)&&(Sa(n),n=n.next),n}function dr(e,t){if(!e)return e;t||(t=e);let i=e,r;do if(r=!1,!i.steiner&&(Gr(i,i.next)||wt(i.prev,i,i.next)===0)){if(Sa(i),i=t=i.prev,i===i.next)break;r=!0}else i=i.next;while(r||i!==t);return t}function Ma(e,t,i,r,a,n,s){if(!e)return;!s&&n&&Iu(e,r,a,n);let o=e;for(;e.prev!==e.next;){let l=e.prev,h=e.next;if(n?Eu(e,r,a,n):yu(e)){t.push(l.i,e.i,h.i),Sa(e),e=h.next,o=h.next;continue}if(e=h,e===o){s?s===1?(e=wu(dr(e),t),Ma(e,t,i,r,a,n,2)):s===2&&Tu(e,t,i,r,a,n):Ma(dr(e),t,i,r,a,n,1);break}}}function yu(e){let t=e.prev,i=e,r=e.next;if(wt(t,i,r)>=0)return!1;let a=t.x,n=i.x,s=r.x,o=t.y,l=i.y,h=r.y,u=Math.min(a,n,s),p=Math.min(o,l,h),c=Math.max(a,n,s),A=Math.max(o,l,h),_=r.next;for(;_!==t;){if(_.x>=u&&_.x<=c&&_.y>=p&&_.y<=A&&sa(a,o,n,l,s,h,_.x,_.y)&&wt(_.prev,_,_.next)>=0)return!1;_=_.next}return!0}function Eu(e,t,i,r){let a=e.prev,n=e,s=e.next;if(wt(a,n,s)>=0)return!1;let o=a.x,l=n.x,h=s.x,u=a.y,p=n.y,c=s.y,A=Math.min(o,l,h),_=Math.min(u,p,c),M=Math.max(o,l,h),f=Math.max(u,p,c),d=ro(A,_,t,i,r),w=ro(M,f,t,i,r),b=e.prevZ,x=e.nextZ;for(;b&&b.z>=d&&x&&x.z<=w;){if(b.x>=A&&b.x<=M&&b.y>=_&&b.y<=f&&b!==a&&b!==s&&sa(o,u,l,p,h,c,b.x,b.y)&&wt(b.prev,b,b.next)>=0||(b=b.prevZ,x.x>=A&&x.x<=M&&x.y>=_&&x.y<=f&&x!==a&&x!==s&&sa(o,u,l,p,h,c,x.x,x.y)&&wt(x.prev,x,x.next)>=0))return!1;x=x.nextZ}for(;b&&b.z>=d;){if(b.x>=A&&b.x<=M&&b.y>=_&&b.y<=f&&b!==a&&b!==s&&sa(o,u,l,p,h,c,b.x,b.y)&&wt(b.prev,b,b.next)>=0)return!1;b=b.prevZ}for(;x&&x.z<=w;){if(x.x>=A&&x.x<=M&&x.y>=_&&x.y<=f&&x!==a&&x!==s&&sa(o,u,l,p,h,c,x.x,x.y)&&wt(x.prev,x,x.next)>=0)return!1;x=x.nextZ}return!0}function wu(e,t){let i=e;do{let r=i.prev,a=i.next.next;!Gr(r,a)&&Rh(r,i,i.next,a)&&xa(r,a)&&xa(a,r)&&(t.push(r.i,i.i,a.i),Sa(i),Sa(i.next),i=e=a),i=i.next}while(i!==e);return dr(i)}function Tu(e,t,i,r,a,n){let s=e;do{let o=s.next.next;for(;o!==s.prev;){if(s.i!==o.i&&Uu(s,o)){let l=Ph(s,o);s=dr(s,s.next),l=dr(l,l.next),Ma(s,t,i,r,a,n,0),Ma(l,t,i,r,a,n,0);return}o=o.next}s=s.next}while(s!==e)}function bu(e,t,i,r){let a=[];for(let n=0,s=t.length;n<s;n++){let o=t[n]*r,l=n<s-1?t[n+1]*r:e.length,h=bh(e,o,l,r,!1);h===h.next&&(h.steiner=!0),a.push(Nu(h))}a.sort(Cu);for(let n=0;n<a.length;n++)i=Ru(a[n],i);return i}function Cu(e,t){let i=e.x-t.x;if(i===0&&(i=e.y-t.y,i===0)){let r=(e.next.y-e.y)/(e.next.x-e.x),a=(t.next.y-t.y)/(t.next.x-t.x);i=r-a}return i}function Ru(e,t){let i=Pu(e,t);if(!i)return t;let r=Ph(i,e);return dr(r,r.next),dr(i,i.next)}function Pu(e,t){let i=t,r=e.x,a=e.y,n=-1/0,s;if(Gr(e,i))return i;do{if(Gr(e,i.next))return i.next;if(a<=i.y&&a>=i.next.y&&i.next.y!==i.y){let p=i.x+(a-i.y)*(i.next.x-i.x)/(i.next.y-i.y);if(p<=r&&p>n&&(n=p,s=i.x<i.next.x?i:i.next,p===r))return s}i=i.next}while(i!==t);if(!s)return null;let o=s,l=s.x,h=s.y,u=1/0;i=s;do{if(r>=i.x&&i.x>=l&&r!==i.x&&Ch(a<h?r:n,a,l,h,a<h?n:r,a,i.x,i.y)){let p=Math.abs(a-i.y)/(r-i.x);xa(i,e)&&(p<u||p===u&&(i.x>s.x||i.x===s.x&&Du(s,i)))&&(s=i,u=p)}i=i.next}while(i!==o);return s}function Du(e,t){return wt(e.prev,e,t.prev)<0&&wt(t.next,e,e.next)<0}function Iu(e,t,i,r){let a=e;do a.z===0&&(a.z=ro(a.x,a.y,t,i,r)),a.prevZ=a.prev,a.nextZ=a.next,a=a.next;while(a!==e);a.prevZ.nextZ=null,a.prevZ=null,Lu(a)}function Lu(e){let t,i=1;do{let r=e,a;e=null;let n=null;for(t=0;r;){t++;let s=r,o=0;for(let h=0;h<i&&(o++,s=s.nextZ,!!s);h++);let l=i;for(;o>0||l>0&&s;)o!==0&&(l===0||!s||r.z<=s.z)?(a=r,r=r.nextZ,o--):(a=s,s=s.nextZ,l--),n?n.nextZ=a:e=a,a.prevZ=n,n=a;r=s}n.nextZ=null,i*=2}while(t>1);return e}function ro(e,t,i,r,a){return e=(e-i)*a|0,t=(t-r)*a|0,e=(e|e<<8)&16711935,e=(e|e<<4)&252645135,e=(e|e<<2)&858993459,e=(e|e<<1)&1431655765,t=(t|t<<8)&16711935,t=(t|t<<4)&252645135,t=(t|t<<2)&858993459,t=(t|t<<1)&1431655765,e|t<<1}function Nu(e){let t=e,i=e;do(t.x<i.x||t.x===i.x&&t.y<i.y)&&(i=t),t=t.next;while(t!==e);return i}function Ch(e,t,i,r,a,n,s,o){return(a-s)*(t-o)>=(e-s)*(n-o)&&(e-s)*(r-o)>=(i-s)*(t-o)&&(i-s)*(n-o)>=(a-s)*(r-o)}function sa(e,t,i,r,a,n,s,o){return!(e===s&&t===o)&&Ch(e,t,i,r,a,n,s,o)}function Uu(e,t){return e.next.i!==t.i&&e.prev.i!==t.i&&!Bu(e,t)&&(xa(e,t)&&xa(t,e)&&Fu(e,t)&&(wt(e.prev,e,t.prev)||wt(e,t.prev,t))||Gr(e,t)&&wt(e.prev,e,e.next)>0&&wt(t.prev,t,t.next)>0)}function wt(e,t,i){return(t.y-e.y)*(i.x-t.x)-(t.x-e.x)*(i.y-t.y)}function Gr(e,t){return e.x===t.x&&e.y===t.y}function Rh(e,t,i,r){let a=qa(wt(e,t,i)),n=qa(wt(e,t,r)),s=qa(wt(i,r,e)),o=qa(wt(i,r,t));return!!(a!==n&&s!==o||a===0&&Ja(e,i,t)||n===0&&Ja(e,r,t)||s===0&&Ja(i,e,r)||o===0&&Ja(i,t,r))}function Ja(e,t,i){return t.x<=Math.max(e.x,i.x)&&t.x>=Math.min(e.x,i.x)&&t.y<=Math.max(e.y,i.y)&&t.y>=Math.min(e.y,i.y)}function qa(e){return e>0?1:e<0?-1:0}function Bu(e,t){let i=e;do{if(i.i!==e.i&&i.next.i!==e.i&&i.i!==t.i&&i.next.i!==t.i&&Rh(i,i.next,e,t))return!0;i=i.next}while(i!==e);return!1}function xa(e,t){return wt(e.prev,e,e.next)<0?wt(e,t,e.next)>=0&&wt(e,e.prev,t)>=0:wt(e,t,e.prev)<0||wt(e,e.next,t)<0}function Fu(e,t){let i=e,r=!1,a=(e.x+t.x)/2,n=(e.y+t.y)/2;do i.y>n!=i.next.y>n&&i.next.y!==i.y&&a<(i.next.x-i.x)*(n-i.y)/(i.next.y-i.y)+i.x&&(r=!r),i=i.next;while(i!==e);return r}function Ph(e,t){let i=ao(e.i,e.x,e.y),r=ao(t.i,t.x,t.y),a=e.next,n=t.prev;return e.next=t,t.prev=e,i.next=a,a.prev=i,r.next=i,i.prev=r,n.next=r,r.prev=n,r}function ol(e,t,i,r){let a=ao(e,t,i);return r?(a.next=r.next,a.prev=r,r.next.prev=a,r.next=a):(a.prev=a,a.next=a),a}function Sa(e){e.next.prev=e.prev,e.prev.next=e.next,e.prevZ&&(e.prevZ.nextZ=e.nextZ),e.nextZ&&(e.nextZ.prevZ=e.prevZ)}function ao(e,t,i){return{i:e,x:t,y:i,prev:null,next:null,z:0,prevZ:null,nextZ:null,steiner:!1}}function Ou(e,t,i,r){let a=0;for(let n=t,s=i-r;n<i;n+=r)a+=(e[s]-e[n])*(e[n+1]+e[s+1]),s=n;return a}var Hu=class{static triangulate(e,t,i=2){return Su(e,t,i)}},Za=class Dh{static area(t){let i=t.length,r=0;for(let a=i-1,n=0;n<i;a=n++)r+=t[a].x*t[n].y-t[n].x*t[a].y;return r*.5}static isClockWise(t){return Dh.area(t)<0}static triangulateShape(t,i){let r=[],a=[],n=[];ll(t),hl(r,t);let s=t.length;i.forEach(ll);for(let l=0;l<i.length;l++)a.push(s),s+=i[l].length,hl(r,i[l]);let o=Hu.triangulate(r,a);for(let l=0;l<o.length;l+=3)n.push(o.slice(l,l+3));return n}};function ll(e){let t=e.length;t>2&&e[t-1].equals(e[0])&&e.pop()}function hl(e,t){for(let i=0;i<t.length;i++)e.push(t[i].x),e.push(t[i].y)}var fn=class Ih extends Jt{constructor(t=new pa([new _e(.5,.5),new _e(-.5,.5),new _e(-.5,-.5),new _e(.5,-.5)]),i={}){super(),this.type="ExtrudeGeometry",this.parameters={shapes:t,options:i},t=Array.isArray(t)?t:[t];let r=this,a=[],n=[];for(let o=0,l=t.length;o<l;o++){let h=t[o];s(h)}this.setAttribute("position",new St(a,3)),this.setAttribute("uv",new St(n,2)),this.computeVertexNormals();function s(o){let l=[],h=i.curveSegments!==void 0?i.curveSegments:12,u=i.steps!==void 0?i.steps:1,p=i.depth!==void 0?i.depth:1,c=i.bevelEnabled!==void 0?i.bevelEnabled:!0,A=i.bevelThickness!==void 0?i.bevelThickness:.2,_=i.bevelSize!==void 0?i.bevelSize:A-.1,M=i.bevelOffset!==void 0?i.bevelOffset:0,f=i.bevelSegments!==void 0?i.bevelSegments:3,d=i.extrudePath,w=i.UVGenerator!==void 0?i.UVGenerator:zu,b,x=!1,E,T,C,m;if(d){b=d.getSpacedPoints(u),x=!0,c=!1;let ie=d.isCatmullRomCurve3?d.closed:!1;E=d.computeFrenetFrames(u,ie),T=new F,C=new F,m=new F}c||(f=0,A=0,_=0,M=0);let S=o.extractPoints(h),H=S.shape,I=S.holes;if(!Za.isClockWise(H)){H=H.reverse();for(let ie=0,$=I.length;ie<$;ie++){let ce=I[ie];Za.isClockWise(ce)&&(I[ie]=ce.reverse())}}function L(ie){let $=10000000000000001e-36,ce=ie[0];for(let Me=1;Me<=ie.length;Me++){let Te=Me%ie.length,De=ie[Te],Ge=De.x-ce.x,Oe=De.y-ce.y,je=Ge*Ge+Oe*Oe,P=Math.max(Math.abs(De.x),Math.abs(De.y),Math.abs(ce.x),Math.abs(ce.y)),At=$*P*P;if(je<=At){ie.splice(Te,1),Me--;continue}ce=De}}L(H),I.forEach(L);let Q=I.length,D=H;for(let ie=0;ie<Q;ie++){let $=I[ie];H=H.concat($)}function O(ie,$,ce){return $||Xe("ExtrudeGeometry: vec does not exist"),ie.clone().addScaledVector($,ce)}let q=H.length;function k(ie,$,ce){let Me,Te,De,Ge=ie.x-$.x,Oe=ie.y-$.y,je=ce.x-ie.x,P=ce.y-ie.y,At=Ge*Ge+Oe*Oe,tt=Ge*P-Oe*je;if(Math.abs(tt)>Number.EPSILON){let it=Math.sqrt(At),y=Math.sqrt(je*je+P*P),g=$.x-Oe/it,N=$.y+Ge/it,W=ce.x-P/y,te=ce.y+je/y,Z=((W-g)*P-(te-N)*je)/(Ge*P-Oe*je);Me=g+Ge*Z-ie.x,Te=N+Oe*Z-ie.y;let fe=Me*Me+Te*Te;if(fe<=2)return new _e(Me,Te);De=Math.sqrt(fe/2)}else{let it=!1;Ge>Number.EPSILON?je>Number.EPSILON&&(it=!0):Ge<-Number.EPSILON?je<-Number.EPSILON&&(it=!0):Math.sign(Oe)===Math.sign(P)&&(it=!0),it?(Me=-Oe,Te=Ge,De=Math.sqrt(At)):(Me=Ge,Te=Oe,De=Math.sqrt(At/2))}return new _e(Me/De,Te/De)}let de=[];for(let ie=0,$=D.length,ce=$-1,Me=ie+1;ie<$;ie++,ce++,Me++)ce===$&&(ce=0),Me===$&&(Me=0),de[ie]=k(D[ie],D[ce],D[Me]);let X=[],K,re=de.concat();for(let ie=0,$=Q;ie<$;ie++){let ce=I[ie];K=[];for(let Me=0,Te=ce.length,De=Te-1,Ge=Me+1;Me<Te;Me++,De++,Ge++)De===Te&&(De=0),Ge===Te&&(Ge=0),K[Me]=k(ce[Me],ce[De],ce[Ge]);X.push(K),re=re.concat(K)}let ke;if(f===0)ke=Za.triangulateShape(D,I);else{let ie=[],$=[];for(let ce=0;ce<f;ce++){let Me=ce/f,Te=A*Math.cos(Me*Math.PI/2),De=_*Math.sin(Me*Math.PI/2)+M;for(let Ge=0,Oe=D.length;Ge<Oe;Ge++){let je=O(D[Ge],de[Ge],De);J(je.x,je.y,-Te),Me===0&&ie.push(je)}for(let Ge=0,Oe=Q;Ge<Oe;Ge++){let je=I[Ge];K=X[Ge];let P=[];for(let At=0,tt=je.length;At<tt;At++){let it=O(je[At],K[At],De);J(it.x,it.y,-Te),Me===0&&P.push(it)}Me===0&&$.push(P)}}ke=Za.triangulateShape(ie,$)}let Ne=ke.length,mt=_+M;for(let ie=0;ie<q;ie++){let $=c?O(H[ie],re[ie],mt):H[ie];x?(C.copy(E.normals[0]).multiplyScalar($.x),T.copy(E.binormals[0]).multiplyScalar($.y),m.copy(b[0]).add(C).add(T),J(m.x,m.y,m.z)):J($.x,$.y,0)}for(let ie=1;ie<=u;ie++)for(let $=0;$<q;$++){let ce=c?O(H[$],re[$],mt):H[$];x?(C.copy(E.normals[ie]).multiplyScalar(ce.x),T.copy(E.binormals[ie]).multiplyScalar(ce.y),m.copy(b[ie]).add(C).add(T),J(m.x,m.y,m.z)):J(ce.x,ce.y,p/u*ie)}for(let ie=f-1;ie>=0;ie--){let $=ie/f,ce=A*Math.cos($*Math.PI/2),Me=_*Math.sin($*Math.PI/2)+M;for(let Te=0,De=D.length;Te<De;Te++){let Ge=O(D[Te],de[Te],Me);J(Ge.x,Ge.y,p+ce)}for(let Te=0,De=I.length;Te<De;Te++){let Ge=I[Te];K=X[Te];for(let Oe=0,je=Ge.length;Oe<je;Oe++){let P=O(Ge[Oe],K[Oe],Me);x?J(P.x,P.y+b[u-1].y,b[u-1].x+ce):J(P.x,P.y,p+ce)}}}Ye(),j();function Ye(){let ie=a.length/3;if(c){let $=0,ce=q*$;for(let Me=0;Me<Ne;Me++){let Te=ke[Me];we(Te[2]+ce,Te[1]+ce,Te[0]+ce)}$=u+f*2,ce=q*$;for(let Me=0;Me<Ne;Me++){let Te=ke[Me];we(Te[0]+ce,Te[1]+ce,Te[2]+ce)}}else{for(let $=0;$<Ne;$++){let ce=ke[$];we(ce[2],ce[1],ce[0])}for(let $=0;$<Ne;$++){let ce=ke[$];we(ce[0]+q*u,ce[1]+q*u,ce[2]+q*u)}}r.addGroup(ie,a.length/3-ie,0)}function j(){let ie=a.length/3,$=0;ae(D,$),$+=D.length;for(let ce=0,Me=I.length;ce<Me;ce++){let Te=I[ce];ae(Te,$),$+=Te.length}r.addGroup(ie,a.length/3-ie,1)}function ae(ie,$){let ce=ie.length;for(;--ce>=0;){let Me=ce,Te=ce-1;Te<0&&(Te=ie.length-1);for(let De=0,Ge=u+f*2;De<Ge;De++){let Oe=q*De,je=q*(De+1),P=$+Me+Oe,At=$+Te+Oe,tt=$+Te+je,it=$+Me+je;Fe(P,At,tt,it)}}}function J(ie,$,ce){l.push(ie),l.push($),l.push(ce)}function we(ie,$,ce){ge(ie),ge($),ge(ce);let Me=a.length/3,Te=w.generateTopUV(r,a,Me-3,Me-2,Me-1);$e(Te[0]),$e(Te[1]),$e(Te[2])}function Fe(ie,$,ce,Me){ge(ie),ge($),ge(Me),ge($),ge(ce),ge(Me);let Te=a.length/3,De=w.generateSideWallUV(r,a,Te-6,Te-3,Te-2,Te-1);$e(De[0]),$e(De[1]),$e(De[3]),$e(De[1]),$e(De[2]),$e(De[3])}function ge(ie){a.push(l[ie*3+0]),a.push(l[ie*3+1]),a.push(l[ie*3+2])}function $e(ie){n.push(ie.x),n.push(ie.y)}}}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}toJSON(){let t=super.toJSON(),i=this.parameters.shapes,r=this.parameters.options;return Gu(i,r,t)}static fromJSON(t,i){let r=[];for(let n=0,s=t.shapes.length;n<s;n++){let o=i[t.shapes[n]];r.push(o)}let a=t.options.extrudePath;return a!==void 0&&(t.options.extrudePath=new io[a.type]().fromJSON(a)),new Ih(r,t.options)}},zu={generateTopUV:function(e,t,i,r,a){let n=t[i*3],s=t[i*3+1],o=t[r*3],l=t[r*3+1],h=t[a*3],u=t[a*3+1];return[new _e(n,s),new _e(o,l),new _e(h,u)]},generateSideWallUV:function(e,t,i,r,a,n){let s=t[i*3],o=t[i*3+1],l=t[i*3+2],h=t[r*3],u=t[r*3+1],p=t[r*3+2],c=t[a*3],A=t[a*3+1],_=t[a*3+2],M=t[n*3],f=t[n*3+1],d=t[n*3+2];return Math.abs(o-u)<Math.abs(s-h)?[new _e(s,1-l),new _e(h,1-p),new _e(c,1-_),new _e(M,1-d)]:[new _e(o,1-l),new _e(u,1-p),new _e(A,1-_),new _e(f,1-d)]}};function Gu(e,t,i){if(i.shapes=[],Array.isArray(e))for(let r=0,a=e.length;r<a;r++){let n=e[r];i.shapes.push(n.uuid)}else i.shapes.push(e.uuid);return i.options=Object.assign({},t),t.extrudePath!==void 0&&(i.options.extrudePath=t.extrudePath.toJSON()),i}var Vu=class Lh extends Jt{constructor(t=[new _e(0,-.5),new _e(.5,0),new _e(0,.5)],i=12,r=0,a=Math.PI*2){super(),this.type="LatheGeometry",this.parameters={points:t,segments:i,phiStart:r,phiLength:a},i=Math.floor(i),a=nt(a,0,Math.PI*2);let n=[],s=[],o=[],l=[],h=[],u=1/i,p=new F,c=new _e,A=new F,_=new F,M=new F,f=0,d=0;for(let w=0;w<=t.length-1;w++)switch(w){case 0:f=t[w+1].x-t[w].x,d=t[w+1].y-t[w].y,A.x=d*1,A.y=-f,A.z=d*0,M.copy(A),A.normalize(),l.push(A.x,A.y,A.z);break;case t.length-1:l.push(M.x,M.y,M.z);break;default:f=t[w+1].x-t[w].x,d=t[w+1].y-t[w].y,A.x=d*1,A.y=-f,A.z=d*0,_.copy(A),A.x+=M.x,A.y+=M.y,A.z+=M.z,A.normalize(),l.push(A.x,A.y,A.z),M.copy(_)}for(let w=0;w<=i;w++){let b=r+w*u*a,x=Math.sin(b),E=Math.cos(b);for(let T=0;T<=t.length-1;T++){p.x=t[T].x*x,p.y=t[T].y,p.z=t[T].x*E,s.push(p.x,p.y,p.z),c.x=w/i,c.y=T/(t.length-1),o.push(c.x,c.y);let C=l[3*T+0]*x,m=l[3*T+1],S=l[3*T+0]*E;h.push(C,m,S)}}for(let w=0;w<i;w++)for(let b=0;b<t.length-1;b++){let x=b+w*t.length,E=x,T=x+t.length,C=x+t.length+1,m=x+1;n.push(E,T,m),n.push(C,m,T)}this.setIndex(n),this.setAttribute("position",new St(s,3)),this.setAttribute("uv",new St(o,2)),this.setAttribute("normal",new St(h,3))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Lh(t.points,t.segments,t.phiStart,t.phiLength)}},En=class Nh extends Jt{constructor(t=1,i=1,r=1,a=1){super(),this.type="PlaneGeometry",this.parameters={width:t,height:i,widthSegments:r,heightSegments:a};let n=t/2,s=i/2,o=Math.floor(r),l=Math.floor(a),h=o+1,u=l+1,p=t/o,c=i/l,A=[],_=[],M=[],f=[];for(let d=0;d<u;d++){let w=d*c-s;for(let b=0;b<h;b++){let x=b*p-n;_.push(x,-w,0),M.push(0,0,1),f.push(b/o),f.push(1-d/l)}}for(let d=0;d<l;d++)for(let w=0;w<o;w++){let b=w+h*d,x=w+h*(d+1),E=w+1+h*(d+1),T=w+1+h*d;A.push(b,x,T),A.push(x,E,T)}this.setIndex(A),this.setAttribute("position",new St(_,3)),this.setAttribute("normal",new St(M,3)),this.setAttribute("uv",new St(f,2))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Nh(t.width,t.height,t.widthSegments,t.heightSegments)}},$a=class Uh extends Jt{constructor(t=1,i=32,r=16,a=0,n=Math.PI*2,s=0,o=Math.PI){super(),this.type="SphereGeometry",this.parameters={radius:t,widthSegments:i,heightSegments:r,phiStart:a,phiLength:n,thetaStart:s,thetaLength:o},i=Math.max(3,Math.floor(i)),r=Math.max(2,Math.floor(r));let l=Math.min(s+o,Math.PI),h=0,u=[],p=new F,c=new F,A=[],_=[],M=[],f=[];for(let d=0;d<=r;d++){let w=[],b=d/r,x=s+b*o,E=t*Math.cos(x),T=Math.sqrt(t*t-E*E),C=0;d===0&&s===0?C=.5/i:d===r&&l===Math.PI&&(C=-.5/i);for(let m=0;m<=i;m++){let S=m/i,H=a+S*n;p.x=-T*Math.cos(H),p.y=E,p.z=T*Math.sin(H),_.push(p.x,p.y,p.z),c.copy(p).normalize(),M.push(c.x,c.y,c.z),f.push(S+C,1-b),w.push(h++)}u.push(w)}for(let d=0;d<r;d++)for(let w=0;w<i;w++){let b=u[d][w+1],x=u[d][w],E=u[d+1][w],T=u[d+1][w+1];(d!==0||s>0)&&A.push(b,x,T),(d!==r-1||l<Math.PI)&&A.push(x,E,T)}this.setIndex(A),this.setAttribute("position",new St(_,3)),this.setAttribute("normal",new St(M,3)),this.setAttribute("uv",new St(f,2))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Uh(t.radius,t.widthSegments,t.heightSegments,t.phiStart,t.phiLength,t.thetaStart,t.thetaLength)}},ku=class Bh extends Jt{constructor(t=1,i=.4,r=12,a=48,n=Math.PI*2,s=0,o=Math.PI*2){super(),this.type="TorusGeometry",this.parameters={radius:t,tube:i,radialSegments:r,tubularSegments:a,arc:n,thetaStart:s,thetaLength:o},r=Math.floor(r),a=Math.floor(a);let l=[],h=[],u=[],p=[],c=new F,A=new F,_=new F;for(let M=0;M<=r;M++){let f=s+M/r*o;for(let d=0;d<=a;d++){let w=d/a*n;A.x=(t+i*Math.cos(f))*Math.cos(w),A.y=(t+i*Math.cos(f))*Math.sin(w),A.z=i*Math.sin(f),h.push(A.x,A.y,A.z),c.x=t*Math.cos(w),c.y=t*Math.sin(w),_.subVectors(A,c).normalize(),u.push(_.x,_.y,_.z),p.push(d/a),p.push(M/r)}}for(let M=1;M<=r;M++)for(let f=1;f<=a;f++){let d=(a+1)*M+f-1,w=(a+1)*(M-1)+f-1,b=(a+1)*(M-1)+f,x=(a+1)*M+f;l.push(d,w,x),l.push(w,b,x)}this.setIndex(l),this.setAttribute("position",new St(h,3)),this.setAttribute("normal",new St(u,3)),this.setAttribute("uv",new St(p,2))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Bh(t.radius,t.tube,t.radialSegments,t.tubularSegments,t.arc,t.thetaStart,t.thetaLength)}};function Vr(e){let t={};for(let i in e){t[i]={};for(let r in e[i]){let a=e[i][r];if(cl(a))a.isRenderTargetTexture?(Qe("UniformsUtils: Textures of render targets cannot be cloned via cloneUniforms() or mergeUniforms()."),t[i][r]=null):t[i][r]=a.clone();else if(Array.isArray(a))if(cl(a[0])){let n=[];for(let s=0,o=a.length;s<o;s++)n[s]=a[s].clone();t[i][r]=n}else t[i][r]=a.slice();else t[i][r]=a}}return t}function Qt(e){let t={};for(let i=0;i<e.length;i++){let r=Vr(e[i]);for(let a in r)t[a]=r[a]}return t}function cl(e){return e&&(e.isColor||e.isMatrix3||e.isMatrix4||e.isVector2||e.isVector3||e.isVector4||e.isTexture||e.isQuaternion)}function Wu(e){let t=[];for(let i=0;i<e.length;i++)t.push(e[i].clone());return t}function Fh(e){let t=e.getRenderTarget();return t===null?e.outputColorSpace:t.isXRRenderTarget===!0?t.texture.colorSpace:dt.workingColorSpace}var Qu={clone:Vr,merge:Qt},Xu=`void main() {
	gl_Position = projectionMatrix * modelViewMatrix * vec4( position, 1.0 );
}`,ju=`void main() {
	gl_FragColor = vec4( 1.0, 0.0, 0.0, 1.0 );
}`,Pi=class extends Ea{constructor(e){super(),this.isShaderMaterial=!0,this.type="ShaderMaterial",this.defines={},this.uniforms={},this.uniformsGroups=[],this.vertexShader=Xu,this.fragmentShader=ju,this.linewidth=1,this.wireframe=!1,this.wireframeLinewidth=1,this.fog=!1,this.lights=!1,this.clipping=!1,this.forceSinglePass=!0,this.extensions={clipCullDistance:!1,multiDraw:!1},this.defaultAttributeValues={color:[1,1,1],uv:[0,0],uv1:[0,0]},this.index0AttributeName=void 0,this.uniformsNeedUpdate=!1,this.glslVersion=null,e!==void 0&&this.setValues(e)}copy(e){return super.copy(e),this.fragmentShader=e.fragmentShader,this.vertexShader=e.vertexShader,this.uniforms=Vr(e.uniforms),this.uniformsGroups=Wu(e.uniformsGroups),this.defines=Object.assign({},e.defines),this.wireframe=e.wireframe,this.wireframeLinewidth=e.wireframeLinewidth,this.fog=e.fog,this.lights=e.lights,this.clipping=e.clipping,this.extensions=Object.assign({},e.extensions),this.glslVersion=e.glslVersion,this.defaultAttributeValues=Object.assign({},e.defaultAttributeValues),this.index0AttributeName=e.index0AttributeName,this.uniformsNeedUpdate=e.uniformsNeedUpdate,this}toJSON(e){let t=super.toJSON(e);t.glslVersion=this.glslVersion,t.uniforms={};for(let r in this.uniforms){let a=this.uniforms[r].value;a&&a.isTexture?t.uniforms[r]={type:"t",value:a.toJSON(e).uuid}:a&&a.isColor?t.uniforms[r]={type:"c",value:a.getHex()}:a&&a.isVector2?t.uniforms[r]={type:"v2",value:a.toArray()}:a&&a.isVector3?t.uniforms[r]={type:"v3",value:a.toArray()}:a&&a.isVector4?t.uniforms[r]={type:"v4",value:a.toArray()}:a&&a.isMatrix3?t.uniforms[r]={type:"m3",value:a.toArray()}:a&&a.isMatrix4?t.uniforms[r]={type:"m4",value:a.toArray()}:t.uniforms[r]={value:a}}Object.keys(this.defines).length>0&&(t.defines=this.defines),t.vertexShader=this.vertexShader,t.fragmentShader=this.fragmentShader,t.lights=this.lights,t.clipping=this.clipping;let i={};for(let r in this.extensions)this.extensions[r]===!0&&(i[r]=!0);return Object.keys(i).length>0&&(t.extensions=i),t}fromJSON(e,t){if(super.fromJSON(e,t),e.uniforms!==void 0)for(let i in e.uniforms){let r=e.uniforms[i];switch(this.uniforms[i]={},r.type){case"t":this.uniforms[i].value=t[r.value]||null;break;case"c":this.uniforms[i].value=new Ze().setHex(r.value);break;case"v2":this.uniforms[i].value=new _e().fromArray(r.value);break;case"v3":this.uniforms[i].value=new F().fromArray(r.value);break;case"v4":this.uniforms[i].value=new Dt().fromArray(r.value);break;case"m3":this.uniforms[i].value=new et().fromArray(r.value);break;case"m4":this.uniforms[i].value=new xt().fromArray(r.value);break;default:this.uniforms[i].value=r.value}}if(e.defines!==void 0&&(this.defines=e.defines),e.vertexShader!==void 0&&(this.vertexShader=e.vertexShader),e.fragmentShader!==void 0&&(this.fragmentShader=e.fragmentShader),e.glslVersion!==void 0&&(this.glslVersion=e.glslVersion),e.extensions!==void 0)for(let i in e.extensions)this.extensions[i]=e.extensions[i];return e.lights!==void 0&&(this.lights=e.lights),e.clipping!==void 0&&(this.clipping=e.clipping),this}},Yu=class extends Pi{constructor(e){super(e),this.isRawShaderMaterial=!0,this.type="RawShaderMaterial"}},Ku=class extends Ea{constructor(e){super(),this.isMeshStandardMaterial=!0,this.type="MeshStandardMaterial",this.defines={STANDARD:""},this.color=new Ze(16777215),this.roughness=1,this.metalness=0,this.map=null,this.lightMap=null,this.lightMapIntensity=1,this.aoMap=null,this.aoMapIntensity=1,this.emissive=new Ze(0),this.emissiveIntensity=1,this.emissiveMap=null,this.bumpMap=null,this.bumpScale=1,this.normalMap=null,this.normalMapType=$s,this.normalScale=new _e(1,1),this.displacementMap=null,this.displacementScale=1,this.displacementBias=0,this.roughnessMap=null,this.metalnessMap=null,this.alphaMap=null,this.envMap=null,this.envMapRotation=new zr,this.envMapIntensity=1,this.wireframe=!1,this.wireframeLinewidth=1,this.wireframeLinecap="round",this.wireframeLinejoin="round",this.flatShading=!1,this.fog=!0,this.setValues(e)}copy(e){return super.copy(e),this.defines={STANDARD:""},this.color.copy(e.color),this.roughness=e.roughness,this.metalness=e.metalness,this.map=e.map,this.lightMap=e.lightMap,this.lightMapIntensity=e.lightMapIntensity,this.aoMap=e.aoMap,this.aoMapIntensity=e.aoMapIntensity,this.emissive.copy(e.emissive),this.emissiveMap=e.emissiveMap,this.emissiveIntensity=e.emissiveIntensity,this.bumpMap=e.bumpMap,this.bumpScale=e.bumpScale,this.normalMap=e.normalMap,this.normalMapType=e.normalMapType,this.normalScale.copy(e.normalScale),this.displacementMap=e.displacementMap,this.displacementScale=e.displacementScale,this.displacementBias=e.displacementBias,this.roughnessMap=e.roughnessMap,this.metalnessMap=e.metalnessMap,this.alphaMap=e.alphaMap,this.envMap=e.envMap,this.envMapRotation.copy(e.envMapRotation),this.envMapIntensity=e.envMapIntensity,this.wireframe=e.wireframe,this.wireframeLinewidth=e.wireframeLinewidth,this.wireframeLinecap=e.wireframeLinecap,this.wireframeLinejoin=e.wireframeLinejoin,this.flatShading=e.flatShading,this.fog=e.fog,this}},ir=class extends Ku{constructor(e){super(),this.isMeshPhysicalMaterial=!0,this.defines={STANDARD:"",PHYSICAL:""},this.type="MeshPhysicalMaterial",this.anisotropyRotation=0,this.anisotropyMap=null,this.clearcoatMap=null,this.clearcoatRoughness=0,this.clearcoatRoughnessMap=null,this.clearcoatNormalScale=new _e(1,1),this.clearcoatNormalMap=null,this.ior=1.5,Object.defineProperty(this,"reflectivity",{get:function(){return nt(2.5*(this.ior-1)/(this.ior+1),0,1)},set:function(t){this.ior=(1+.4*t)/(1-.4*t)}}),this.iridescenceMap=null,this.iridescenceIOR=1.3,this.iridescenceThicknessRange=[100,400],this.iridescenceThicknessMap=null,this.sheenColor=new Ze(0),this.sheenColorMap=null,this.sheenRoughness=1,this.sheenRoughnessMap=null,this.transmissionMap=null,this.thickness=0,this.thicknessMap=null,this.attenuationDistance=1/0,this.attenuationColor=new Ze(1,1,1),this.specularIntensity=1,this.specularIntensityMap=null,this.specularColor=new Ze(1,1,1),this.specularColorMap=null,this._anisotropy=0,this._clearcoat=0,this._dispersion=0,this._iridescence=0,this._retroreflectivity=0,this._sheen=0,this._transmission=0,this.setValues(e)}get anisotropy(){return this._anisotropy}set anisotropy(e){this._anisotropy>0!=e>0&&this.version++,this._anisotropy=e}get clearcoat(){return this._clearcoat}set clearcoat(e){this._clearcoat>0!=e>0&&this.version++,this._clearcoat=e}get iridescence(){return this._iridescence}set iridescence(e){this._iridescence>0!=e>0&&this.version++,this._iridescence=e}get dispersion(){return this._dispersion}set dispersion(e){this._dispersion>0!=e>0&&this.version++,this._dispersion=e}get retroreflectivity(){return this._retroreflectivity}set retroreflectivity(e){this._retroreflectivity>0!=e>0&&this.version++,this._retroreflectivity=e}get sheen(){return this._sheen}set sheen(e){this._sheen>0!=e>0&&this.version++,this._sheen=e}get transmission(){return this._transmission}set transmission(e){this._transmission>0!=e>0&&this.version++,this._transmission=e}copy(e){return super.copy(e),this.defines={STANDARD:"",PHYSICAL:""},this.anisotropy=e.anisotropy,this.anisotropyRotation=e.anisotropyRotation,this.anisotropyMap=e.anisotropyMap,this.clearcoat=e.clearcoat,this.clearcoatMap=e.clearcoatMap,this.clearcoatRoughness=e.clearcoatRoughness,this.clearcoatRoughnessMap=e.clearcoatRoughnessMap,this.clearcoatNormalMap=e.clearcoatNormalMap,this.clearcoatNormalScale.copy(e.clearcoatNormalScale),this.dispersion=e.dispersion,this.ior=e.ior,this.iridescence=e.iridescence,this.iridescenceMap=e.iridescenceMap,this.iridescenceIOR=e.iridescenceIOR,this.iridescenceThicknessRange=[...e.iridescenceThicknessRange],this.iridescenceThicknessMap=e.iridescenceThicknessMap,this.retroreflectivity=e.retroreflectivity,this.sheen=e.sheen,this.sheenColor.copy(e.sheenColor),this.sheenColorMap=e.sheenColorMap,this.sheenRoughness=e.sheenRoughness,this.sheenRoughnessMap=e.sheenRoughnessMap,this.transmission=e.transmission,this.transmissionMap=e.transmissionMap,this.thickness=e.thickness,this.thicknessMap=e.thicknessMap,this.attenuationDistance=e.attenuationDistance,this.attenuationColor.copy(e.attenuationColor),this.specularIntensity=e.specularIntensity,this.specularIntensityMap=e.specularIntensityMap,this.specularColor.copy(e.specularColor),this.specularColorMap=e.specularColorMap,this}},Ju=class extends Ea{constructor(e){super(),this.isMeshDepthMaterial=!0,this.type="MeshDepthMaterial",this.depthPacking=Sc,this.map=null,this.alphaMap=null,this.displacementMap=null,this.displacementScale=1,this.displacementBias=0,this.wireframe=!1,this.wireframeLinewidth=1,this.setValues(e)}copy(e){return super.copy(e),this.depthPacking=e.depthPacking,this.map=e.map,this.alphaMap=e.alphaMap,this.displacementMap=e.displacementMap,this.displacementScale=e.displacementScale,this.displacementBias=e.displacementBias,this.wireframe=e.wireframe,this.wireframeLinewidth=e.wireframeLinewidth,this}},qu=class extends Ea{constructor(e){super(),this.isMeshDistanceMaterial=!0,this.type="MeshDistanceMaterial",this.map=null,this.alphaMap=null,this.displacementMap=null,this.displacementScale=1,this.displacementBias=0,this.setValues(e)}copy(e){return super.copy(e),this.map=e.map,this.alphaMap=e.alphaMap,this.displacementMap=e.displacementMap,this.displacementScale=e.displacementScale,this.displacementBias=e.displacementBias,this}};function Cr(e,t){return!e||e.constructor===t?e:typeof t.BYTES_PER_ELEMENT=="number"?new t(e):Array.prototype.slice.call(e)}function ns(e){return e!==void 0&&e.inTangents!==void 0&&e.outTangents!==void 0}var Ta=class{constructor(e,t,i,r){this.parameterPositions=e,this._cachedIndex=0,this.resultBuffer=r!==void 0?r:new t.constructor(i),this.sampleValues=t,this.valueSize=i,this.settings=null,this.DefaultSettings_={}}evaluate(e){let t=this.parameterPositions,i=this._cachedIndex,r=t[i],a=t[i-1];i:{e:{let n;t:{r:if(!(e<r)){for(let s=i+2;;){if(r===void 0){if(e<a)break r;return i=t.length,this._cachedIndex=i,this.copySampleValue_(i-1)}if(i===s)break;if(a=r,r=t[++i],e<r)break e}n=t.length;break t}if(!(e>=a)){let s=t[1];e<s&&(i=2,a=s);for(let o=i-2;;){if(a===void 0)return this._cachedIndex=0,this.copySampleValue_(0);if(i===o)break;if(r=a,a=t[--i-1],e>=a)break e}n=i,i=0;break t}break i}for(;i<n;){let s=i+n>>>1;e<t[s]?n=s:i=s+1}if(r=t[i],a=t[i-1],a===void 0)return this._cachedIndex=0,this.copySampleValue_(0);if(r===void 0)return i=t.length,this._cachedIndex=i,this.copySampleValue_(i-1)}this._cachedIndex=i,this.intervalChanged_(i,a,r)}return this.interpolate_(i,a,e,r)}getSettings_(){return this.settings||this.DefaultSettings_}copySampleValue_(e){let t=this.resultBuffer,i=this.sampleValues,r=this.valueSize,a=e*r;for(let n=0;n!==r;++n)t[n]=i[a+n];return t}interpolate_(){throw new Error("THREE.Interpolant: Call to abstract method.")}intervalChanged_(){}},Zu=class extends Ta{constructor(e,t,i,r){super(e,t,i,r),this._weightPrev=-0,this._offsetPrev=-0,this._weightNext=-0,this._offsetNext=-0,this.DefaultSettings_={endingStart:Lo,endingEnd:Lo}}intervalChanged_(e,t,i){let r=this.parameterPositions,a=e-2,n=e+1,s=r[a],o=r[n];if(s===void 0)switch(this.getSettings_().endingStart){case No:a=e,s=2*t-i;break;case Uo:a=r.length-2,s=t+r[a]-r[a+1];break;default:a=e,s=i}if(o===void 0)switch(this.getSettings_().endingEnd){case No:n=e,o=2*i-t;break;case Uo:n=1,o=i+r[1]-r[0];break;default:n=e-1,o=t}let l=(i-t)*.5,h=this.valueSize;this._weightPrev=l/(t-s),this._weightNext=l/(o-i),this._offsetPrev=a*h,this._offsetNext=n*h}interpolate_(e,t,i,r){let a=this.resultBuffer,n=this.sampleValues,s=this.valueSize,o=e*s,l=o-s,h=this._offsetPrev,u=this._offsetNext,p=this._weightPrev,c=this._weightNext,A=(i-t)/(r-t),_=A*A,M=_*A,f=-p*M+2*p*_-p*A,d=(1+p)*M+(-1.5-2*p)*_+(-.5+p)*A+1,w=(-1-c)*M+(1.5+c)*_+.5*A,b=c*M-c*_;for(let x=0;x!==s;++x)a[x]=f*n[h+x]+d*n[l+x]+w*n[o+x]+b*n[u+x];return a}},$u=class extends Ta{constructor(e,t,i,r){super(e,t,i,r)}interpolate_(e,t,i,r){let a=this.resultBuffer,n=this.sampleValues,s=this.valueSize,o=e*s,l=o-s,h=(i-t)/(r-t),u=1-h;for(let p=0;p!==s;++p)a[p]=n[l+p]*u+n[o+p]*h;return a}},ed=class extends Ta{constructor(e,t,i,r){super(e,t,i,r)}interpolate_(e){return this.copySampleValue_(e-1)}},td=class extends Ta{interpolate_(e,t,i,r){let a=this.resultBuffer,n=this.sampleValues,s=this.valueSize,o=e*s,l=o-s,h=this.inTangents,u=this.outTangents;if(!h||!u){let A=(i-t)/(r-t),_=1-A;for(let M=0;M!==s;++M)a[M]=n[l+M]*_+n[o+M]*A;return a}let p=s*2,c=e-1;for(let A=0;A!==s;++A){let _=n[l+A],M=n[o+A],f=c*p+A*2,d=u[f],w=u[f+1],b=e*p+A*2,x=h[b],E=h[b+1],T=rd(i,t,d,x,r);a[A]=Oh(T,_,w,E,M)}return a}};function Oh(e,t,i,r,a){let n=1-e;return n*n*n*t+3*n*n*e*i+3*n*e*e*r+e*e*e*a}function id(e,t,i,r,a){let n=1-e;return 3*n*n*(i-t)+6*n*e*(r-i)+3*e*e*(a-r)}function rd(e,t,i,r,a){let n=(e-t)/(a-t);for(let s=0;s<8;s++){let o=Oh(n,t,i,r,a)-e;if(Math.abs(o)<1e-10)break;let l=id(n,t,i,r,a);if(Math.abs(l)<1e-10)break;n=Math.max(0,Math.min(1,n-o/l))}return n}var Ii=class{constructor(e,t,i,r){if(e===void 0)throw new Error("THREE.KeyframeTrack: track name is undefined");if(t===void 0||t.length===0)throw new Error("THREE.KeyframeTrack: no keyframes in track named "+e);this.name=e,this.times=Cr(t,this.TimeBufferType),this.values=Cr(i,this.ValueBufferType),this.setInterpolation(r||this.DefaultInterpolation)}static toJSON(e){let t=e.constructor,i;if(t.toJSON!==this.toJSON)i=t.toJSON(e);else{i={name:e.name,times:Cr(e.times,Array),values:Cr(e.values,Array)};let r=e.getInterpolation();r!==e.DefaultInterpolation&&(i.interpolation=r),ns(e.settings)&&(i.settings={inTangents:Cr(e.settings.inTangents,Array),outTangents:Cr(e.settings.outTangents,Array)})}return i.type=e.ValueTypeName,i}InterpolantFactoryMethodDiscrete(e){return new ed(this.times,this.values,this.getValueSize(),e)}InterpolantFactoryMethodLinear(e){return new $u(this.times,this.values,this.getValueSize(),e)}InterpolantFactoryMethodSmooth(e){return new Zu(this.times,this.values,this.getValueSize(),e)}InterpolantFactoryMethodBezier(e){let t=new td(this.times,this.values,this.getValueSize(),e);return this.settings&&(t.inTangents=this.settings.inTangents,t.outTangents=this.settings.outTangents),t}setInterpolation(e){let t;switch(e){case _n:t=this.InterpolantFactoryMethodDiscrete;break;case Zs:t=this.InterpolantFactoryMethodLinear;break;case Dn:t=this.InterpolantFactoryMethodSmooth;break;case Io:t=this.InterpolantFactoryMethodBezier;break}if(t===void 0){let i="unsupported interpolation for "+this.ValueTypeName+" keyframe track named "+this.name;if(this.createInterpolant===void 0)if(e!==this.DefaultInterpolation)this.setInterpolation(this.DefaultInterpolation);else throw new Error(i);return Qe("KeyframeTrack:",i),this}return this.createInterpolant=t,this}getInterpolation(){switch(this.createInterpolant){case this.InterpolantFactoryMethodDiscrete:return _n;case this.InterpolantFactoryMethodLinear:return Zs;case this.InterpolantFactoryMethodSmooth:return Dn;case this.InterpolantFactoryMethodBezier:return Io}}getValueSize(){return this.values.length/this.times.length}shift(e){if(e!==0){let t=this.times;for(let i=0,r=t.length;i!==r;++i)t[i]+=e}return this}scale(e){if(e!==1){let t=this.times;for(let i=0,r=t.length;i!==r;++i)t[i]*=e;ns(this.settings)&&(ul(this.settings.inTangents,e),ul(this.settings.outTangents,e))}return this}trim(e,t){let i=this.times,r=i.length,a=0,n=r-1;for(;a!==r&&i[a]<e;)++a;for(;n!==-1&&i[n]>t;)--n;if(++n,a!==0||n!==r){a>=n&&(n=Math.max(n,1),a=n-1);let s=this.getValueSize();this.times=i.slice(a,n),this.values=this.values.slice(a*s,n*s)}return this}validate(){let e=!0,t=this.getValueSize();t-Math.floor(t)!==0&&(Xe("KeyframeTrack: Invalid value size in track.",this),e=!1);let i=this.times,r=this.values,a=i.length;a===0&&(Xe("KeyframeTrack: Track is empty.",this),e=!1);let n=null;for(let s=0;s!==a;s++){let o=i[s];if(typeof o=="number"&&isNaN(o)){Xe("KeyframeTrack: Time is not a valid number.",this,s,o),e=!1;break}if(n!==null&&n>o){Xe("KeyframeTrack: Out of order keys.",this,s,o,n),e=!1;break}n=o}if(r!==void 0&&Lc(r))for(let s=0,o=r.length;s!==o;++s){let l=r[s];if(isNaN(l)){Xe("KeyframeTrack: Value is not a valid number.",this,s,l),e=!1;break}}return e}optimize(){let e=this.times.slice(),t=this.values.slice(),i=this.getValueSize(),r=this.getInterpolation()===Dn,a=e.length-1,n=1;for(let s=1;s<a;++s){let o=!1,l=e[s],h=e[s+1];if(l!==h&&(s!==1||l!==e[0]))if(r)o=!0;else{let u=s*i,p=u-i,c=u+i;for(let A=0;A!==i;++A){let _=t[u+A];if(_!==t[p+A]||_!==t[c+A]){o=!0;break}}}if(o){if(s!==n){e[n]=e[s];let u=s*i,p=n*i;for(let c=0;c!==i;++c)t[p+c]=t[u+c]}++n}}if(a>0){e[n]=e[a];for(let s=a*i,o=n*i,l=0;l!==i;++l)t[o+l]=t[s+l];++n}return n!==e.length?(this.times=e.slice(0,n),this.values=t.slice(0,n*i)):(this.times=e,this.values=t),this}clone(){let e=this.times.slice(),t=this.values.slice(),i=this.constructor,r=new i(this.name,e,t);return r.createInterpolant=this.createInterpolant,ns(this.settings)&&(r.settings={inTangents:this.settings.inTangents.slice(),outTangents:this.settings.outTangents.slice()}),r}};function ul(e,t){for(let i=0,r=e.length;i!==r;i+=2)e[i]*=t}Ii.prototype.ValueTypeName="";Ii.prototype.TimeBufferType=Float32Array;Ii.prototype.ValueBufferType=Float32Array;Ii.prototype.DefaultInterpolation=Zs;var ba=class extends Ii{constructor(e,t,i){super(e,t,i)}};ba.prototype.ValueTypeName="bool";ba.prototype.ValueBufferType=Array;ba.prototype.DefaultInterpolation=_n;ba.prototype.InterpolantFactoryMethodLinear=void 0;ba.prototype.InterpolantFactoryMethodSmooth=void 0;var ad=class extends Ii{constructor(e,t,i,r){super(e,t,i,r)}};ad.prototype.ValueTypeName="color";var nd=class extends Ii{constructor(e,t,i,r){super(e,t,i,r)}};nd.prototype.ValueTypeName="number";var sd=class extends Ta{constructor(e,t,i,r){super(e,t,i,r)}interpolate_(e,t,i,r){let a=this.resultBuffer,n=this.sampleValues,s=this.valueSize,o=(i-t)/(r-t),l=e*s;for(let h=l+s;l!==h;l+=4)Ti.slerpFlat(a,0,n,l-s,n,l,o);return a}},Hh=class extends Ii{constructor(e,t,i,r){super(e,t,i,r)}InterpolantFactoryMethodLinear(e){return new sd(this.times,this.values,this.getValueSize(),e)}};Hh.prototype.ValueTypeName="quaternion";Hh.prototype.InterpolantFactoryMethodSmooth=void 0;var Ca=class extends Ii{constructor(e,t,i){super(e,t,i)}};Ca.prototype.ValueTypeName="string";Ca.prototype.ValueBufferType=Array;Ca.prototype.DefaultInterpolation=_n;Ca.prototype.InterpolantFactoryMethodLinear=void 0;Ca.prototype.InterpolantFactoryMethodSmooth=void 0;var od=class extends Ii{constructor(e,t,i,r){super(e,t,i,r)}};od.prototype.ValueTypeName="vector";var ld=class{constructor(e,t,i){let r=this,a=!1,n=0,s=0,o,l=[];this.onStart=void 0,this.onLoad=e,this.onProgress=t,this.onError=i,this._abortController=null,this.itemStart=function(h){s++,a===!1&&r.onStart!==void 0&&r.onStart(h,n,s),a=!0},this.itemEnd=function(h){n++,r.onProgress!==void 0&&r.onProgress(h,n,s),n===s&&(a=!1,r.onLoad!==void 0&&r.onLoad())},this.itemError=function(h){r.onError!==void 0&&r.onError(h)},this.resolveURL=function(h){return h=h.normalize("NFC"),o?o(h):h},this.setURLModifier=function(h){return o=h,this},this.addHandler=function(h,u){return l.push(h,u),this},this.removeHandler=function(h){let u=l.indexOf(h);return u!==-1&&l.splice(u,2),this},this.getHandler=function(h){for(let u=0,p=l.length;u<p;u+=2){let c=l[u],A=l[u+1];if(c.global&&(c.lastIndex=0),c.test(h))return A}return null},this.abort=function(){return this.abortController.abort(),this._abortController=null,this}}get abortController(){return this._abortController||(this._abortController=new AbortController),this._abortController}},hd=new ld,cd=class{constructor(e){this.manager=e!==void 0?e:hd,this.crossOrigin="anonymous",this.withCredentials=!1,this.path="",this.resourcePath="",this.requestHeader={},typeof __THREE_DEVTOOLS__<"u"&&__THREE_DEVTOOLS__.dispatchEvent(new CustomEvent("observe",{detail:this}))}load(){}loadAsync(e,t){let i=this;return new Promise(function(r,a){i.load(e,r,t,a)})}parse(){}setCrossOrigin(e){return this.crossOrigin=e,this}setWithCredentials(e){return this.withCredentials=e,this}setPath(e){return this.path=e,this}setResourcePath(e){return this.resourcePath=e,this}setRequestHeader(e){return this.requestHeader=e,this}abort(){return this}};cd.DEFAULT_MATERIAL_NAME="__DEFAULT";var zh=class extends oi{constructor(e,t=1){super(),this.isLight=!0,this.type="Light",this.color=new Ze(e),this.intensity=t}copy(e,t){return super.copy(e,t),this.color.copy(e.color),this.intensity=e.intensity,this}toJSON(e){let t=super.toJSON(e);return t.object.color=this.color.getHex(),t.object.intensity=this.intensity,t}},ss=new xt,dl=new F,pl=new F,ud=class{constructor(e){this.camera=e,this.intensity=1,this.bias=0,this.biasNode=null,this.normalBias=0,this.radius=1,this.blurSamples=8,this.mapSize=new _e(512,512),this.mapType=ri,this.map=null,this.mapPass=null,this.matrix=new xt,this.autoUpdate=!0,this.needsUpdate=!1,this._frustum=new xo,this._frameExtents=new _e(1,1),this._viewportCount=1,this._viewports=[new Dt(0,0,1,1)]}getViewportCount(){return this._viewportCount}getCamera(){return this.camera}getFrustum(){return this._frustum}updateMatrices(e){let t=this.camera;dl.setFromMatrixPosition(e.matrixWorld),t.position.copy(dl),pl.setFromMatrixPosition(e.target.matrixWorld),t.lookAt(pl),t.updateMatrixWorld(),this._updateMatrix(t,this.matrix,this._frustum)}_updateMatrix(e,t,i,r){ss.multiplyMatrices(e.projectionMatrix,e.matrixWorldInverse),i.setFromProjectionMatrix(ss,e.coordinateSystem,e.reversedDepth);let a=this._frameExtents,n=r?r.z/a.x:1,s=r?r.w/a.y:1,o=r?r.x/a.x:0,l=r?r.y/a.y:0;e.coordinateSystem===ga||e.reversedDepth?t.set(.5*n,0,0,.5*n+o,0,.5*s,0,.5*s+l,0,0,1,0,0,0,0,1):t.set(.5*n,0,0,.5*n+o,0,.5*s,0,.5*s+l,0,0,.5,.5,0,0,0,1),t.multiply(ss)}getViewport(e){return this._viewports[e]}getFrameExtents(){return this._frameExtents}dispose(){this.map&&this.map.dispose(),this.mapPass&&this.mapPass.dispose()}copy(e){return this.camera=e.camera.clone(),this.intensity=e.intensity,this.bias=e.bias,this.radius=e.radius,this.autoUpdate=e.autoUpdate,this.needsUpdate=e.needsUpdate,this.normalBias=e.normalBias,this.blurSamples=e.blurSamples,this.mapSize.copy(e.mapSize),this.biasNode=e.biasNode,this}clone(){return new this.constructor().copy(this)}toJSON(){let e={};return e.intensity=this.intensity,e.bias=this.bias,e.normalBias=this.normalBias,e.radius=this.radius,e.blurSamples=this.blurSamples,e.mapSize=this.mapSize.toArray(),e.camera=this.camera.toJSON(!1).object,delete e.camera.matrix,e}},en=new F,tn=new Ti,Mi=new F,Gh=class extends oi{constructor(){super(),this.isCamera=!0,this.type="Camera",this.matrixWorldInverse=new xt,this.projectionMatrix=new xt,this.projectionMatrixInverse=new xt,this.coordinateSystem=wi,this._reversedDepth=!1}get reversedDepth(){return this._reversedDepth}copy(e,t){return super.copy(e,t),this.matrixWorldInverse.copy(e.matrixWorldInverse),this.projectionMatrix.copy(e.projectionMatrix),this.projectionMatrixInverse.copy(e.projectionMatrixInverse),this.coordinateSystem=e.coordinateSystem,this}getWorldDirection(e){return super.getWorldDirection(e).negate()}updateMatrixWorld(e){super.updateMatrixWorld(e),this.matrixWorld.decompose(en,tn,Mi),Mi.x===1&&Mi.y===1&&Mi.z===1?this.matrixWorldInverse.copy(this.matrixWorld).invert():this.matrixWorldInverse.compose(en,tn,Mi.set(1,1,1)).invert()}updateWorldMatrix(e,t,i=!1){super.updateWorldMatrix(e,t,i),this.matrixWorld.decompose(en,tn,Mi),Mi.x===1&&Mi.y===1&&Mi.z===1?this.matrixWorldInverse.copy(this.matrixWorld).invert():this.matrixWorldInverse.compose(en,tn,Mi.set(1,1,1)).invert()}clone(){return new this.constructor().copy(this)}},Ki=new F,Al=new _e,fl=new _e,ii=class extends Gh{constructor(e=50,t=1,i=.1,r=2e3){super(),this.isPerspectiveCamera=!0,this.type="PerspectiveCamera",this.fov=e,this.zoom=1,this.near=i,this.far=r,this.focus=10,this.aspect=t,this.view=null,this.filmGauge=35,this.filmOffset=0,this.updateProjectionMatrix()}copy(e,t){return super.copy(e,t),this.fov=e.fov,this.zoom=e.zoom,this.near=e.near,this.far=e.far,this.focus=e.focus,this.aspect=e.aspect,this.view=e.view===null?null:Object.assign({},e.view),this.filmGauge=e.filmGauge,this.filmOffset=e.filmOffset,this}setFocalLength(e){let t=.5*this.getFilmHeight()/e;this.fov=eo*2*Math.atan(t),this.updateProjectionMatrix()}getFocalLength(){let e=Math.tan(Nn*.5*this.fov);return .5*this.getFilmHeight()/e}getEffectiveFOV(){return eo*2*Math.atan(Math.tan(Nn*.5*this.fov)/this.zoom)}getFilmWidth(){return this.filmGauge*Math.min(this.aspect,1)}getFilmHeight(){return this.filmGauge/Math.max(this.aspect,1)}getViewBounds(e,t,i){Ki.set(-1,-1,.5).applyMatrix4(this.projectionMatrixInverse),t.set(Ki.x,Ki.y).multiplyScalar(-e/Ki.z),Ki.set(1,1,.5).applyMatrix4(this.projectionMatrixInverse),i.set(Ki.x,Ki.y).multiplyScalar(-e/Ki.z)}getViewSize(e,t){return this.getViewBounds(e,Al,fl),t.subVectors(fl,Al)}setViewOffset(e,t,i,r,a,n){this.aspect=e/t,this.view===null&&(this.view={enabled:!0,fullWidth:1,fullHeight:1,offsetX:0,offsetY:0,width:1,height:1}),this.view.enabled=!0,this.view.fullWidth=e,this.view.fullHeight=t,this.view.offsetX=i,this.view.offsetY=r,this.view.width=a,this.view.height=n,this.updateProjectionMatrix()}clearViewOffset(){this.view!==null&&(this.view.enabled=!1),this.updateProjectionMatrix()}updateProjectionMatrix(){let e=this.near,t=e*Math.tan(Nn*.5*this.fov)/this.zoom,i=2*t,r=this.aspect*i,a=-.5*r,n=this.view;if(this.view!==null&&this.view.enabled){let o=n.fullWidth,l=n.fullHeight;a+=n.offsetX*r/o,t-=n.offsetY*i/l,r*=n.width/o,i*=n.height/l}let s=this.filmOffset;s!==0&&(a+=e*s/this.getFilmWidth()),this.projectionMatrix.makePerspective(a,a+r,t,t-i,e,this.far,this.coordinateSystem,this.reversedDepth),this.projectionMatrixInverse.copy(this.projectionMatrix).invert()}toJSON(e){let t=super.toJSON(e);return t.object.fov=this.fov,t.object.zoom=this.zoom,t.object.near=this.near,t.object.far=this.far,t.object.focus=this.focus,t.object.aspect=this.aspect,this.view!==null&&(t.object.view=Object.assign({},this.view)),t.object.filmGauge=this.filmGauge,t.object.filmOffset=this.filmOffset,t}},Eo=class extends Gh{constructor(e=-1,t=1,i=1,r=-1,a=.1,n=2e3){super(),this.isOrthographicCamera=!0,this.type="OrthographicCamera",this.zoom=1,this.view=null,this.left=e,this.right=t,this.top=i,this.bottom=r,this.near=a,this.far=n,this.updateProjectionMatrix()}copy(e,t){return super.copy(e,t),this.left=e.left,this.right=e.right,this.top=e.top,this.bottom=e.bottom,this.near=e.near,this.far=e.far,this.zoom=e.zoom,this.view=e.view===null?null:Object.assign({},e.view),this}setViewOffset(e,t,i,r,a,n){this.view===null&&(this.view={enabled:!0,fullWidth:1,fullHeight:1,offsetX:0,offsetY:0,width:1,height:1}),this.view.enabled=!0,this.view.fullWidth=e,this.view.fullHeight=t,this.view.offsetX=i,this.view.offsetY=r,this.view.width=a,this.view.height=n,this.updateProjectionMatrix()}clearViewOffset(){this.view!==null&&(this.view.enabled=!1),this.updateProjectionMatrix()}updateProjectionMatrix(){let e=(this.right-this.left)/(2*this.zoom),t=(this.top-this.bottom)/(2*this.zoom),i=(this.right+this.left)/2,r=(this.top+this.bottom)/2,a=i-e,n=i+e,s=r+t,o=r-t;if(this.view!==null&&this.view.enabled){let l=(this.right-this.left)/this.view.fullWidth/this.zoom,h=(this.top-this.bottom)/this.view.fullHeight/this.zoom;a+=l*this.view.offsetX,n=a+l*this.view.width,s-=h*this.view.offsetY,o=s-h*this.view.height}this.projectionMatrix.makeOrthographic(a,n,s,o,this.near,this.far,this.coordinateSystem,this.reversedDepth),this.projectionMatrixInverse.copy(this.projectionMatrix).invert()}toJSON(e){let t=super.toJSON(e);return t.object.zoom=this.zoom,t.object.left=this.left,t.object.right=this.right,t.object.top=this.top,t.object.bottom=this.bottom,t.object.near=this.near,t.object.far=this.far,this.view!==null&&(t.object.view=Object.assign({},this.view)),t}},dd=class extends ud{constructor(){super(new Eo(-5,5,5,-5,.5,500)),this.isDirectionalLightShadow=!0}},pd=class extends zh{constructor(e,t){super(e,t),this.isDirectionalLight=!0,this.type="DirectionalLight",this.position.copy(oi.DEFAULT_UP),this.updateMatrix(),this.target=new oi,this.shadow=new dd}dispose(){super.dispose(),this.shadow.dispose()}copy(e){return super.copy(e),this.target=e.target.clone(),this.shadow=e.shadow.clone(),this}toJSON(e){let t=super.toJSON(e);return t.object.shadow=this.shadow.toJSON(),t.object.target=this.target.uuid,t}},Ad=class extends zh{constructor(e,t){super(e,t),this.isAmbientLight=!0,this.type="AmbientLight"}},Rr=-90,Pr=1,fd=class extends oi{constructor(e,t,i){super(),this.type="CubeCamera",this.renderTarget=i,this.coordinateSystem=null,this.activeMipmapLevel=0;let r=new ii(Rr,Pr,e,t);r.layers=this.layers,this.add(r);let a=new ii(Rr,Pr,e,t);a.layers=this.layers,this.add(a);let n=new ii(Rr,Pr,e,t);n.layers=this.layers,this.add(n);let s=new ii(Rr,Pr,e,t);s.layers=this.layers,this.add(s);let o=new ii(Rr,Pr,e,t);o.layers=this.layers,this.add(o);let l=new ii(Rr,Pr,e,t);l.layers=this.layers,this.add(l)}updateCoordinateSystem(){let e=this.coordinateSystem,t=this.children.concat(),[i,r,a,n,s,o]=t;for(let l of t)this.remove(l);if(e===wi)i.up.set(0,1,0),i.lookAt(1,0,0),r.up.set(0,1,0),r.lookAt(-1,0,0),a.up.set(0,0,-1),a.lookAt(0,1,0),n.up.set(0,0,1),n.lookAt(0,-1,0),s.up.set(0,1,0),s.lookAt(0,0,1),o.up.set(0,1,0),o.lookAt(0,0,-1);else if(e===ga)i.up.set(0,-1,0),i.lookAt(-1,0,0),r.up.set(0,-1,0),r.lookAt(1,0,0),a.up.set(0,0,1),a.lookAt(0,1,0),n.up.set(0,0,-1),n.lookAt(0,-1,0),s.up.set(0,-1,0),s.lookAt(0,0,1),o.up.set(0,-1,0),o.lookAt(0,0,-1);else throw new Error("THREE.CubeCamera.updateCoordinateSystem(): Invalid coordinate system: "+e);for(let l of t)this.add(l),l.updateMatrixWorld()}update(e,t){this.parent===null&&this.updateMatrixWorld();let{renderTarget:i,activeMipmapLevel:r}=this;this.coordinateSystem!==e.coordinateSystem&&(this.coordinateSystem=e.coordinateSystem,this.updateCoordinateSystem());let[a,n,s,o,l,h]=this.children,u=e.getRenderTarget(),p=e.getActiveCubeFace(),c=e.getActiveMipmapLevel(),A=e.xr.enabled;e.xr.enabled=!1;let _=i.texture.generateMipmaps;i.texture.generateMipmaps=!1;let M=!1;e.isWebGLRenderer===!0?M=e.state.buffers.depth.getReversed():M=e.reversedDepthBuffer,e.setRenderTarget(i,0,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,a),e.setRenderTarget(i,1,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,n),e.setRenderTarget(i,2,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,s),e.setRenderTarget(i,3,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,o),e.setRenderTarget(i,4,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,l),i.texture.generateMipmaps=_,e.setRenderTarget(i,5,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,h),e.setRenderTarget(u,p,c),e.xr.enabled=A,i.texture.needsPMREMUpdate=!0}},md=class extends ii{constructor(e=[]){super(),this.isArrayCamera=!0,this.isMultiViewCamera=!1,this.cameras=e}},wo="\\[\\]\\.:\\/",gd=new RegExp("["+wo+"]","g"),To="[^"+wo+"]",vd="[^"+wo.replace("\\.","")+"]",_d=/((?:WC+[\/:])*)/.source.replace("WC",To),Md=/(WCOD+)?/.source.replace("WCOD",vd),xd=/(?:\.(WC+)(?:\[(.+)\])?)?/.source.replace("WC",To),Sd=/\.(WC+)(?:\[(.+)\])?/.source.replace("WC",To),yd=new RegExp("^"+_d+Md+xd+Sd+"$"),Ed=["material","materials","bones","map"],wd=class{constructor(e,t,i){let r=i||bt.parseTrackName(t);this._targetGroup=e,this._bindings=e.subscribe_(t,r)}getValue(e,t){this.bind();let i=this._targetGroup.nCachedObjects_,r=this._bindings[i];r!==void 0&&r.getValue(e,t)}setValue(e,t){let i=this._bindings;for(let r=this._targetGroup.nCachedObjects_,a=i.length;r!==a;++r)i[r].setValue(e,t)}bind(){let e=this._bindings;for(let t=this._targetGroup.nCachedObjects_,i=e.length;t!==i;++t)e[t].bind()}unbind(){let e=this._bindings;for(let t=this._targetGroup.nCachedObjects_,i=e.length;t!==i;++t)e[t].unbind()}},bt=class Nr{constructor(t,i,r){this.path=i,this.parsedPath=r||Nr.parseTrackName(i),this.node=Nr.findNode(t,this.parsedPath.nodeName),this.rootNode=t,this.getValue=this._getValue_unbound,this.setValue=this._setValue_unbound}static create(t,i,r){return t&&t.isAnimationObjectGroup?new Nr.Composite(t,i,r):new Nr(t,i,r)}static sanitizeNodeName(t){return t.replace(/\s/g,"_").replace(gd,"")}static parseTrackName(t){let i=yd.exec(t);if(i===null)throw new Error("THREE.PropertyBinding: Cannot parse trackName: "+t);let r={nodeName:i[2],objectName:i[3],objectIndex:i[4],propertyName:i[5],propertyIndex:i[6]},a=r.nodeName&&r.nodeName.lastIndexOf(".");if(a!==void 0&&a!==-1){let n=r.nodeName.substring(a+1);Ed.indexOf(n)!==-1&&(r.nodeName=r.nodeName.substring(0,a),r.objectName=n)}if(r.propertyName===null||r.propertyName.length===0)throw new Error("THREE.PropertyBinding: can not parse propertyName from trackName: "+t);return r}static findNode(t,i){if(i===void 0||i===""||i==="."||i===-1||i===t.name||i===t.uuid)return t;if(t.skeleton){let r=t.skeleton.getBoneByName(i);if(r!==void 0)return r}if(t.children){let r=function(n){for(let s=0;s<n.length;s++){let o=n[s];if(o.name===i||o.uuid===i)return o;let l=r(o.children);if(l)return l}return null},a=r(t.children);if(a)return a}return null}_getValue_unavailable(){}_setValue_unavailable(){}_getValue_direct(t,i){t[i]=this.targetObject[this.propertyName]}_getValue_array(t,i){let r=this.resolvedProperty;for(let a=0,n=r.length;a!==n;++a)t[i++]=r[a]}_getValue_arrayElement(t,i){t[i]=this.resolvedProperty[this.propertyIndex]}_getValue_toArray(t,i){this.resolvedProperty.toArray(t,i)}_setValue_direct(t,i){this.targetObject[this.propertyName]=t[i]}_setValue_direct_setNeedsUpdate(t,i){this.targetObject[this.propertyName]=t[i],this.targetObject.needsUpdate=!0}_setValue_direct_setMatrixWorldNeedsUpdate(t,i){this.targetObject[this.propertyName]=t[i],this.targetObject.matrixWorldNeedsUpdate=!0}_setValue_array(t,i){let r=this.resolvedProperty;for(let a=0,n=r.length;a!==n;++a)r[a]=t[i++]}_setValue_array_setNeedsUpdate(t,i){let r=this.resolvedProperty;for(let a=0,n=r.length;a!==n;++a)r[a]=t[i++];this.targetObject.needsUpdate=!0}_setValue_array_setMatrixWorldNeedsUpdate(t,i){let r=this.resolvedProperty;for(let a=0,n=r.length;a!==n;++a)r[a]=t[i++];this.targetObject.matrixWorldNeedsUpdate=!0}_setValue_arrayElement(t,i){this.resolvedProperty[this.propertyIndex]=t[i]}_setValue_arrayElement_setNeedsUpdate(t,i){this.resolvedProperty[this.propertyIndex]=t[i],this.targetObject.needsUpdate=!0}_setValue_arrayElement_setMatrixWorldNeedsUpdate(t,i){this.resolvedProperty[this.propertyIndex]=t[i],this.targetObject.matrixWorldNeedsUpdate=!0}_setValue_fromArray(t,i){this.resolvedProperty.fromArray(t,i)}_setValue_fromArray_setNeedsUpdate(t,i){this.resolvedProperty.fromArray(t,i),this.targetObject.needsUpdate=!0}_setValue_fromArray_setMatrixWorldNeedsUpdate(t,i){this.resolvedProperty.fromArray(t,i),this.targetObject.matrixWorldNeedsUpdate=!0}_getValue_unbound(t,i){this.bind(),this.getValue(t,i)}_setValue_unbound(t,i){this.bind(),this.setValue(t,i)}bind(){let t=this.node,i=this.parsedPath,r=i.objectName,a=i.propertyName,n=i.propertyIndex;if(t||(t=Nr.findNode(this.rootNode,i.nodeName),this.node=t),this.getValue=this._getValue_unavailable,this.setValue=this._setValue_unavailable,!t){Qe("PropertyBinding: No target node found for track: "+this.path+".");return}if(r){let h=i.objectIndex;switch(r){case"materials":if(!t.material){Xe("PropertyBinding: Can not bind to material as node does not have a material.",this);return}if(!t.material.materials){Xe("PropertyBinding: Can not bind to material.materials as node.material does not have a materials array.",this);return}t=t.material.materials;break;case"bones":if(!t.skeleton){Xe("PropertyBinding: Can not bind to bones as node does not have a skeleton.",this);return}t=t.skeleton.bones;for(let u=0;u<t.length;u++)if(t[u].name===h){h=u;break}break;case"map":if("map"in t){t=t.map;break}if(!t.material){Xe("PropertyBinding: Can not bind to material as node does not have a material.",this);return}if(!t.material.map){Xe("PropertyBinding: Can not bind to material.map as node.material does not have a map.",this);return}t=t.material.map;break;default:if(t[r]===void 0){Xe("PropertyBinding: Can not bind to objectName of node undefined.",this);return}t=t[r]}if(h!==void 0){if(t[h]===void 0){Xe("PropertyBinding: Trying to bind to objectIndex of objectName, but is undefined.",this,t);return}t=t[h]}}let s=t[a];if(s===void 0){let h=i.nodeName;Xe("PropertyBinding: Trying to update property for track: "+h+"."+a+" but it wasn't found.",t);return}let o=this.Versioning.None;this.targetObject=t,t.isMaterial===!0?o=this.Versioning.NeedsUpdate:t.isObject3D===!0&&(o=this.Versioning.MatrixWorldNeedsUpdate);let l=this.BindingType.Direct;if(n!==void 0){if(a==="morphTargetInfluences"){if(!t.geometry){Xe("PropertyBinding: Can not bind to morphTargetInfluences because node does not have a geometry.",this);return}if(!t.geometry.morphAttributes){Xe("PropertyBinding: Can not bind to morphTargetInfluences because node does not have a geometry.morphAttributes.",this);return}t.morphTargetDictionary[n]!==void 0&&(n=t.morphTargetDictionary[n])}l=this.BindingType.ArrayElement,this.resolvedProperty=s,this.propertyIndex=n}else s.fromArray!==void 0&&s.toArray!==void 0?(l=this.BindingType.HasFromToArray,this.resolvedProperty=s):Array.isArray(s)?(l=this.BindingType.EntireArray,this.resolvedProperty=s):this.propertyName=a;this.getValue=this.GetterByBindingType[l],this.setValue=this.SetterByBindingTypeAndVersioning[l][o]}unbind(){this.node=null,this.getValue=this._getValue_unbound,this.setValue=this._setValue_unbound}};bt.Composite=wd;bt.prototype.BindingType={Direct:0,EntireArray:1,ArrayElement:2,HasFromToArray:3};bt.prototype.Versioning={None:0,NeedsUpdate:1,MatrixWorldNeedsUpdate:2};bt.prototype.GetterByBindingType=[bt.prototype._getValue_direct,bt.prototype._getValue_array,bt.prototype._getValue_arrayElement,bt.prototype._getValue_toArray];bt.prototype.SetterByBindingTypeAndVersioning=[[bt.prototype._setValue_direct,bt.prototype._setValue_direct_setNeedsUpdate,bt.prototype._setValue_direct_setMatrixWorldNeedsUpdate],[bt.prototype._setValue_array,bt.prototype._setValue_array_setNeedsUpdate,bt.prototype._setValue_array_setMatrixWorldNeedsUpdate],[bt.prototype._setValue_arrayElement,bt.prototype._setValue_arrayElement_setNeedsUpdate,bt.prototype._setValue_arrayElement_setMatrixWorldNeedsUpdate],[bt.prototype._setValue_fromArray,bt.prototype._setValue_fromArray_setNeedsUpdate,bt.prototype._setValue_fromArray_setMatrixWorldNeedsUpdate]];var Ug=new Float32Array(1),Td=class{constructor(t,i,r,a){this.elements=[1,0,0,1],t!==void 0&&this.set(t,i,r,a)}identity(){return this.set(1,0,0,1),this}fromArray(t,i=0){for(let r=0;r<4;r++)this.elements[r]=t[r+i];return this}set(t,i,r,a){let n=this.elements;return n[0]=t,n[2]=i,n[1]=r,n[3]=a,this}};Td.prototype.isMatrix2=!0;function ml(e,t,i,r){let a=bd(r);switch(i){case eh:return e*t;case Ao:return e*t/a.components*a.byteLength;case fo:return e*t/a.components*a.byteLength;case ur:return e*t*2/a.components*a.byteLength;case mo:return e*t*2/a.components*a.byteLength;case th:return e*t*3/a.components*a.byteLength;case mi:return e*t*4/a.components*a.byteLength;case go:return e*t*4/a.components*a.byteLength;case hn:case cn:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*8;case un:case dn:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*16;case ys:case ws:return Math.max(e,16)*Math.max(t,8)/4;case Ss:case Es:return Math.max(e,8)*Math.max(t,8)/2;case Ts:case bs:case Rs:case Ps:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*8;case Cs:case gn:case Ds:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*16;case Is:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*16;case Ls:return Math.floor((e+4)/5)*Math.floor((t+3)/4)*16;case Ns:return Math.floor((e+4)/5)*Math.floor((t+4)/5)*16;case Us:return Math.floor((e+5)/6)*Math.floor((t+4)/5)*16;case Bs:return Math.floor((e+5)/6)*Math.floor((t+5)/6)*16;case Fs:return Math.floor((e+7)/8)*Math.floor((t+4)/5)*16;case Os:return Math.floor((e+7)/8)*Math.floor((t+5)/6)*16;case Hs:return Math.floor((e+7)/8)*Math.floor((t+7)/8)*16;case zs:return Math.floor((e+9)/10)*Math.floor((t+4)/5)*16;case Gs:return Math.floor((e+9)/10)*Math.floor((t+5)/6)*16;case Vs:return Math.floor((e+9)/10)*Math.floor((t+7)/8)*16;case ks:return Math.floor((e+9)/10)*Math.floor((t+9)/10)*16;case Ws:return Math.floor((e+11)/12)*Math.floor((t+9)/10)*16;case Qs:return Math.floor((e+11)/12)*Math.floor((t+11)/12)*16;case Xs:case js:case Ys:return Math.ceil(e/4)*Math.ceil(t/4)*16;case Ks:case Js:return Math.ceil(e/4)*Math.ceil(t/4)*8;case vn:case qs:return Math.ceil(e/4)*Math.ceil(t/4)*16}throw new Error(`Unable to determine texture byte length for ${i} format.`)}function bd(e){switch(e){case ri:case Jl:return{byteLength:1,components:1};case fa:case ql:case Ri:return{byteLength:2,components:1};case uo:case po:return{byteLength:2,components:4};case Ci:case co:case fi:return{byteLength:4,components:1};case Zl:case $l:return{byteLength:4,components:3}}throw new Error(`THREE.TextureUtils: Unknown texture type ${e}.`)}typeof __THREE_DEVTOOLS__<"u"&&__THREE_DEVTOOLS__.dispatchEvent(new CustomEvent("register",{detail:{revision:"186"}}));typeof window<"u"&&(window.__THREE__?Qe("WARNING: Multiple instances of Three.js being imported."):window.__THREE__="186");function Vh(){let e=null,t=!1,i=null,r=null;function a(n,s){r=e.requestAnimationFrame(a),i(n,s)}return{start:function(){t!==!0&&i!==null&&e!==null&&(r=e.requestAnimationFrame(a),t=!0)},stop:function(){e!==null&&e.cancelAnimationFrame(r),t=!1},setAnimationLoop:function(n){i=n},setContext:function(n){e=n}}}function Cd(e){let t=new WeakMap;function i(o,l){let h=o.array,u=o.usage,p=h.byteLength,c=e.createBuffer();e.bindBuffer(l,c),e.bufferData(l,h,u),o.onUploadCallback();let A;if(h instanceof Float32Array)A=e.FLOAT;else if(typeof Float16Array<"u"&&h instanceof Float16Array)A=e.HALF_FLOAT;else if(h instanceof Uint16Array)o.isFloat16BufferAttribute?A=e.HALF_FLOAT:A=e.UNSIGNED_SHORT;else if(h instanceof Int16Array)A=e.SHORT;else if(h instanceof Uint32Array)A=e.UNSIGNED_INT;else if(h instanceof Int32Array)A=e.INT;else if(h instanceof Int8Array)A=e.BYTE;else if(h instanceof Uint8Array)A=e.UNSIGNED_BYTE;else if(h instanceof Uint8ClampedArray)A=e.UNSIGNED_BYTE;else throw new Error("THREE.WebGLAttributes: Unsupported buffer data format: "+h);return{buffer:c,type:A,bytesPerElement:h.BYTES_PER_ELEMENT,version:o.version,size:p}}function r(o,l,h){let u=l.array,p=l.updateRanges;if(e.bindBuffer(h,o),p.length===0)e.bufferSubData(h,0,u);else{p.sort((A,_)=>A.start-_.start);let c=0;for(let A=1;A<p.length;A++){let _=p[c],M=p[A];M.start<=_.start+_.count+1?_.count=Math.max(_.count,M.start+M.count-_.start):(++c,p[c]=M)}p.length=c+1;for(let A=0,_=p.length;A<_;A++){let M=p[A];e.bufferSubData(h,M.start*u.BYTES_PER_ELEMENT,u,M.start,M.count)}l.clearUpdateRanges()}l.onUploadCallback()}function a(o){return o.isInterleavedBufferAttribute&&(o=o.data),t.get(o)}function n(o){o.isInterleavedBufferAttribute&&(o=o.data);let l=t.get(o);l&&(e.deleteBuffer(l.buffer),t.delete(o))}function s(o,l){if(o.isInterleavedBufferAttribute&&(o=o.data),o.isGLBufferAttribute){let u=t.get(o);(!u||u.version<o.version)&&t.set(o,{buffer:o.buffer,type:o.type,bytesPerElement:o.elementSize,version:o.version});return}let h=t.get(o);if(h===void 0)t.set(o,i(o,l));else if(h.version<o.version){if(h.size!==o.array.byteLength)throw new Error("THREE.WebGLAttributes: The size of the buffer attribute's array buffer does not match the original size. Resizing buffer attributes is not supported.");r(h.buffer,o,l),h.version=o.version}}return{get:a,remove:n,update:s}}var Rd=`#ifdef USE_ALPHAHASH
	if ( diffuseColor.a < getAlphaHashThreshold( vPosition ) ) discard;
#endif`,Pd=`#ifdef USE_ALPHAHASH
	const float ALPHA_HASH_SCALE = 0.05;
	float hash2D( vec2 value ) {
		return fract( 1.0e4 * sin( 17.0 * value.x + 0.1 * value.y ) * ( 0.1 + abs( sin( 13.0 * value.y + value.x ) ) ) );
	}
	float hash3D( vec3 value ) {
		return hash2D( vec2( hash2D( value.xy ), value.z ) );
	}
	float getAlphaHashThreshold( vec3 position ) {
		float maxDeriv = max(
			length( dFdx( position.xyz ) ),
			length( dFdy( position.xyz ) )
		);
		float pixScale = 1.0 / ( ALPHA_HASH_SCALE * maxDeriv );
		vec2 pixScales = vec2(
			exp2( floor( log2( pixScale ) ) ),
			exp2( ceil( log2( pixScale ) ) )
		);
		vec2 alpha = vec2(
			hash3D( floor( pixScales.x * position.xyz ) ),
			hash3D( floor( pixScales.y * position.xyz ) )
		);
		float lerpFactor = fract( log2( pixScale ) );
		float x = ( 1.0 - lerpFactor ) * alpha.x + lerpFactor * alpha.y;
		float a = min( lerpFactor, 1.0 - lerpFactor );
		vec3 cases = vec3(
			x * x / ( 2.0 * a * ( 1.0 - a ) ),
			( x - 0.5 * a ) / ( 1.0 - a ),
			1.0 - ( ( 1.0 - x ) * ( 1.0 - x ) / ( 2.0 * a * ( 1.0 - a ) ) )
		);
		float threshold = ( x < ( 1.0 - a ) )
			? ( ( x < a ) ? cases.x : cases.y )
			: cases.z;
		return clamp( threshold , 1.0e-6, 1.0 );
	}
#endif`,Dd=`#ifdef USE_ALPHAMAP
	diffuseColor.a *= texture2D( alphaMap, vAlphaMapUv ).g;
#endif`,Id=`#ifdef USE_ALPHAMAP
	uniform sampler2D alphaMap;
#endif`,Ld=`#ifdef USE_ALPHATEST
	#ifdef ALPHA_TO_COVERAGE
	diffuseColor.a = smoothstep( alphaTest, alphaTest + fwidth( diffuseColor.a ), diffuseColor.a );
	if ( diffuseColor.a == 0.0 ) discard;
	#else
	if ( diffuseColor.a < alphaTest ) discard;
	#endif
#endif`,Nd=`#ifdef USE_ALPHATEST
	uniform float alphaTest;
#endif`,Ud=`#ifdef USE_AOMAP
	float ambientOcclusion = ( texture2D( aoMap, vAoMapUv ).r - 1.0 ) * aoMapIntensity + 1.0;
	reflectedLight.indirectDiffuse *= ambientOcclusion;
	#if defined( USE_CLEARCOAT ) 
		clearcoatSpecularIndirect *= ambientOcclusion;
	#endif
	#if defined( USE_SHEEN ) 
		sheenSpecularIndirect *= ambientOcclusion;
	#endif
	#if defined( USE_ENVMAP ) && defined( STANDARD )
		float dotNV = saturate( dot( geometryNormal, geometryViewDir ) );
		reflectedLight.indirectSpecular *= computeSpecularOcclusion( dotNV, ambientOcclusion, material.roughness );
	#endif
#endif`,Bd=`#ifdef USE_AOMAP
	uniform sampler2D aoMap;
	uniform float aoMapIntensity;
#endif`,Fd=`#ifdef USE_BATCHING
	#if ! defined( GL_ANGLE_multi_draw )
	#define gl_DrawID _gl_DrawID
	uniform int _gl_DrawID;
	#endif
	uniform highp sampler2D batchingTexture;
	uniform highp usampler2D batchingIdTexture;
	mat4 getBatchingMatrix( const in float i ) {
		int size = textureSize( batchingTexture, 0 ).x;
		int j = int( i ) * 4;
		int x = j % size;
		int y = j / size;
		vec4 v1 = texelFetch( batchingTexture, ivec2( x, y ), 0 );
		vec4 v2 = texelFetch( batchingTexture, ivec2( x + 1, y ), 0 );
		vec4 v3 = texelFetch( batchingTexture, ivec2( x + 2, y ), 0 );
		vec4 v4 = texelFetch( batchingTexture, ivec2( x + 3, y ), 0 );
		return mat4( v1, v2, v3, v4 );
	}
	float getIndirectIndex( const in int i ) {
		int size = textureSize( batchingIdTexture, 0 ).x;
		int x = i % size;
		int y = i / size;
		return float( texelFetch( batchingIdTexture, ivec2( x, y ), 0 ).r );
	}
#endif
#ifdef USE_BATCHING_COLOR
	uniform sampler2D batchingColorTexture;
	vec4 getBatchingColor( const in float i ) {
		int size = textureSize( batchingColorTexture, 0 ).x;
		int j = int( i );
		int x = j % size;
		int y = j / size;
		return texelFetch( batchingColorTexture, ivec2( x, y ), 0 );
	}
#endif`,Od=`#ifdef USE_BATCHING
	mat4 batchingMatrix = getBatchingMatrix( getIndirectIndex( gl_DrawID ) );
#endif`,Hd=`vec3 transformed = vec3( position );
#ifdef USE_ALPHAHASH
	vPosition = vec3( position );
#endif`,zd=`vec3 objectNormal = vec3( normal );
#ifdef USE_TANGENT
	vec3 objectTangent = vec3( tangent.xyz );
#endif`,Gd=`float G_BlinnPhong_Implicit( ) {
	return 0.25;
}
float D_BlinnPhong( const in float shininess, const in float dotNH ) {
	return RECIPROCAL_PI * ( shininess * 0.5 + 1.0 ) * pow( dotNH, shininess );
}
vec3 BRDF_BlinnPhong( const in vec3 lightDir, const in vec3 viewDir, const in vec3 normal, const in vec3 specularColor, const in float shininess ) {
	vec3 halfDir = normalize( lightDir + viewDir );
	float dotNH = saturate( dot( normal, halfDir ) );
	float dotVH = saturate( dot( viewDir, halfDir ) );
	vec3 F = F_Schlick( specularColor, 1.0, dotVH );
	float G = G_BlinnPhong_Implicit( );
	float D = D_BlinnPhong( shininess, dotNH );
	return F * ( G * D );
} // validated`,Vd=`#ifdef USE_IRIDESCENCE
	const mat3 XYZ_TO_REC709 = mat3(
		 3.2404542, -0.9692660,  0.0556434,
		-1.5371385,  1.8760108, -0.2040259,
		-0.4985314,  0.0415560,  1.0572252
	);
	vec3 Fresnel0ToIor( vec3 fresnel0 ) {
		vec3 sqrtF0 = sqrt( fresnel0 );
		return ( vec3( 1.0 ) + sqrtF0 ) / ( vec3( 1.0 ) - sqrtF0 );
	}
	vec3 IorToFresnel0( vec3 transmittedIor, float incidentIor ) {
		return pow2( ( transmittedIor - vec3( incidentIor ) ) / ( transmittedIor + vec3( incidentIor ) ) );
	}
	float IorToFresnel0( float transmittedIor, float incidentIor ) {
		return pow2( ( transmittedIor - incidentIor ) / ( transmittedIor + incidentIor ));
	}
	vec3 evalSensitivity( float OPD, vec3 shift ) {
		float phase = 2.0 * PI * OPD * 1.0e-9;
		vec3 val = vec3( 5.4856e-13, 4.4201e-13, 5.2481e-13 );
		vec3 pos = vec3( 1.6810e+06, 1.7953e+06, 2.2084e+06 );
		vec3 var = vec3( 4.3278e+09, 9.3046e+09, 6.6121e+09 );
		vec3 xyz = val * sqrt( 2.0 * PI * var ) * cos( pos * phase + shift ) * exp( - pow2( phase ) * var );
		xyz.x += 9.7470e-14 * sqrt( 2.0 * PI * 4.5282e+09 ) * cos( 2.2399e+06 * phase + shift[ 0 ] ) * exp( - 4.5282e+09 * pow2( phase ) );
		xyz /= 1.0685e-7;
		vec3 rgb = XYZ_TO_REC709 * xyz;
		return rgb;
	}
	vec3 evalIridescence( float outsideIOR, float eta2, float cosTheta1, float thinFilmThickness, vec3 baseF0 ) {
		vec3 I;
		float iridescenceIOR = mix( outsideIOR, eta2, smoothstep( 0.0, 0.03, thinFilmThickness ) );
		float sinTheta2Sq = pow2( outsideIOR / iridescenceIOR ) * ( 1.0 - pow2( cosTheta1 ) );
		float cosTheta2Sq = 1.0 - sinTheta2Sq;
		if ( cosTheta2Sq < 0.0 ) {
			return vec3( 1.0 );
		}
		float cosTheta2 = sqrt( cosTheta2Sq );
		float R0 = IorToFresnel0( iridescenceIOR, outsideIOR );
		float R12 = F_Schlick( R0, 1.0, cosTheta1 );
		float T121 = 1.0 - R12;
		float phi12 = 0.0;
		if ( iridescenceIOR < outsideIOR ) phi12 = PI;
		float phi21 = PI - phi12;
		vec3 baseIOR = Fresnel0ToIor( clamp( baseF0, 0.0, 0.9999 ) );		vec3 R1 = IorToFresnel0( baseIOR, iridescenceIOR );
		vec3 R23 = F_Schlick( R1, 1.0, cosTheta2 );
		vec3 phi23 = vec3( 0.0 );
		if ( baseIOR[ 0 ] < iridescenceIOR ) phi23[ 0 ] = PI;
		if ( baseIOR[ 1 ] < iridescenceIOR ) phi23[ 1 ] = PI;
		if ( baseIOR[ 2 ] < iridescenceIOR ) phi23[ 2 ] = PI;
		float OPD = 2.0 * iridescenceIOR * thinFilmThickness * cosTheta2;
		vec3 phi = vec3( phi21 ) + phi23;
		vec3 R123 = clamp( R12 * R23, 1e-5, 0.9999 );
		vec3 r123 = sqrt( R123 );
		vec3 Rs = pow2( T121 ) * R23 / ( vec3( 1.0 ) - R123 );
		vec3 C0 = R12 + Rs;
		I = C0;
		vec3 Cm = Rs - T121;
		for ( int m = 1; m <= 2; ++ m ) {
			Cm *= r123;
			vec3 Sm = 2.0 * evalSensitivity( float( m ) * OPD, float( m ) * phi );
			I += Cm * Sm;
		}
		return max( I, vec3( 0.0 ) );
	}
#endif`,kd=`#ifdef USE_BUMPMAP
	uniform sampler2D bumpMap;
	uniform float bumpScale;
	vec2 dHdxy_fwd() {
		vec2 dSTdx = dFdx( vBumpMapUv );
		vec2 dSTdy = dFdy( vBumpMapUv );
		float Hll = bumpScale * texture2D( bumpMap, vBumpMapUv ).x;
		float dBx = bumpScale * texture2D( bumpMap, vBumpMapUv + dSTdx ).x - Hll;
		float dBy = bumpScale * texture2D( bumpMap, vBumpMapUv + dSTdy ).x - Hll;
		return vec2( dBx, dBy );
	}
	vec3 perturbNormalArb( vec3 surf_pos, vec3 surf_norm, vec2 dHdxy, float faceDirection ) {
		vec3 vSigmaX = normalize( dFdx( surf_pos.xyz ) );
		vec3 vSigmaY = normalize( dFdy( surf_pos.xyz ) );
		vec3 vN = surf_norm;
		vec3 R1 = cross( vSigmaY, vN );
		vec3 R2 = cross( vN, vSigmaX );
		float fDet = dot( vSigmaX, R1 ) * faceDirection;
		vec3 vGrad = sign( fDet ) * ( dHdxy.x * R1 + dHdxy.y * R2 );
		return normalize( abs( fDet ) * surf_norm - vGrad );
	}
#endif`,Wd=`#if NUM_CLIPPING_PLANES > 0
	vec4 plane;
	#ifdef ALPHA_TO_COVERAGE
		float distanceToPlane, distanceGradient;
		float clipOpacity = 1.0;
		#pragma unroll_loop_start
		for ( int i = 0; i < UNION_CLIPPING_PLANES; i ++ ) {
			plane = clippingPlanes[ i ];
			distanceToPlane = - dot( vClipPosition, plane.xyz ) + plane.w;
			distanceGradient = fwidth( distanceToPlane ) / 2.0;
			clipOpacity *= smoothstep( - distanceGradient, distanceGradient, distanceToPlane );
			if ( clipOpacity == 0.0 ) discard;
		}
		#pragma unroll_loop_end
		#if UNION_CLIPPING_PLANES < NUM_CLIPPING_PLANES
			float unionClipOpacity = 1.0;
			#pragma unroll_loop_start
			for ( int i = UNION_CLIPPING_PLANES; i < NUM_CLIPPING_PLANES; i ++ ) {
				plane = clippingPlanes[ i ];
				distanceToPlane = - dot( vClipPosition, plane.xyz ) + plane.w;
				distanceGradient = fwidth( distanceToPlane ) / 2.0;
				unionClipOpacity *= 1.0 - smoothstep( - distanceGradient, distanceGradient, distanceToPlane );
			}
			#pragma unroll_loop_end
			clipOpacity *= 1.0 - unionClipOpacity;
		#endif
		diffuseColor.a *= clipOpacity;
		if ( diffuseColor.a == 0.0 ) discard;
	#else
		#pragma unroll_loop_start
		for ( int i = 0; i < UNION_CLIPPING_PLANES; i ++ ) {
			plane = clippingPlanes[ i ];
			if ( dot( vClipPosition, plane.xyz ) > plane.w ) discard;
		}
		#pragma unroll_loop_end
		#if UNION_CLIPPING_PLANES < NUM_CLIPPING_PLANES
			bool clipped = true;
			#pragma unroll_loop_start
			for ( int i = UNION_CLIPPING_PLANES; i < NUM_CLIPPING_PLANES; i ++ ) {
				plane = clippingPlanes[ i ];
				clipped = ( dot( vClipPosition, plane.xyz ) > plane.w ) && clipped;
			}
			#pragma unroll_loop_end
			if ( clipped ) discard;
		#endif
	#endif
#endif`,Qd=`#if NUM_CLIPPING_PLANES > 0
	varying vec3 vClipPosition;
	uniform vec4 clippingPlanes[ NUM_CLIPPING_PLANES ];
#endif`,Xd=`#if NUM_CLIPPING_PLANES > 0
	varying vec3 vClipPosition;
#endif`,jd=`#if NUM_CLIPPING_PLANES > 0
	vClipPosition = - mvPosition.xyz;
#endif`,Yd=`#if defined( USE_COLOR ) || defined( USE_COLOR_ALPHA )
	diffuseColor *= vColor;
#endif`,Kd=`#if defined( USE_COLOR ) || defined( USE_COLOR_ALPHA )
	varying vec4 vColor;
#endif`,Jd=`#if defined( USE_COLOR ) || defined( USE_COLOR_ALPHA ) || defined( USE_INSTANCING_COLOR ) || defined( USE_BATCHING_COLOR )
	varying vec4 vColor;
#endif`,qd=`#if defined( USE_COLOR ) || defined( USE_COLOR_ALPHA ) || defined( USE_INSTANCING_COLOR ) || defined( USE_BATCHING_COLOR )
	vColor = vec4( 1.0 );
#endif
#ifdef USE_COLOR_ALPHA
	vColor *= color;
#elif defined( USE_COLOR )
	vColor.rgb *= color;
#endif
#ifdef USE_INSTANCING_COLOR
	vColor.rgb *= instanceColor.rgb;
#endif
#ifdef USE_BATCHING_COLOR
	vColor *= getBatchingColor( getIndirectIndex( gl_DrawID ) );
#endif`,Zd=`#define PI 3.141592653589793
#define PI2 6.283185307179586
#define PI_HALF 1.5707963267948966
#define RECIPROCAL_PI 0.3183098861837907
#define RECIPROCAL_PI2 0.15915494309189535
#define EPSILON 1e-6
#ifndef saturate
#define saturate( a ) clamp( a, 0.0, 1.0 )
#endif
#define whiteComplement( a ) ( 1.0 - saturate( a ) )
float pow2( const in float x ) { return x*x; }
vec3 pow2( const in vec3 x ) { return x*x; }
float pow3( const in float x ) { return x*x*x; }
float pow4( const in float x ) { float x2 = x*x; return x2*x2; }
float max3( const in vec3 v ) { return max( max( v.x, v.y ), v.z ); }
float average( const in vec3 v ) { return dot( v, vec3( 0.3333333 ) ); }
highp float rand( const in vec2 uv ) {
	const highp float a = 12.9898, b = 78.233, c = 43758.5453;
	highp float dt = dot( uv.xy, vec2( a,b ) ), sn = mod( dt, PI );
	return fract( sin( sn ) * c );
}
#ifdef HIGH_PRECISION
	float precisionSafeLength( vec3 v ) { return length( v ); }
#else
	float precisionSafeLength( vec3 v ) {
		float maxComponent = max3( abs( v ) );
		return length( v / maxComponent ) * maxComponent;
	}
#endif
struct IncidentLight {
	vec3 color;
	vec3 direction;
	bool visible;
};
struct ReflectedLight {
	vec3 directDiffuse;
	vec3 directSpecular;
	vec3 indirectDiffuse;
	vec3 indirectSpecular;
};
#ifdef USE_ALPHAHASH
	varying vec3 vPosition;
#endif
vec3 transformDirection( in vec3 dir, in mat4 matrix ) {
	return normalize( ( matrix * vec4( dir, 0.0 ) ).xyz );
}
#define inverseTransformDirection transformDirectionByInverseViewMatrix
vec3 transformNormalByInverseViewMatrix( in vec3 normal, in mat4 viewMatrix ) {
	return normalize( ( vec4( normal, 0.0 ) * viewMatrix ).xyz );
}
vec3 transformDirectionByInverseViewMatrix( in vec3 dir, in mat4 viewMatrix ) {
	return normalize( ( vec4( dir, 0.0 ) * viewMatrix ).xyz );
}
bool isPerspectiveMatrix( mat4 m ) {
	return m[ 2 ][ 3 ] == - 1.0;
}
vec2 equirectUv( in vec3 dir ) {
	float u = atan( dir.z, dir.x ) * RECIPROCAL_PI2 + 0.5;
	float v = asin( clamp( dir.y, - 1.0, 1.0 ) ) * RECIPROCAL_PI + 0.5;
	return vec2( u, v );
}
vec3 BRDF_Lambert( const in vec3 diffuseColor ) {
	return RECIPROCAL_PI * diffuseColor;
}
vec3 F_Schlick( const in vec3 f0, const in float f90, const in float dotVH ) {
	float fresnel = exp2( ( - 5.55473 * dotVH - 6.98316 ) * dotVH );
	return f0 * ( 1.0 - fresnel ) + ( f90 * fresnel );
}
float F_Schlick( const in float f0, const in float f90, const in float dotVH ) {
	float fresnel = exp2( ( - 5.55473 * dotVH - 6.98316 ) * dotVH );
	return f0 * ( 1.0 - fresnel ) + ( f90 * fresnel );
} // validated`,$d=`#ifdef ENVMAP_TYPE_CUBE_UV
	#define cubeUV_minMipLevel 4.0
	#define cubeUV_minTileSize 16.0
	float getFace( vec3 direction ) {
		vec3 absDirection = abs( direction );
		float face = - 1.0;
		if ( absDirection.x > absDirection.z ) {
			if ( absDirection.x > absDirection.y )
				face = direction.x > 0.0 ? 0.0 : 3.0;
			else
				face = direction.y > 0.0 ? 1.0 : 4.0;
		} else {
			if ( absDirection.z > absDirection.y )
				face = direction.z > 0.0 ? 2.0 : 5.0;
			else
				face = direction.y > 0.0 ? 1.0 : 4.0;
		}
		return face;
	}
	vec2 getUV( vec3 direction, float face ) {
		vec2 uv;
		if ( face == 0.0 ) {
			uv = vec2( direction.z, direction.y ) / abs( direction.x );
		} else if ( face == 1.0 ) {
			uv = vec2( - direction.x, - direction.z ) / abs( direction.y );
		} else if ( face == 2.0 ) {
			uv = vec2( - direction.x, direction.y ) / abs( direction.z );
		} else if ( face == 3.0 ) {
			uv = vec2( - direction.z, direction.y ) / abs( direction.x );
		} else if ( face == 4.0 ) {
			uv = vec2( - direction.x, direction.z ) / abs( direction.y );
		} else {
			uv = vec2( direction.x, direction.y ) / abs( direction.z );
		}
		return 0.5 * ( uv + 1.0 );
	}
	vec3 bilinearCubeUV( sampler2D envMap, vec3 direction, float mipInt ) {
		float face = getFace( direction );
		float filterInt = max( cubeUV_minMipLevel - mipInt, 0.0 );
		mipInt = max( mipInt, cubeUV_minMipLevel );
		float faceSize = exp2( mipInt );
		highp vec2 uv = getUV( direction, face ) * ( faceSize - 2.0 ) + 1.0;
		if ( face > 2.0 ) {
			uv.y += faceSize;
			face -= 3.0;
		}
		uv.x += face * faceSize;
		uv.x += filterInt * 3.0 * cubeUV_minTileSize;
		uv.y += 4.0 * ( exp2( CUBEUV_MAX_MIP ) - faceSize );
		uv.x *= CUBEUV_TEXEL_WIDTH;
		uv.y *= CUBEUV_TEXEL_HEIGHT;
		#ifdef texture2DGradEXT
			return texture2DGradEXT( envMap, uv, vec2( 0.0 ), vec2( 0.0 ) ).rgb;
		#else
			return texture2D( envMap, uv ).rgb;
		#endif
	}
	#define cubeUV_r0 1.0
	#define cubeUV_m0 - 2.0
	#define cubeUV_r1 0.8
	#define cubeUV_m1 - 1.0
	#define cubeUV_r4 0.4
	#define cubeUV_m4 2.0
	#define cubeUV_r5 0.305
	#define cubeUV_m5 3.0
	#define cubeUV_r6 0.21
	#define cubeUV_m6 4.0
	float roughnessToMip( float roughness ) {
		float mip = 0.0;
		if ( roughness >= cubeUV_r1 ) {
			mip = ( cubeUV_r0 - roughness ) * ( cubeUV_m1 - cubeUV_m0 ) / ( cubeUV_r0 - cubeUV_r1 ) + cubeUV_m0;
		} else if ( roughness >= cubeUV_r4 ) {
			mip = ( cubeUV_r1 - roughness ) * ( cubeUV_m4 - cubeUV_m1 ) / ( cubeUV_r1 - cubeUV_r4 ) + cubeUV_m1;
		} else if ( roughness >= cubeUV_r5 ) {
			mip = ( cubeUV_r4 - roughness ) * ( cubeUV_m5 - cubeUV_m4 ) / ( cubeUV_r4 - cubeUV_r5 ) + cubeUV_m4;
		} else if ( roughness >= cubeUV_r6 ) {
			mip = ( cubeUV_r5 - roughness ) * ( cubeUV_m6 - cubeUV_m5 ) / ( cubeUV_r5 - cubeUV_r6 ) + cubeUV_m5;
		} else {
			mip = - 2.0 * log2( 1.16 * roughness );		}
		return mip;
	}
	vec4 textureCubeUV( sampler2D envMap, vec3 sampleDir, float roughness ) {
		float mip = clamp( roughnessToMip( roughness ), cubeUV_m0, CUBEUV_MAX_MIP );
		float mipF = fract( mip );
		float mipInt = floor( mip );
		vec3 color0 = bilinearCubeUV( envMap, sampleDir, mipInt );
		if ( mipF == 0.0 ) {
			return vec4( color0, 1.0 );
		} else {
			vec3 color1 = bilinearCubeUV( envMap, sampleDir, mipInt + 1.0 );
			return vec4( mix( color0, color1, mipF ), 1.0 );
		}
	}
#endif`,ep=`vec3 transformedNormal = objectNormal;
#ifdef USE_TANGENT
	vec3 transformedTangent = objectTangent;
#endif
#ifdef USE_BATCHING
	mat3 bm = mat3( batchingMatrix );
	transformedNormal /= vec3( dot( bm[ 0 ], bm[ 0 ] ), dot( bm[ 1 ], bm[ 1 ] ), dot( bm[ 2 ], bm[ 2 ] ) );
	transformedNormal = bm * transformedNormal;
	#ifdef USE_TANGENT
		transformedTangent = bm * transformedTangent;
	#endif
#endif
#ifdef USE_INSTANCING
	mat3 im = mat3( instanceMatrix );
	transformedNormal /= vec3( dot( im[ 0 ], im[ 0 ] ), dot( im[ 1 ], im[ 1 ] ), dot( im[ 2 ], im[ 2 ] ) );
	transformedNormal = im * transformedNormal;
	#ifdef USE_TANGENT
		transformedTangent = im * transformedTangent;
	#endif
#endif
transformedNormal = normalMatrix * transformedNormal;
#ifdef FLIP_SIDED
	transformedNormal = - transformedNormal;
#endif
#ifdef USE_TANGENT
	transformedTangent = ( modelViewMatrix * vec4( transformedTangent, 0.0 ) ).xyz;
#endif`,tp=`#ifdef USE_DISPLACEMENTMAP
	uniform sampler2D displacementMap;
	uniform float displacementScale;
	uniform float displacementBias;
#endif`,ip=`#ifdef USE_DISPLACEMENTMAP
	transformed += normalize( objectNormal ) * ( texture2D( displacementMap, vDisplacementMapUv ).x * displacementScale + displacementBias );
#endif`,rp=`#ifdef USE_EMISSIVEMAP
	vec4 emissiveColor = texture2D( emissiveMap, vEmissiveMapUv );
	#ifdef DECODE_VIDEO_TEXTURE_EMISSIVE
		emissiveColor = sRGBTransferEOTF( emissiveColor );
	#endif
	totalEmissiveRadiance *= emissiveColor.rgb;
#endif`,ap=`#ifdef USE_EMISSIVEMAP
	uniform sampler2D emissiveMap;
#endif`,np="gl_FragColor = linearToOutputTexel( gl_FragColor );",sp=`vec4 LinearTransferOETF( in vec4 value ) {
	return value;
}
vec4 sRGBTransferEOTF( in vec4 value ) {
	return vec4( mix( pow( value.rgb * 0.9478672986 + vec3( 0.0521327014 ), vec3( 2.4 ) ), value.rgb * 0.0773993808, vec3( lessThanEqual( value.rgb, vec3( 0.04045 ) ) ) ), value.a );
}
vec4 sRGBTransferOETF( in vec4 value ) {
	return vec4( mix( pow( value.rgb, vec3( 0.41666 ) ) * 1.055 - vec3( 0.055 ), value.rgb * 12.92, vec3( lessThanEqual( value.rgb, vec3( 0.0031308 ) ) ) ), value.a );
}`,op=`#ifdef USE_ENVMAP
	#ifdef ENV_WORLDPOS
		vec3 cameraToFrag;
		if ( isOrthographic ) {
			cameraToFrag = normalize( vec3( - viewMatrix[ 0 ][ 2 ], - viewMatrix[ 1 ][ 2 ], - viewMatrix[ 2 ][ 2 ] ) );
		} else {
			cameraToFrag = normalize( vWorldPosition - cameraPosition );
		}
		vec3 worldNormal = transformNormalByInverseViewMatrix( normal, viewMatrix );
		#ifdef ENVMAP_MODE_REFLECTION
			vec3 reflectVec = reflect( cameraToFrag, worldNormal );
		#else
			vec3 reflectVec = refract( cameraToFrag, worldNormal, refractionRatio );
		#endif
	#else
		vec3 reflectVec = vReflect;
	#endif
	#ifdef ENVMAP_TYPE_CUBE
		vec4 envColor = textureCube( envMap, envMapRotation * reflectVec );
		#ifdef ENVMAP_BLENDING_MULTIPLY
			outgoingLight = mix( outgoingLight, outgoingLight * envColor.xyz, specularStrength * reflectivity );
		#elif defined( ENVMAP_BLENDING_MIX )
			outgoingLight = mix( outgoingLight, envColor.xyz, specularStrength * reflectivity );
		#elif defined( ENVMAP_BLENDING_ADD )
			outgoingLight += envColor.xyz * specularStrength * reflectivity;
		#endif
	#endif
#endif`,lp=`#ifdef USE_ENVMAP
	uniform float envMapIntensity;
	uniform mat3 envMapRotation;
	#ifdef ENVMAP_TYPE_CUBE
		uniform samplerCube envMap;
	#else
		uniform sampler2D envMap;
	#endif
#endif`,hp=`#ifdef USE_ENVMAP
	uniform float reflectivity;
	#if defined( USE_BUMPMAP ) || defined( USE_NORMALMAP ) || defined( PHONG ) || defined( LAMBERT )
		#define ENV_WORLDPOS
	#endif
	#ifdef ENV_WORLDPOS
		varying vec3 vWorldPosition;
		uniform float refractionRatio;
	#else
		varying vec3 vReflect;
	#endif
#endif`,cp=`#ifdef USE_ENVMAP
	#if defined( USE_BUMPMAP ) || defined( USE_NORMALMAP ) || defined( PHONG ) || defined( LAMBERT )
		#define ENV_WORLDPOS
	#endif
	#ifdef ENV_WORLDPOS
		
		varying vec3 vWorldPosition;
	#else
		varying vec3 vReflect;
		uniform float refractionRatio;
	#endif
#endif`,up=`#ifdef USE_ENVMAP
	#ifdef ENV_WORLDPOS
		vWorldPosition = worldPosition.xyz;
	#else
		vec3 cameraToVertex;
		if ( isOrthographic ) {
			cameraToVertex = normalize( vec3( - viewMatrix[ 0 ][ 2 ], - viewMatrix[ 1 ][ 2 ], - viewMatrix[ 2 ][ 2 ] ) );
		} else {
			cameraToVertex = normalize( worldPosition.xyz - cameraPosition );
		}
		vec3 worldNormal = transformNormalByInverseViewMatrix( transformedNormal, viewMatrix );
		#ifdef ENVMAP_MODE_REFLECTION
			vReflect = reflect( cameraToVertex, worldNormal );
		#else
			vReflect = refract( cameraToVertex, worldNormal, refractionRatio );
		#endif
	#endif
#endif`,dp=`#ifdef USE_FOG
	vFogDepth = - mvPosition.z;
#endif`,pp=`#ifdef USE_FOG
	varying float vFogDepth;
#endif`,Ap=`#ifdef USE_FOG
	#ifdef FOG_EXP2
		float fogFactor = 1.0 - exp( - fogDensity * fogDensity * vFogDepth * vFogDepth );
	#else
		float fogFactor = smoothstep( fogNear, fogFar, vFogDepth );
	#endif
	gl_FragColor.rgb = mix( gl_FragColor.rgb, fogColor, fogFactor );
#endif`,fp=`#ifdef USE_FOG
	uniform vec3 fogColor;
	varying float vFogDepth;
	#ifdef FOG_EXP2
		uniform float fogDensity;
	#else
		uniform float fogNear;
		uniform float fogFar;
	#endif
#endif`,mp=`#ifdef USE_GRADIENTMAP
	uniform sampler2D gradientMap;
#endif
vec3 getGradientIrradiance( vec3 normal, vec3 lightDirection ) {
	float dotNL = dot( normal, lightDirection );
	vec2 coord = vec2( dotNL * 0.5 + 0.5, 0.0 );
	#ifdef USE_GRADIENTMAP
		return vec3( texture2D( gradientMap, coord ).r );
	#else
		vec2 fw = fwidth( coord ) * 0.5;
		return mix( vec3( 0.7 ), vec3( 1.0 ), smoothstep( 0.7 - fw.x, 0.7 + fw.x, coord.x ) );
	#endif
}`,gp=`#ifdef USE_LIGHTMAP
	uniform sampler2D lightMap;
	uniform float lightMapIntensity;
#endif`,vp=`LambertMaterial material;
material.diffuseColor = diffuseColor.rgb;
material.specularStrength = specularStrength;`,_p=`varying vec3 vViewPosition;
struct LambertMaterial {
	vec3 diffuseColor;
	float specularStrength;
};
void RE_Direct_Lambert( const in IncidentLight directLight, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in LambertMaterial material, inout ReflectedLight reflectedLight ) {
	float dotNL = saturate( dot( geometryNormal, directLight.direction ) );
	vec3 irradiance = dotNL * directLight.color;
	reflectedLight.directDiffuse += irradiance * BRDF_Lambert( material.diffuseColor );
}
void RE_IndirectDiffuse_Lambert( const in vec3 irradiance, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in LambertMaterial material, inout ReflectedLight reflectedLight ) {
	reflectedLight.indirectDiffuse += irradiance * BRDF_Lambert( material.diffuseColor );
}
#define RE_Direct				RE_Direct_Lambert
#define RE_IndirectDiffuse		RE_IndirectDiffuse_Lambert`,Mp=`uniform bool receiveShadow;
uniform vec3 ambientLightColor;
#if defined( USE_LIGHT_PROBES )
	uniform vec3 lightProbe[ 9 ];
#endif
vec3 shGetIrradianceAt( in vec3 normal, in vec3 shCoefficients[ 9 ] ) {
	float x = normal.x, y = normal.y, z = normal.z;
	vec3 result = shCoefficients[ 0 ] * 0.886227;
	result += shCoefficients[ 1 ] * 2.0 * 0.511664 * y;
	result += shCoefficients[ 2 ] * 2.0 * 0.511664 * z;
	result += shCoefficients[ 3 ] * 2.0 * 0.511664 * x;
	result += shCoefficients[ 4 ] * 2.0 * 0.429043 * x * y;
	result += shCoefficients[ 5 ] * 2.0 * 0.429043 * y * z;
	result += shCoefficients[ 6 ] * ( 0.743125 * z * z - 0.247708 );
	result += shCoefficients[ 7 ] * 2.0 * 0.429043 * x * z;
	result += shCoefficients[ 8 ] * 0.429043 * ( x * x - y * y );
	return result;
}
vec3 getLightProbeIrradiance( const in vec3 lightProbe[ 9 ], const in vec3 normal ) {
	vec3 worldNormal = transformNormalByInverseViewMatrix( normal, viewMatrix );
	vec3 irradiance = shGetIrradianceAt( worldNormal, lightProbe );
	return irradiance;
}
vec3 getAmbientLightIrradiance( const in vec3 ambientLightColor ) {
	vec3 irradiance = ambientLightColor;
	return irradiance;
}
float getDistanceAttenuation( const in float lightDistance, const in float cutoffDistance, const in float decayExponent ) {
	float distanceFalloff = 1.0 / max( pow( lightDistance, decayExponent ), 0.01 );
	if ( cutoffDistance > 0.0 ) {
		distanceFalloff *= pow2( saturate( 1.0 - pow4( lightDistance / cutoffDistance ) ) );
	}
	return distanceFalloff;
}
float getSpotAttenuation( const in float coneCosine, const in float penumbraCosine, const in float angleCosine ) {
	return smoothstep( coneCosine, penumbraCosine, angleCosine );
}
#if NUM_SUN_LIGHTS > 0
	struct SunLight {
		vec3 direction;
		vec3 color;
	};
	uniform SunLight sunLights[ NUM_SUN_LIGHTS ];
	void getSunLightInfo( const in SunLight sunLight, out IncidentLight light ) {
		light.color = sunLight.color;
		light.direction = sunLight.direction;
		light.visible = true;
	}
#endif
#if NUM_DIR_LIGHTS > 0
	struct DirectionalLight {
		vec3 direction;
		vec3 color;
	};
	uniform DirectionalLight directionalLights[ NUM_DIR_LIGHTS ];
	void getDirectionalLightInfo( const in DirectionalLight directionalLight, out IncidentLight light ) {
		light.color = directionalLight.color;
		light.direction = directionalLight.direction;
		light.visible = true;
	}
#endif
#if NUM_POINT_LIGHTS > 0
	struct PointLight {
		vec3 position;
		vec3 color;
		float distance;
		float decay;
	};
	uniform PointLight pointLights[ NUM_POINT_LIGHTS ];
	void getPointLightInfo( const in PointLight pointLight, const in vec3 geometryPosition, out IncidentLight light ) {
		vec3 lVector = pointLight.position - geometryPosition;
		light.direction = normalize( lVector );
		float lightDistance = length( lVector );
		light.color = pointLight.color;
		light.color *= getDistanceAttenuation( lightDistance, pointLight.distance, pointLight.decay );
		light.visible = ( light.color != vec3( 0.0 ) );
	}
#endif
#if NUM_SPOT_LIGHTS > 0
	struct SpotLight {
		vec3 position;
		vec3 direction;
		vec3 color;
		float distance;
		float decay;
		float coneCos;
		float penumbraCos;
	};
	uniform SpotLight spotLights[ NUM_SPOT_LIGHTS ];
	void getSpotLightInfo( const in SpotLight spotLight, const in vec3 geometryPosition, out IncidentLight light ) {
		vec3 lVector = spotLight.position - geometryPosition;
		light.direction = normalize( lVector );
		float angleCos = dot( light.direction, spotLight.direction );
		float spotAttenuation = getSpotAttenuation( spotLight.coneCos, spotLight.penumbraCos, angleCos );
		if ( spotAttenuation > 0.0 ) {
			float lightDistance = length( lVector );
			light.color = spotLight.color * spotAttenuation;
			light.color *= getDistanceAttenuation( lightDistance, spotLight.distance, spotLight.decay );
			light.visible = ( light.color != vec3( 0.0 ) );
		} else {
			light.color = vec3( 0.0 );
			light.visible = false;
		}
	}
#endif
#if NUM_RECT_AREA_LIGHTS > 0
	struct RectAreaLight {
		vec3 color;
		vec3 position;
		vec3 halfWidth;
		vec3 halfHeight;
	};
	uniform sampler2D ltc_1;	uniform sampler2D ltc_2;
	uniform RectAreaLight rectAreaLights[ NUM_RECT_AREA_LIGHTS ];
#endif
#if NUM_HEMI_LIGHTS > 0
	struct HemisphereLight {
		vec3 direction;
		vec3 skyColor;
		vec3 groundColor;
	};
	uniform HemisphereLight hemisphereLights[ NUM_HEMI_LIGHTS ];
	vec3 getHemisphereLightIrradiance( const in HemisphereLight hemiLight, const in vec3 normal ) {
		float dotNL = dot( normal, hemiLight.direction );
		float hemiDiffuseWeight = 0.5 * dotNL + 0.5;
		vec3 irradiance = mix( hemiLight.groundColor, hemiLight.skyColor, hemiDiffuseWeight );
		return irradiance;
	}
#endif
#include <lightprobes_pars_fragment>`,xp=`#ifdef USE_ENVMAP
	vec3 getIBLIrradiance( const in vec3 normal ) {
		#ifdef ENVMAP_TYPE_CUBE_UV
			vec3 worldNormal = transformNormalByInverseViewMatrix( normal, viewMatrix );
			vec4 envMapColor = textureCubeUV( envMap, envMapRotation * worldNormal, 1.0 );
			return PI * envMapColor.rgb * envMapIntensity;
		#else
			return vec3( 0.0 );
		#endif
	}
	vec3 getIBLRadiance( const in vec3 viewDir, const in vec3 normal, const in float roughness ) {
		#ifdef ENVMAP_TYPE_CUBE_UV
			vec3 reflectVec = reflect( - viewDir, normal );
			reflectVec = normalize( mix( reflectVec, normal, pow4( roughness ) ) );
			reflectVec = transformDirectionByInverseViewMatrix( reflectVec, viewMatrix );
			vec4 envMapColor = textureCubeUV( envMap, envMapRotation * reflectVec, roughness );
			return envMapColor.rgb * envMapIntensity;
		#else
			return vec3( 0.0 );
		#endif
	}
	#ifdef USE_RETROREFLECTION
		vec3 getIBLRetroRadiance( const in vec3 viewDir, const in vec3 normal, const in float roughness ) {
			#ifdef ENVMAP_TYPE_CUBE_UV
				vec3 retroVec = normalize( mix( viewDir, normal, pow4( roughness ) ) );
				retroVec = transformDirectionByInverseViewMatrix( retroVec, viewMatrix );
				vec4 envMapColor = textureCubeUV( envMap, envMapRotation * retroVec, roughness );
				return envMapColor.rgb * envMapIntensity;
			#else
				return vec3( 0.0 );
			#endif
		}
	#endif
	#ifdef USE_ANISOTROPY
		vec3 getIBLAnisotropyRadiance( const in vec3 viewDir, const in vec3 normal, const in float roughness, const in vec3 bitangent, const in float anisotropy ) {
			#ifdef ENVMAP_TYPE_CUBE_UV
				vec3 bentNormal = cross( bitangent, viewDir );
				bentNormal = normalize( cross( bentNormal, bitangent ) );
				bentNormal = normalize( mix( bentNormal, normal, pow2( pow2( 1.0 - anisotropy * ( 1.0 - roughness ) ) ) ) );
				return getIBLRadiance( viewDir, bentNormal, roughness );
			#else
				return vec3( 0.0 );
			#endif
		}
		#ifdef USE_RETROREFLECTION
			vec3 getIBLAnisotropyRetroRadiance( const in vec3 viewDir, const in vec3 normal, const in float roughness, const in vec3 bitangent, const in float anisotropy ) {
				#ifdef ENVMAP_TYPE_CUBE_UV
					vec3 bentNormal = cross( bitangent, viewDir );
					bentNormal = normalize( cross( bentNormal, bitangent ) );
					bentNormal = normalize( mix( bentNormal, normal, pow2( pow2( 1.0 - anisotropy * ( 1.0 - roughness ) ) ) ) );
					return getIBLRetroRadiance( viewDir, bentNormal, roughness );
				#else
					return vec3( 0.0 );
				#endif
			}
		#endif
	#endif
#endif`,Sp=`ToonMaterial material;
material.diffuseColor = diffuseColor.rgb;`,yp=`varying vec3 vViewPosition;
struct ToonMaterial {
	vec3 diffuseColor;
};
void RE_Direct_Toon( const in IncidentLight directLight, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in ToonMaterial material, inout ReflectedLight reflectedLight ) {
	vec3 irradiance = getGradientIrradiance( geometryNormal, directLight.direction ) * directLight.color;
	reflectedLight.directDiffuse += irradiance * BRDF_Lambert( material.diffuseColor );
}
void RE_IndirectDiffuse_Toon( const in vec3 irradiance, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in ToonMaterial material, inout ReflectedLight reflectedLight ) {
	reflectedLight.indirectDiffuse += irradiance * BRDF_Lambert( material.diffuseColor );
}
#define RE_Direct				RE_Direct_Toon
#define RE_IndirectDiffuse		RE_IndirectDiffuse_Toon`,Ep=`BlinnPhongMaterial material;
material.diffuseColor = diffuseColor.rgb;
material.specularColor = specular;
material.specularShininess = shininess;
material.specularStrength = specularStrength;`,wp=`varying vec3 vViewPosition;
struct BlinnPhongMaterial {
	vec3 diffuseColor;
	vec3 specularColor;
	float specularShininess;
	float specularStrength;
};
void RE_Direct_BlinnPhong( const in IncidentLight directLight, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in BlinnPhongMaterial material, inout ReflectedLight reflectedLight ) {
	float dotNL = saturate( dot( geometryNormal, directLight.direction ) );
	vec3 irradiance = dotNL * directLight.color;
	reflectedLight.directDiffuse += irradiance * BRDF_Lambert( material.diffuseColor );
	reflectedLight.directSpecular += irradiance * BRDF_BlinnPhong( directLight.direction, geometryViewDir, geometryNormal, material.specularColor, material.specularShininess ) * material.specularStrength;
}
void RE_IndirectDiffuse_BlinnPhong( const in vec3 irradiance, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in BlinnPhongMaterial material, inout ReflectedLight reflectedLight ) {
	reflectedLight.indirectDiffuse += irradiance * BRDF_Lambert( material.diffuseColor );
}
#define RE_Direct				RE_Direct_BlinnPhong
#define RE_IndirectDiffuse		RE_IndirectDiffuse_BlinnPhong`,Tp=`PhysicalMaterial material;
material.diffuseColor = diffuseColor.rgb;
material.diffuseContribution = diffuseColor.rgb * ( 1.0 - metalnessFactor );
material.metalness = metalnessFactor;
vec3 dxy = max( abs( dFdx( nonPerturbedNormal ) ), abs( dFdy( nonPerturbedNormal ) ) );
float geometryRoughness = max( max( dxy.x, dxy.y ), dxy.z );
material.roughness = max( roughnessFactor, 0.0525 );material.roughness += geometryRoughness;
material.roughness = min( material.roughness, 1.0 );
#ifdef IOR
	material.ior = ior;
	#ifdef USE_SPECULAR
		float specularIntensityFactor = specularIntensity;
		vec3 specularColorFactor = specularColor;
		#ifdef USE_SPECULAR_COLORMAP
			specularColorFactor *= texture2D( specularColorMap, vSpecularColorMapUv ).rgb;
		#endif
		#ifdef USE_SPECULAR_INTENSITYMAP
			specularIntensityFactor *= texture2D( specularIntensityMap, vSpecularIntensityMapUv ).a;
		#endif
		material.specularF90 = mix( specularIntensityFactor, 1.0, metalnessFactor );
	#else
		float specularIntensityFactor = 1.0;
		vec3 specularColorFactor = vec3( 1.0 );
		material.specularF90 = 1.0;
	#endif
	material.specularColor = min( pow2( ( material.ior - 1.0 ) / ( material.ior + 1.0 ) ) * specularColorFactor, vec3( 1.0 ) ) * specularIntensityFactor;
	material.specularColorBlended = mix( material.specularColor, diffuseColor.rgb, metalnessFactor );
#else
	material.specularColor = vec3( 0.04 );
	material.specularColorBlended = mix( material.specularColor, diffuseColor.rgb, metalnessFactor );
	material.specularF90 = 1.0;
#endif
#ifdef USE_CLEARCOAT
	material.clearcoat = clearcoat;
	material.clearcoatRoughness = clearcoatRoughness;
	material.clearcoatF0 = vec3( 0.04 );
	material.clearcoatF90 = 1.0;
	#ifdef USE_CLEARCOATMAP
		material.clearcoat *= texture2D( clearcoatMap, vClearcoatMapUv ).x;
	#endif
	#ifdef USE_CLEARCOAT_ROUGHNESSMAP
		material.clearcoatRoughness *= texture2D( clearcoatRoughnessMap, vClearcoatRoughnessMapUv ).y;
	#endif
	material.clearcoat = saturate( material.clearcoat );	material.clearcoatRoughness = max( material.clearcoatRoughness, 0.0525 );
	material.clearcoatRoughness += geometryRoughness;
	material.clearcoatRoughness = min( material.clearcoatRoughness, 1.0 );
#endif
#ifdef USE_DISPERSION
	material.dispersion = dispersion;
#endif
#ifdef USE_RETROREFLECTION
	material.retroreflectivity = retroreflectivity;
#endif
#ifdef USE_IRIDESCENCE
	material.iridescence = iridescence;
	material.iridescenceIOR = iridescenceIOR;
	#ifdef USE_IRIDESCENCEMAP
		material.iridescence *= texture2D( iridescenceMap, vIridescenceMapUv ).r;
	#endif
	#ifdef USE_IRIDESCENCE_THICKNESSMAP
		material.iridescenceThickness = (iridescenceThicknessMaximum - iridescenceThicknessMinimum) * texture2D( iridescenceThicknessMap, vIridescenceThicknessMapUv ).g + iridescenceThicknessMinimum;
	#else
		material.iridescenceThickness = iridescenceThicknessMaximum;
	#endif
#endif
#ifdef USE_SHEEN
	material.sheenColor = sheenColor;
	#ifdef USE_SHEEN_COLORMAP
		material.sheenColor *= texture2D( sheenColorMap, vSheenColorMapUv ).rgb;
	#endif
	material.sheenRoughness = clamp( sheenRoughness, 0.0001, 1.0 );
	#ifdef USE_SHEEN_ROUGHNESSMAP
		material.sheenRoughness *= texture2D( sheenRoughnessMap, vSheenRoughnessMapUv ).a;
	#endif
#endif
#ifdef USE_ANISOTROPY
	#ifdef USE_ANISOTROPYMAP
		mat2 anisotropyMat = mat2( anisotropyVector.x, anisotropyVector.y, - anisotropyVector.y, anisotropyVector.x );
		vec3 anisotropyPolar = texture2D( anisotropyMap, vAnisotropyMapUv ).rgb;
		vec2 anisotropyV = anisotropyMat * normalize( 2.0 * anisotropyPolar.rg - vec2( 1.0 ) ) * anisotropyPolar.b;
	#else
		vec2 anisotropyV = anisotropyVector;
	#endif
	material.anisotropy = length( anisotropyV );
	if( material.anisotropy == 0.0 ) {
		anisotropyV = vec2( 1.0, 0.0 );
	} else {
		anisotropyV /= material.anisotropy;
		material.anisotropy = saturate( material.anisotropy );
	}
	material.alphaT = mix( pow2( material.roughness ), 1.0, pow2( material.anisotropy ) );
	material.anisotropyT = tbn[ 0 ] * anisotropyV.x + tbn[ 1 ] * anisotropyV.y;
	material.anisotropyB = tbn[ 1 ] * anisotropyV.x - tbn[ 0 ] * anisotropyV.y;
#endif`,bp=`uniform sampler2D dfgLUT;
struct PhysicalMaterial {
	vec3 diffuseColor;
	vec3 diffuseContribution;
	vec3 specularColor;
	vec3 specularColorBlended;
	float roughness;
	float metalness;
	float specularF90;
	float dispersion;
	vec2 dfg;
	vec3 multiScatteringCompensation;
	#ifdef USE_RETROREFLECTION
		float retroreflectivity;
	#endif
	#ifdef USE_CLEARCOAT
		float clearcoat;
		float clearcoatRoughness;
		vec3 clearcoatF0;
		float clearcoatF90;
	#endif
	#ifdef USE_IRIDESCENCE
		float iridescence;
		float iridescenceIOR;
		float iridescenceThickness;
		vec3 iridescenceFresnel;
		vec3 iridescenceF0Dielectric;
		vec3 iridescenceF0Metallic;
	#endif
	#ifdef USE_SHEEN
		vec3 sheenColor;
		float sheenRoughness;
	#endif
	#ifdef IOR
		float ior;
	#endif
	#ifdef USE_TRANSMISSION
		float transmission;
		float transmissionAlpha;
		float thickness;
		float attenuationDistance;
		vec3 attenuationColor;
	#endif
	#ifdef USE_ANISOTROPY
		float anisotropy;
		float alphaT;
		vec3 anisotropyT;
		vec3 anisotropyB;
	#endif
};
vec3 clearcoatSpecularDirect = vec3( 0.0 );
vec3 clearcoatSpecularIndirect = vec3( 0.0 );
vec3 sheenSpecularDirect = vec3( 0.0 );
vec3 sheenSpecularIndirect = vec3(0.0 );
vec3 Schlick_to_F0( const in vec3 f, const in float f90, const in float dotVH ) {
    float x = clamp( 1.0 - dotVH, 0.0, 1.0 );
    float x2 = x * x;
    float x5 = clamp( x * x2 * x2, 0.0, 0.9999 );
    return ( f - vec3( f90 ) * x5 ) / ( 1.0 - x5 );
}
float V_GGX_SmithCorrelated( const in float alpha, const in float dotNL, const in float dotNV ) {
	float a2 = pow2( alpha );
	float gv = dotNL * sqrt( a2 + ( 1.0 - a2 ) * pow2( dotNV ) );
	float gl = dotNV * sqrt( a2 + ( 1.0 - a2 ) * pow2( dotNL ) );
	return 0.5 / max( gv + gl, EPSILON );
}
float D_GGX( const in float alpha, const in float dotNH ) {
	float a2 = pow2( alpha );
	float denom = pow2( dotNH ) * ( a2 - 1.0 ) + 1.0;
	return RECIPROCAL_PI * a2 / pow2( denom );
}
#ifdef USE_ANISOTROPY
	float V_GGX_SmithCorrelated_Anisotropic( const in float alphaT, const in float alphaB, const in float dotTV, const in float dotBV, const in float dotTL, const in float dotBL, const in float dotNV, const in float dotNL ) {
		float gv = dotNL * length( vec3( alphaT * dotTV, alphaB * dotBV, dotNV ) );
		float gl = dotNV * length( vec3( alphaT * dotTL, alphaB * dotBL, dotNL ) );
		return 0.5 / max( gv + gl, EPSILON );
	}
	float D_GGX_Anisotropic( const in float alphaT, const in float alphaB, const in float dotNH, const in float dotTH, const in float dotBH ) {
		float a2 = alphaT * alphaB;
		highp vec3 v = vec3( alphaB * dotTH, alphaT * dotBH, a2 * dotNH );
		highp float v2 = dot( v, v );
		float w2 = a2 / v2;
		return RECIPROCAL_PI * a2 * pow2 ( w2 );
	}
#endif
#ifdef USE_CLEARCOAT
	vec3 BRDF_GGX_Clearcoat( const in vec3 lightDir, const in vec3 viewDir, const in vec3 normal, const in PhysicalMaterial material) {
		vec3 f0 = material.clearcoatF0;
		float f90 = material.clearcoatF90;
		float roughness = material.clearcoatRoughness;
		float alpha = pow2( roughness );
		vec3 halfDir = normalize( lightDir + viewDir );
		float dotNL = saturate( dot( normal, lightDir ) );
		float dotNV = saturate( dot( normal, viewDir ) );
		float dotNH = saturate( dot( normal, halfDir ) );
		float dotVH = saturate( dot( viewDir, halfDir ) );
		vec3 F = F_Schlick( f0, f90, dotVH );
		float V = V_GGX_SmithCorrelated( alpha, dotNL, dotNV );
		float D = D_GGX( alpha, dotNH );
		return F * ( V * D );
	}
#endif
vec3 BRDF_GGX( const in vec3 lightDir, const in vec3 viewDir, const in vec3 normal, const in PhysicalMaterial material ) {
	vec3 f0 = material.specularColorBlended;
	float f90 = material.specularF90;
	float roughness = material.roughness;
	float alpha = pow2( roughness );
	vec3 halfDir = normalize( lightDir + viewDir );
	float dotNL = saturate( dot( normal, lightDir ) );
	float dotNV = saturate( dot( normal, viewDir ) );
	float dotNH = saturate( dot( normal, halfDir ) );
	float dotVH = saturate( dot( viewDir, halfDir ) );
	vec3 F = F_Schlick( f0, f90, dotVH );
	#ifdef USE_IRIDESCENCE
		F = mix( F, material.iridescenceFresnel, material.iridescence );
	#endif
	#ifdef USE_ANISOTROPY
		float dotTL = dot( material.anisotropyT, lightDir );
		float dotTV = dot( material.anisotropyT, viewDir );
		float dotTH = dot( material.anisotropyT, halfDir );
		float dotBL = dot( material.anisotropyB, lightDir );
		float dotBV = dot( material.anisotropyB, viewDir );
		float dotBH = dot( material.anisotropyB, halfDir );
		float V = V_GGX_SmithCorrelated_Anisotropic( material.alphaT, alpha, dotTV, dotBV, dotTL, dotBL, dotNV, dotNL );
		float D = D_GGX_Anisotropic( material.alphaT, alpha, dotNH, dotTH, dotBH );
	#else
		float V = V_GGX_SmithCorrelated( alpha, dotNL, dotNV );
		float D = D_GGX( alpha, dotNH );
	#endif
	return F * ( V * D );
}
vec2 LTC_Uv( const in vec3 N, const in vec3 V, const in float roughness ) {
	const float LUT_SIZE = 64.0;
	const float LUT_SCALE = ( LUT_SIZE - 1.0 ) / LUT_SIZE;
	const float LUT_BIAS = 0.5 / LUT_SIZE;
	float dotNV = saturate( dot( N, V ) );
	vec2 uv = vec2( roughness, sqrt( 1.0 - dotNV ) );
	uv = uv * LUT_SCALE + LUT_BIAS;
	return uv;
}
float LTC_ClippedSphereFormFactor( const in vec3 f ) {
	float l = length( f );
	return max( ( l * l + f.z ) / ( l + 1.0 ), 0.0 );
}
vec3 LTC_EdgeVectorFormFactor( const in vec3 v1, const in vec3 v2 ) {
	float x = dot( v1, v2 );
	float y = abs( x );
	float a = 0.8543985 + ( 0.4965155 + 0.0145206 * y ) * y;
	float b = 3.4175940 + ( 4.1616724 + y ) * y;
	float v = a / b;
	float theta_sintheta = ( x > 0.0 ) ? v : 0.5 * inversesqrt( max( 1.0 - x * x, 1e-7 ) ) - v;
	return cross( v1, v2 ) * theta_sintheta;
}
vec3 LTC_Evaluate( const in vec3 N, const in vec3 V, const in vec3 P, const in mat3 mInv, const in vec3 rectCoords[ 4 ] ) {
	vec3 v1 = rectCoords[ 1 ] - rectCoords[ 0 ];
	vec3 v2 = rectCoords[ 3 ] - rectCoords[ 0 ];
	vec3 lightNormal = cross( v1, v2 );
	if( dot( lightNormal, P - rectCoords[ 0 ] ) < 0.0 ) return vec3( 0.0 );
	vec3 T1, T2;
	T1 = normalize( V - N * dot( V, N ) );
	T2 = - cross( N, T1 );
	mat3 mat = mInv * transpose( mat3( T1, T2, N ) );
	vec3 coords[ 4 ];
	coords[ 0 ] = mat * ( rectCoords[ 0 ] - P );
	coords[ 1 ] = mat * ( rectCoords[ 1 ] - P );
	coords[ 2 ] = mat * ( rectCoords[ 2 ] - P );
	coords[ 3 ] = mat * ( rectCoords[ 3 ] - P );
	coords[ 0 ] = normalize( coords[ 0 ] );
	coords[ 1 ] = normalize( coords[ 1 ] );
	coords[ 2 ] = normalize( coords[ 2 ] );
	coords[ 3 ] = normalize( coords[ 3 ] );
	vec3 vectorFormFactor = vec3( 0.0 );
	vectorFormFactor += LTC_EdgeVectorFormFactor( coords[ 0 ], coords[ 1 ] );
	vectorFormFactor += LTC_EdgeVectorFormFactor( coords[ 1 ], coords[ 2 ] );
	vectorFormFactor += LTC_EdgeVectorFormFactor( coords[ 2 ], coords[ 3 ] );
	vectorFormFactor += LTC_EdgeVectorFormFactor( coords[ 3 ], coords[ 0 ] );
	float result = LTC_ClippedSphereFormFactor( vectorFormFactor );
	return vec3( result );
}
#if defined( USE_SHEEN )
float D_Charlie( float roughness, float dotNH ) {
	float alpha = pow2( roughness );
	float invAlpha = 1.0 / alpha;
	float cos2h = dotNH * dotNH;
	float sin2h = max( 1.0 - cos2h, 0.0078125 );
	return ( 2.0 + invAlpha ) * pow( sin2h, invAlpha * 0.5 ) / ( 2.0 * PI );
}
float V_Neubelt( float dotNV, float dotNL ) {
	return saturate( 1.0 / ( 4.0 * ( dotNL + dotNV - dotNL * dotNV ) ) );
}
vec3 BRDF_Sheen( const in vec3 lightDir, const in vec3 viewDir, const in vec3 normal, vec3 sheenColor, const in float sheenRoughness ) {
	vec3 halfDir = normalize( lightDir + viewDir );
	float dotNL = saturate( dot( normal, lightDir ) );
	float dotNV = saturate( dot( normal, viewDir ) );
	float dotNH = saturate( dot( normal, halfDir ) );
	float D = D_Charlie( sheenRoughness, dotNH );
	float V = V_Neubelt( dotNV, dotNL );
	return sheenColor * ( D * V );
}
#endif
float IBLSheenBRDF( const in vec3 normal, const in vec3 viewDir, const in float roughness ) {
	float dotNV = saturate( dot( normal, viewDir ) );
	float r2 = roughness * roughness;
	float rInv = 1.0 / ( roughness + 0.1 );
	float a = -1.9362 + 1.0678 * roughness + 0.4573 * r2 - 0.8469 * rInv;
	float b = -0.6014 + 0.5538 * roughness - 0.4670 * r2 - 0.1255 * rInv;
	float DG = exp( a * dotNV + b );
	return saturate( DG );
}
vec3 EnvironmentBRDF( const in vec3 normal, const in vec3 viewDir, const in vec3 specularColor, const in float specularF90, const in float roughness ) {
	float dotNV = saturate( dot( normal, viewDir ) );
	vec2 fab = texture2D( dfgLUT, vec2( roughness, dotNV ) ).rg;
	return specularColor * fab.x + specularF90 * fab.y;
}
#ifdef USE_IRIDESCENCE
void computeMultiscatteringIridescence( const in vec2 fab, const in vec3 specularColor, const in float specularF90, const in float iridescence, const in vec3 iridescenceF0, inout vec3 singleScatter, inout vec3 multiScatter ) {
#else
void computeMultiscattering( const in vec2 fab, const in vec3 specularColor, const in float specularF90, inout vec3 singleScatter, inout vec3 multiScatter ) {
#endif
	#ifdef USE_IRIDESCENCE
		vec3 Fr = mix( specularColor, iridescenceF0, iridescence );
	#else
		vec3 Fr = specularColor;
	#endif
	vec3 FssEss = Fr * fab.x + specularF90 * fab.y;
	float Ess = fab.x + fab.y;
	float Ems = 1.0 - Ess;
	vec3 Favg = Fr + ( 1.0 - Fr ) * 0.047619;	vec3 Fms = FssEss * Favg / ( 1.0 - Ems * Favg );
	singleScatter += FssEss;
	multiScatter += Fms * Ems;
}
#if NUM_RECT_AREA_LIGHTS > 0
	void RE_Direct_RectArea_Physical( const in RectAreaLight rectAreaLight, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in PhysicalMaterial material, inout ReflectedLight reflectedLight ) {
		vec3 normal = geometryNormal;
		vec3 viewDir = geometryViewDir;
		vec3 position = geometryPosition;
		vec3 lightPos = rectAreaLight.position;
		vec3 halfWidth = rectAreaLight.halfWidth;
		vec3 halfHeight = rectAreaLight.halfHeight;
		vec3 lightColor = rectAreaLight.color;
		float roughness = material.roughness;
		vec3 rectCoords[ 4 ];
		rectCoords[ 0 ] = lightPos + halfWidth - halfHeight;		rectCoords[ 1 ] = lightPos - halfWidth - halfHeight;
		rectCoords[ 2 ] = lightPos - halfWidth + halfHeight;
		rectCoords[ 3 ] = lightPos + halfWidth + halfHeight;
		vec2 uv = LTC_Uv( normal, viewDir, roughness );
		vec4 t1 = texture2D( ltc_1, uv );
		vec4 t2 = texture2D( ltc_2, uv );
		mat3 mInv = mat3(
			vec3( t1.x, 0, t1.y ),
			vec3(    0, 1,    0 ),
			vec3( t1.z, 0, t1.w )
		);
		vec3 fresnel = ( material.specularColorBlended * t2.x + ( material.specularF90 - material.specularColorBlended ) * t2.y );
		reflectedLight.directSpecular += lightColor * fresnel * LTC_Evaluate( normal, viewDir, position, mInv, rectCoords );
		reflectedLight.directDiffuse += lightColor * material.diffuseContribution * LTC_Evaluate( normal, viewDir, position, mat3( 1.0 ), rectCoords );
		#ifdef USE_CLEARCOAT
			vec3 Ncc = geometryClearcoatNormal;
			vec2 uvClearcoat = LTC_Uv( Ncc, viewDir, material.clearcoatRoughness );
			vec4 t1Clearcoat = texture2D( ltc_1, uvClearcoat );
			vec4 t2Clearcoat = texture2D( ltc_2, uvClearcoat );
			mat3 mInvClearcoat = mat3(
				vec3( t1Clearcoat.x, 0, t1Clearcoat.y ),
				vec3(             0, 1,             0 ),
				vec3( t1Clearcoat.z, 0, t1Clearcoat.w )
			);
			vec3 fresnelClearcoat = material.clearcoatF0 * t2Clearcoat.x + ( material.clearcoatF90 - material.clearcoatF0 ) * t2Clearcoat.y;
			clearcoatSpecularDirect += lightColor * fresnelClearcoat * LTC_Evaluate( Ncc, viewDir, position, mInvClearcoat, rectCoords );
		#endif
	}
#endif
void RE_Direct_Physical( const in IncidentLight directLight, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in PhysicalMaterial material, inout ReflectedLight reflectedLight ) {
	float dotNL = saturate( dot( geometryNormal, directLight.direction ) );
	vec3 irradiance = dotNL * directLight.color;
	#ifdef USE_CLEARCOAT
		float dotNLcc = saturate( dot( geometryClearcoatNormal, directLight.direction ) );
		vec3 ccIrradiance = dotNLcc * directLight.color;
		clearcoatSpecularDirect += ccIrradiance * BRDF_GGX_Clearcoat( directLight.direction, geometryViewDir, geometryClearcoatNormal, material );
	#endif
	#ifdef USE_SHEEN
 
 		sheenSpecularDirect += irradiance * BRDF_Sheen( directLight.direction, geometryViewDir, geometryNormal, material.sheenColor, material.sheenRoughness );
 
 		float sheenAlbedoV = IBLSheenBRDF( geometryNormal, geometryViewDir, material.sheenRoughness );
 		float sheenAlbedoL = IBLSheenBRDF( geometryNormal, directLight.direction, material.sheenRoughness );
 
 		float sheenEnergyComp = 1.0 - max3( material.sheenColor ) * max( sheenAlbedoV, sheenAlbedoL );
 
 		irradiance *= sheenEnergyComp;
 
 	#endif
	vec3 specularBRDF = BRDF_GGX( directLight.direction, geometryViewDir, geometryNormal, material );
	#ifdef USE_RETROREFLECTION
		vec3 retroViewDir = reflect( - geometryViewDir, geometryNormal );
		vec3 retroSpecularBRDF = BRDF_GGX( directLight.direction, retroViewDir, geometryNormal, material );
		specularBRDF = mix( specularBRDF, retroSpecularBRDF, saturate( material.retroreflectivity ) );
	#endif
	reflectedLight.directSpecular += irradiance * specularBRDF * material.multiScatteringCompensation;
	vec3 halfDir = normalize( directLight.direction + geometryViewDir );
	float dotVH = saturate( dot( geometryViewDir, halfDir ) );
	vec3 F = F_Schlick( material.specularColor, material.specularF90, dotVH );
	#ifdef USE_RETROREFLECTION
		vec3 retroHalfDir = normalize( directLight.direction + retroViewDir );
		float dotRetroVH = saturate( dot( retroViewDir, retroHalfDir ) );
		vec3 retroF = F_Schlick( material.specularColor, material.specularF90, dotRetroVH );
		F = mix( F, retroF, saturate( material.retroreflectivity ) );
	#endif
	reflectedLight.directDiffuse += irradiance * BRDF_Lambert( material.diffuseContribution ) * ( 1.0 - F );
}
void RE_IndirectDiffuse_Physical( const in vec3 irradiance, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in PhysicalMaterial material, inout ReflectedLight reflectedLight ) {
	vec3 singleScattering = vec3( 0.0 );
	vec3 multiScattering = vec3( 0.0 );
	#ifdef USE_IRIDESCENCE
		computeMultiscatteringIridescence( material.dfg, material.specularColor, material.specularF90, material.iridescence, material.iridescenceF0Dielectric, singleScattering, multiScattering );
	#else
		computeMultiscattering( material.dfg, material.specularColor, material.specularF90, singleScattering, multiScattering );
	#endif
	vec3 diffuse = irradiance * BRDF_Lambert( material.diffuseContribution ) * ( 1.0 - singleScattering - multiScattering );
	#ifdef USE_SHEEN
		float sheenAlbedo = IBLSheenBRDF( geometryNormal, geometryViewDir, material.sheenRoughness );
		sheenSpecularIndirect += irradiance * material.sheenColor * sheenAlbedo * RECIPROCAL_PI;
		float sheenEnergyComp = 1.0 - max3( material.sheenColor ) * sheenAlbedo;
		diffuse *= sheenEnergyComp;
	#endif
	reflectedLight.indirectDiffuse += diffuse;
}
void RE_IndirectSpecular_Physical( const in vec3 radiance, const in vec3 irradiance, const in vec3 clearcoatRadiance, const in vec3 geometryPosition, const in vec3 geometryNormal, const in vec3 geometryViewDir, const in vec3 geometryClearcoatNormal, const in PhysicalMaterial material, inout ReflectedLight reflectedLight) {
	#ifdef USE_CLEARCOAT
		clearcoatSpecularIndirect += clearcoatRadiance * EnvironmentBRDF( geometryClearcoatNormal, geometryViewDir, material.clearcoatF0, material.clearcoatF90, material.clearcoatRoughness );
	#endif
	#ifdef USE_SHEEN
		sheenSpecularIndirect += irradiance * material.sheenColor * IBLSheenBRDF( geometryNormal, geometryViewDir, material.sheenRoughness ) * RECIPROCAL_PI;
 	#endif
	vec3 singleScatteringDielectric = vec3( 0.0 );
	vec3 multiScatteringDielectric = vec3( 0.0 );
	vec3 singleScatteringMetallic = vec3( 0.0 );
	vec3 multiScatteringMetallic = vec3( 0.0 );
	#ifdef USE_IRIDESCENCE
		computeMultiscatteringIridescence( material.dfg, material.specularColor, material.specularF90, material.iridescence, material.iridescenceF0Dielectric, singleScatteringDielectric, multiScatteringDielectric );
		computeMultiscatteringIridescence( material.dfg, material.diffuseColor, material.specularF90, material.iridescence, material.iridescenceF0Metallic, singleScatteringMetallic, multiScatteringMetallic );
	#else
		computeMultiscattering( material.dfg, material.specularColor, material.specularF90, singleScatteringDielectric, multiScatteringDielectric );
		computeMultiscattering( material.dfg, material.diffuseColor, material.specularF90, singleScatteringMetallic, multiScatteringMetallic );
	#endif
	vec3 singleScattering = mix( singleScatteringDielectric, singleScatteringMetallic, material.metalness );
	vec3 multiScattering = mix( multiScatteringDielectric, multiScatteringMetallic, material.metalness );
	vec3 totalScatteringDielectric = singleScatteringDielectric + multiScatteringDielectric;
	vec3 diffuse = material.diffuseContribution * ( 1.0 - totalScatteringDielectric );
	vec3 cosineWeightedIrradiance = irradiance * RECIPROCAL_PI;
	vec3 indirectSpecular = radiance * singleScattering;
	indirectSpecular += multiScattering * cosineWeightedIrradiance;
	vec3 indirectDiffuse = diffuse * cosineWeightedIrradiance;
	#ifdef USE_SHEEN
		float sheenAlbedo = IBLSheenBRDF( geometryNormal, geometryViewDir, material.sheenRoughness );
		float sheenEnergyComp = 1.0 - max3( material.sheenColor ) * sheenAlbedo;
		indirectSpecular *= sheenEnergyComp;
		indirectDiffuse *= sheenEnergyComp;
	#endif
	reflectedLight.indirectSpecular += indirectSpecular;
	reflectedLight.indirectDiffuse += indirectDiffuse;
}
#define RE_Direct				RE_Direct_Physical
#define RE_Direct_RectArea		RE_Direct_RectArea_Physical
#define RE_IndirectDiffuse		RE_IndirectDiffuse_Physical
#define RE_IndirectSpecular		RE_IndirectSpecular_Physical
float computeSpecularOcclusion( const in float dotNV, const in float ambientOcclusion, const in float roughness ) {
	return saturate( pow( dotNV + ambientOcclusion, exp2( - 16.0 * roughness - 1.0 ) ) - 1.0 + ambientOcclusion );
}`,Cp=`
vec3 geometryPosition = - vViewPosition;
vec3 geometryNormal = normal;
vec3 geometryViewDir = ( isOrthographic ) ? vec3( 0, 0, 1 ) : normalize( vViewPosition );
vec3 geometryClearcoatNormal = vec3( 0.0 );
#ifdef USE_CLEARCOAT
	geometryClearcoatNormal = clearcoatNormal;
#endif
#ifdef USE_IRIDESCENCE
	float dotNVi = saturate( dot( normal, geometryViewDir ) );
	if ( material.iridescenceThickness == 0.0 ) {
		material.iridescence = 0.0;
	} else {
		material.iridescence = saturate( material.iridescence );
	}
	if ( material.iridescence > 0.0 ) {
		vec3 iridescenceFresnelDielectric = evalIridescence( 1.0, material.iridescenceIOR, dotNVi, material.iridescenceThickness, material.specularColor );
		vec3 iridescenceFresnelMetallic = evalIridescence( 1.0, material.iridescenceIOR, dotNVi, material.iridescenceThickness, material.diffuseColor );
		material.iridescenceFresnel = mix( iridescenceFresnelDielectric, iridescenceFresnelMetallic, material.metalness );
		material.iridescenceF0Dielectric = Schlick_to_F0( iridescenceFresnelDielectric, 1.0, dotNVi );
		material.iridescenceF0Metallic = Schlick_to_F0( iridescenceFresnelMetallic, 1.0, dotNVi );
	}
#endif
#ifdef STANDARD
	float dotNVms = saturate( dot( geometryNormal, geometryViewDir ) );
	material.dfg = texture2D( dfgLUT, vec2( material.roughness, dotNVms ) ).rg;
	#if ( NUM_SUN_LIGHTS > 0 || NUM_DIR_LIGHTS > 0 || NUM_POINT_LIGHTS > 0 || NUM_SPOT_LIGHTS > 0 )
		float EssMs = material.dfg.x + material.dfg.y;
		material.multiScatteringCompensation = 1.0 + material.specularColorBlended * ( 1.0 / EssMs - 1.0 );
	#endif
#endif
IncidentLight directLight;
#if ( NUM_POINT_LIGHTS > 0 ) && defined( RE_Direct )
	PointLight pointLight;
	#if defined( USE_SHADOWMAP ) && NUM_POINT_LIGHT_SHADOWS > 0
	PointLightShadow pointLightShadow;
	#endif
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_POINT_LIGHTS; i ++ ) {
		pointLight = pointLights[ i ];
		getPointLightInfo( pointLight, geometryPosition, directLight );
		#if defined( USE_SHADOWMAP ) && ( UNROLLED_LOOP_INDEX < NUM_POINT_LIGHT_SHADOWS ) && ( defined( SHADOWMAP_TYPE_PCF ) || defined( SHADOWMAP_TYPE_BASIC ) )
		pointLightShadow = pointLightShadows[ i ];
		directLight.color *= ( directLight.visible && receiveShadow ) ? getPointShadow( pointShadowMap[ i ], pointLightShadow.shadowMapSize, pointLightShadow.shadowIntensity, pointLightShadow.shadowBias, pointLightShadow.shadowRadius, vPointShadowCoord[ i ], pointLightShadow.shadowCameraNear, pointLightShadow.shadowCameraFar ) : 1.0;
		#endif
		RE_Direct( directLight, geometryPosition, geometryNormal, geometryViewDir, geometryClearcoatNormal, material, reflectedLight );
	}
	#pragma unroll_loop_end
#endif
#if ( NUM_SPOT_LIGHTS > 0 ) && defined( RE_Direct )
	SpotLight spotLight;
	vec4 spotColor;
	vec3 spotLightCoord;
	bool inSpotLightMap;
	#if defined( USE_SHADOWMAP ) && NUM_SPOT_LIGHT_SHADOWS > 0
	SpotLightShadow spotLightShadow;
	#endif
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_SPOT_LIGHTS; i ++ ) {
		spotLight = spotLights[ i ];
		getSpotLightInfo( spotLight, geometryPosition, directLight );
		#if ( UNROLLED_LOOP_INDEX < NUM_SPOT_LIGHT_SHADOWS_WITH_MAPS )
		#define SPOT_LIGHT_MAP_INDEX UNROLLED_LOOP_INDEX
		#elif ( UNROLLED_LOOP_INDEX < NUM_SPOT_LIGHT_SHADOWS )
		#define SPOT_LIGHT_MAP_INDEX NUM_SPOT_LIGHT_MAPS
		#else
		#define SPOT_LIGHT_MAP_INDEX ( UNROLLED_LOOP_INDEX - NUM_SPOT_LIGHT_SHADOWS + NUM_SPOT_LIGHT_SHADOWS_WITH_MAPS )
		#endif
		#if ( SPOT_LIGHT_MAP_INDEX < NUM_SPOT_LIGHT_MAPS )
			spotLightCoord = vSpotLightCoord[ i ].xyz / vSpotLightCoord[ i ].w;
			inSpotLightMap = all( lessThan( abs( spotLightCoord * 2. - 1. ), vec3( 1.0 ) ) );
			spotColor = texture2D( spotLightMap[ SPOT_LIGHT_MAP_INDEX ], spotLightCoord.xy );
			directLight.color = inSpotLightMap ? directLight.color * spotColor.rgb : directLight.color;
		#endif
		#undef SPOT_LIGHT_MAP_INDEX
		#if defined( USE_SHADOWMAP ) && ( UNROLLED_LOOP_INDEX < NUM_SPOT_LIGHT_SHADOWS )
		spotLightShadow = spotLightShadows[ i ];
		directLight.color *= ( directLight.visible && receiveShadow ) ? getShadow( spotShadowMap[ i ], spotLightShadow.shadowMapSize, spotLightShadow.shadowIntensity, spotLightShadow.shadowBias, spotLightShadow.shadowRadius, vSpotLightCoord[ i ] ) : 1.0;
		#endif
		RE_Direct( directLight, geometryPosition, geometryNormal, geometryViewDir, geometryClearcoatNormal, material, reflectedLight );
	}
	#pragma unroll_loop_end
#endif
#if ( NUM_SUN_LIGHTS > 0 ) && defined( RE_Direct )
	SunLight sunLight;
	#if defined( USE_SHADOWMAP ) && NUM_SUN_LIGHT_SHADOWS > 0
	SunLightShadow sunLightShadow;
	#endif
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_SUN_LIGHTS; i ++ ) {
		sunLight = sunLights[ i ];
		getSunLightInfo( sunLight, directLight );
		#if defined( USE_SHADOWMAP ) && ( UNROLLED_LOOP_INDEX < NUM_SUN_LIGHT_SHADOWS )
		sunLightShadow = sunLightShadows[ i ];
		directLight.color *= ( directLight.visible && receiveShadow ) ? getSunShadow( sunShadowMap[ i ], sunLightShadow, UNROLLED_LOOP_INDEX ) : 1.0;
		#endif
		RE_Direct( directLight, geometryPosition, geometryNormal, geometryViewDir, geometryClearcoatNormal, material, reflectedLight );
	}
	#pragma unroll_loop_end
#endif
#if ( NUM_DIR_LIGHTS > 0 ) && defined( RE_Direct )
	DirectionalLight directionalLight;
	#if defined( USE_SHADOWMAP ) && NUM_DIR_LIGHT_SHADOWS > 0
	DirectionalLightShadow directionalLightShadow;
	#endif
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_DIR_LIGHTS; i ++ ) {
		directionalLight = directionalLights[ i ];
		getDirectionalLightInfo( directionalLight, directLight );
		#if defined( USE_SHADOWMAP ) && ( UNROLLED_LOOP_INDEX < NUM_DIR_LIGHT_SHADOWS )
		directionalLightShadow = directionalLightShadows[ i ];
		directLight.color *= ( directLight.visible && receiveShadow ) ? getShadow( directionalShadowMap[ i ], directionalLightShadow.shadowMapSize, directionalLightShadow.shadowIntensity, directionalLightShadow.shadowBias, directionalLightShadow.shadowRadius, vDirectionalShadowCoord[ i ] ) : 1.0;
		#endif
		RE_Direct( directLight, geometryPosition, geometryNormal, geometryViewDir, geometryClearcoatNormal, material, reflectedLight );
	}
	#pragma unroll_loop_end
#endif
#if ( NUM_RECT_AREA_LIGHTS > 0 ) && defined( RE_Direct_RectArea )
	RectAreaLight rectAreaLight;
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_RECT_AREA_LIGHTS; i ++ ) {
		rectAreaLight = rectAreaLights[ i ];
		RE_Direct_RectArea( rectAreaLight, geometryPosition, geometryNormal, geometryViewDir, geometryClearcoatNormal, material, reflectedLight );
	}
	#pragma unroll_loop_end
#endif
#if defined( RE_IndirectDiffuse )
	vec3 iblIrradiance = vec3( 0.0 );
	vec3 irradiance = getAmbientLightIrradiance( ambientLightColor );
	#if defined( USE_LIGHT_PROBES )
		irradiance += getLightProbeIrradiance( lightProbe, geometryNormal );
	#endif
	#if ( NUM_HEMI_LIGHTS > 0 )
		#pragma unroll_loop_start
		for ( int i = 0; i < NUM_HEMI_LIGHTS; i ++ ) {
			irradiance += getHemisphereLightIrradiance( hemisphereLights[ i ], geometryNormal );
		}
		#pragma unroll_loop_end
	#endif
	#ifdef USE_LIGHT_PROBES_GRID
		vec3 probeWorldPos = ( ( vec4( geometryPosition, 1.0 ) - viewMatrix[ 3 ] ) * viewMatrix ).xyz;
		vec3 probeWorldNormal = transformNormalByInverseViewMatrix( geometryNormal, viewMatrix );
		irradiance += getLightProbeGridIrradiance( probeWorldPos, probeWorldNormal );
	#endif
#endif
#if defined( RE_IndirectSpecular )
	vec3 radiance = vec3( 0.0 );
	vec3 clearcoatRadiance = vec3( 0.0 );
#endif`,Rp=`#if defined( RE_IndirectDiffuse )
	#ifdef USE_LIGHTMAP
		vec4 lightMapTexel = texture2D( lightMap, vLightMapUv );
		vec3 lightMapIrradiance = lightMapTexel.rgb * lightMapIntensity;
		irradiance += lightMapIrradiance;
	#endif
	#if defined( USE_ENVMAP ) && defined( ENVMAP_TYPE_CUBE_UV )
		#if defined( STANDARD ) || defined( LAMBERT ) || defined( PHONG )
			iblIrradiance += getIBLIrradiance( geometryNormal );
		#endif
	#endif
#endif
#if defined( USE_ENVMAP ) && defined( RE_IndirectSpecular )
	#ifdef USE_ANISOTROPY
		vec3 iblRadiance = getIBLAnisotropyRadiance( geometryViewDir, geometryNormal, material.roughness, material.anisotropyB, material.anisotropy );
	#else
		vec3 iblRadiance = getIBLRadiance( geometryViewDir, geometryNormal, material.roughness );
	#endif
	#ifdef USE_RETROREFLECTION
		#ifdef USE_ANISOTROPY
			vec3 retroIBLRadiance = getIBLAnisotropyRetroRadiance( geometryViewDir, geometryNormal, material.roughness, material.anisotropyB, material.anisotropy );
		#else
			vec3 retroIBLRadiance = getIBLRetroRadiance( geometryViewDir, geometryNormal, material.roughness );
		#endif
		iblRadiance = mix( iblRadiance, retroIBLRadiance, saturate( material.retroreflectivity ) );
	#endif
	radiance += iblRadiance;
	#ifdef USE_CLEARCOAT
		clearcoatRadiance += getIBLRadiance( geometryViewDir, geometryClearcoatNormal, material.clearcoatRoughness );
	#endif
#endif`,Pp=`#if defined( RE_IndirectDiffuse )
	#if defined( LAMBERT ) || defined( PHONG )
		irradiance += iblIrradiance;
	#endif
	RE_IndirectDiffuse( irradiance, geometryPosition, geometryNormal, geometryViewDir, geometryClearcoatNormal, material, reflectedLight );
#endif
#if defined( RE_IndirectSpecular )
	RE_IndirectSpecular( radiance, iblIrradiance, clearcoatRadiance, geometryPosition, geometryNormal, geometryViewDir, geometryClearcoatNormal, material, reflectedLight );
#endif`,Dp=`#ifdef USE_LIGHT_PROBES_GRID
uniform highp sampler3D probesSH;
uniform vec3 probesMin;
uniform vec3 probesMax;
uniform vec3 probesResolution;
vec3 getLightProbeGridIrradiance( vec3 worldPos, vec3 worldNormal ) {
	vec3 res = probesResolution;
	vec3 gridRange = probesMax - probesMin;
	vec3 resMinusOne = res - 1.0;
	vec3 probeSpacing = gridRange / resMinusOne;
	vec3 samplePos = worldPos + worldNormal * probeSpacing * 0.5;
	vec3 uvw = clamp( ( samplePos - probesMin ) / gridRange, 0.0, 1.0 );
	uvw = uvw * resMinusOne / res + 0.5 / res;
	float nz          = res.z;
	float paddedSlices = nz + 2.0;
	float atlasDepth  = 7.0 * paddedSlices;
	float uvZBase     = uvw.z * nz + 1.0;
	vec4 s0 = texture( probesSH, vec3( uvw.xy, ( uvZBase                       ) / atlasDepth ) );
	vec4 s1 = texture( probesSH, vec3( uvw.xy, ( uvZBase +       paddedSlices   ) / atlasDepth ) );
	vec4 s2 = texture( probesSH, vec3( uvw.xy, ( uvZBase + 2.0 * paddedSlices   ) / atlasDepth ) );
	vec4 s3 = texture( probesSH, vec3( uvw.xy, ( uvZBase + 3.0 * paddedSlices   ) / atlasDepth ) );
	vec4 s4 = texture( probesSH, vec3( uvw.xy, ( uvZBase + 4.0 * paddedSlices   ) / atlasDepth ) );
	vec4 s5 = texture( probesSH, vec3( uvw.xy, ( uvZBase + 5.0 * paddedSlices   ) / atlasDepth ) );
	vec4 s6 = texture( probesSH, vec3( uvw.xy, ( uvZBase + 6.0 * paddedSlices   ) / atlasDepth ) );
	vec3 c0 = s0.xyz;
	vec3 c1 = vec3( s0.w, s1.xy );
	vec3 c2 = vec3( s1.zw, s2.x );
	vec3 c3 = s2.yzw;
	vec3 c4 = s3.xyz;
	vec3 c5 = vec3( s3.w, s4.xy );
	vec3 c6 = vec3( s4.zw, s5.x );
	vec3 c7 = s5.yzw;
	vec3 c8 = s6.xyz;
	float x = worldNormal.x, y = worldNormal.y, z = worldNormal.z;
	vec3 result = c0 * 0.886227;
	result += c1 * 2.0 * 0.511664 * y;
	result += c2 * 2.0 * 0.511664 * z;
	result += c3 * 2.0 * 0.511664 * x;
	result += c4 * 2.0 * 0.429043 * x * y;
	result += c5 * 2.0 * 0.429043 * y * z;
	result += c6 * ( 0.743125 * z * z - 0.247708 );
	result += c7 * 2.0 * 0.429043 * x * z;
	result += c8 * 0.429043 * ( x * x - y * y );
	return max( result, vec3( 0.0 ) );
}
#endif`,Ip=`#if defined( USE_LOGARITHMIC_DEPTH_BUFFER )
	gl_FragDepth = vIsPerspective == 0.0 ? gl_FragCoord.z : log2( vFragDepth ) * logDepthBufFC * 0.5;
#endif`,Lp=`#if defined( USE_LOGARITHMIC_DEPTH_BUFFER )
	uniform float logDepthBufFC;
	varying float vFragDepth;
	varying float vIsPerspective;
#endif`,Np=`#ifdef USE_LOGARITHMIC_DEPTH_BUFFER
	varying float vFragDepth;
	varying float vIsPerspective;
#endif`,Up=`#ifdef USE_LOGARITHMIC_DEPTH_BUFFER
	vFragDepth = 1.0 + gl_Position.w;
	vIsPerspective = float( isPerspectiveMatrix( projectionMatrix ) );
#endif`,Bp=`#ifdef USE_MAP
	vec4 sampledDiffuseColor = texture2D( map, vMapUv );
	#ifdef DECODE_VIDEO_TEXTURE
		sampledDiffuseColor = sRGBTransferEOTF( sampledDiffuseColor );
	#endif
	diffuseColor *= sampledDiffuseColor;
#endif`,Fp=`#ifdef USE_MAP
	uniform sampler2D map;
#endif`,Op=`#if defined( USE_MAP ) || defined( USE_ALPHAMAP )
	#if defined( USE_POINTS_UV )
		vec2 uv = vUv;
	#else
		vec2 uv = ( uvTransform * vec3( gl_PointCoord.x, 1.0 - gl_PointCoord.y, 1 ) ).xy;
	#endif
#endif
#ifdef USE_MAP
	diffuseColor *= texture2D( map, uv );
#endif
#ifdef USE_ALPHAMAP
	diffuseColor.a *= texture2D( alphaMap, uv ).g;
#endif`,Hp=`#if defined( USE_POINTS_UV )
	varying vec2 vUv;
#else
	#if defined( USE_MAP ) || defined( USE_ALPHAMAP )
		uniform mat3 uvTransform;
	#endif
#endif
#ifdef USE_MAP
	uniform sampler2D map;
#endif
#ifdef USE_ALPHAMAP
	uniform sampler2D alphaMap;
#endif`,zp=`float metalnessFactor = metalness;
#ifdef USE_METALNESSMAP
	vec4 texelMetalness = texture2D( metalnessMap, vMetalnessMapUv );
	metalnessFactor *= texelMetalness.b;
#endif`,Gp=`#ifdef USE_METALNESSMAP
	uniform sampler2D metalnessMap;
#endif`,Vp=`#ifdef USE_INSTANCING_MORPH
	float morphTargetInfluences[ MORPHTARGETS_COUNT ];
	float morphTargetBaseInfluence = texelFetch( morphTexture, ivec2( 0, gl_InstanceID ), 0 ).r;
	for ( int i = 0; i < MORPHTARGETS_COUNT; i ++ ) {
		morphTargetInfluences[i] =  texelFetch( morphTexture, ivec2( i + 1, gl_InstanceID ), 0 ).r;
	}
#endif`,kp=`#if defined( USE_MORPHCOLORS )
	vColor *= morphTargetBaseInfluence;
	for ( int i = 0; i < MORPHTARGETS_COUNT; i ++ ) {
		#if defined( USE_COLOR_ALPHA )
			if ( morphTargetInfluences[ i ] != 0.0 ) vColor += getMorph( gl_VertexID, i, 2 ) * morphTargetInfluences[ i ];
		#elif defined( USE_COLOR )
			if ( morphTargetInfluences[ i ] != 0.0 ) vColor += getMorph( gl_VertexID, i, 2 ).rgb * morphTargetInfluences[ i ];
		#endif
	}
#endif`,Wp=`#ifdef USE_MORPHNORMALS
	objectNormal *= morphTargetBaseInfluence;
	for ( int i = 0; i < MORPHTARGETS_COUNT; i ++ ) {
		if ( morphTargetInfluences[ i ] != 0.0 ) objectNormal += getMorph( gl_VertexID, i, 1 ).xyz * morphTargetInfluences[ i ];
	}
#endif`,Qp=`#ifdef USE_MORPHTARGETS
	#ifndef USE_INSTANCING_MORPH
		uniform float morphTargetBaseInfluence;
		uniform float morphTargetInfluences[ MORPHTARGETS_COUNT ];
	#endif
	uniform sampler2DArray morphTargetsTexture;
	uniform ivec2 morphTargetsTextureSize;
	vec4 getMorph( const in int vertexIndex, const in int morphTargetIndex, const in int offset ) {
		int texelIndex = vertexIndex * MORPHTARGETS_TEXTURE_STRIDE + offset;
		int y = texelIndex / morphTargetsTextureSize.x;
		int x = texelIndex - y * morphTargetsTextureSize.x;
		ivec3 morphUV = ivec3( x, y, morphTargetIndex );
		return texelFetch( morphTargetsTexture, morphUV, 0 );
	}
#endif`,Xp=`#ifdef USE_MORPHTARGETS
	transformed *= morphTargetBaseInfluence;
	for ( int i = 0; i < MORPHTARGETS_COUNT; i ++ ) {
		if ( morphTargetInfluences[ i ] != 0.0 ) transformed += getMorph( gl_VertexID, i, 0 ).xyz * morphTargetInfluences[ i ];
	}
#endif`,jp=`float faceDirection = gl_FrontFacing ? 1.0 : - 1.0;
#ifdef FLAT_SHADED
	vec3 fdx = dFdx( vViewPosition );
	vec3 fdy = dFdy( vViewPosition );
	vec3 normal = normalize( cross( fdx, fdy ) );
#else
	vec3 normal = normalize( vNormal );
	#ifdef DOUBLE_SIDED
		normal *= faceDirection;
	#endif
#endif
#if defined( USE_NORMALMAP_TANGENTSPACE ) || defined( USE_CLEARCOAT_NORMALMAP ) || defined( USE_ANISOTROPY )
	#ifdef USE_TANGENT
		mat3 tbn = mat3( normalize( vTangent ), normalize( vBitangent ), normal );
	#else
		mat3 tbn = getTangentFrame( - vViewPosition, normal,
		#if defined( USE_NORMALMAP )
			vNormalMapUv
		#elif defined( USE_CLEARCOAT_NORMALMAP )
			vClearcoatNormalMapUv
		#else
			vUv
		#endif
		);
	#endif
	#ifdef DOUBLE_SIDED
		tbn[0] *= faceDirection;
		tbn[1] *= faceDirection;
	#endif
#endif
#ifdef USE_CLEARCOAT_NORMALMAP
	#ifdef USE_TANGENT
		mat3 tbn2 = mat3( normalize( vTangent ), normalize( vBitangent ), normal );
	#else
		mat3 tbn2 = getTangentFrame( - vViewPosition, normal, vClearcoatNormalMapUv );
	#endif
	#ifdef DOUBLE_SIDED
		tbn2[0] *= faceDirection;
		tbn2[1] *= faceDirection;
	#endif
#endif
vec3 nonPerturbedNormal = normal;`,Yp=`#ifdef USE_NORMALMAP_OBJECTSPACE
	normal = texture2D( normalMap, vNormalMapUv ).xyz * 2.0 - 1.0;
	#ifdef FLIP_SIDED
		normal = - normal;
	#endif
	#ifdef DOUBLE_SIDED
		normal = normal * faceDirection;
	#endif
	normal = normalize( normalMatrix * normal );
#elif defined( USE_NORMALMAP_TANGENTSPACE )
	vec3 mapN = texture2D( normalMap, vNormalMapUv ).xyz * 2.0 - 1.0;
	#if defined( USE_PACKED_NORMALMAP )
		mapN = vec3( mapN.xy, sqrt( saturate( 1.0 - dot( mapN.xy, mapN.xy ) ) ) );
	#endif
	mapN.xy *= normalScale;
	normal = normalize( tbn * mapN );
#elif defined( USE_BUMPMAP )
	normal = perturbNormalArb( - vViewPosition, normal, dHdxy_fwd(), faceDirection );
#endif`,Kp=`#ifndef FLAT_SHADED
	varying vec3 vNormal;
	#ifdef USE_TANGENT
		varying vec3 vTangent;
		varying vec3 vBitangent;
	#endif
#endif`,Jp=`#ifndef FLAT_SHADED
	varying vec3 vNormal;
	#ifdef USE_TANGENT
		varying vec3 vTangent;
		varying vec3 vBitangent;
	#endif
#endif`,qp=`#ifndef FLAT_SHADED
	vNormal = normalize( transformedNormal );
	#ifdef USE_TANGENT
		vTangent = normalize( transformedTangent );
		vBitangent = normalize( cross( vNormal, vTangent ) * tangent.w );
		#ifdef FLIP_SIDED
			vBitangent = - vBitangent;
		#endif
	#endif
#endif`,Zp=`#ifdef USE_NORMALMAP
	uniform sampler2D normalMap;
	uniform vec2 normalScale;
#endif
#ifdef USE_NORMALMAP_OBJECTSPACE
	uniform mat3 normalMatrix;
#endif
#if ! defined ( USE_TANGENT ) && ( defined ( USE_NORMALMAP_TANGENTSPACE ) || defined ( USE_CLEARCOAT_NORMALMAP ) || defined( USE_ANISOTROPY ) )
	mat3 getTangentFrame( vec3 eye_pos, vec3 surf_norm, vec2 uv ) {
		vec3 q0 = dFdx( eye_pos.xyz );
		vec3 q1 = dFdy( eye_pos.xyz );
		vec2 st0 = dFdx( uv.st );
		vec2 st1 = dFdy( uv.st );
		vec3 N = surf_norm;
		vec3 q1perp = cross( q1, N );
		vec3 q0perp = cross( N, q0 );
		vec3 T = q1perp * st0.x + q0perp * st1.x;
		vec3 B = q1perp * st0.y + q0perp * st1.y;
		float det = max( dot( T, T ), dot( B, B ) );
		float scale = ( det == 0.0 ) ? 0.0 : inversesqrt( det );
		return mat3( T * scale, B * scale, N );
	}
#endif`,$p=`#ifdef USE_CLEARCOAT
	vec3 clearcoatNormal = nonPerturbedNormal;
#endif`,eA=`#ifdef USE_CLEARCOAT_NORMALMAP
	vec3 clearcoatMapN = texture2D( clearcoatNormalMap, vClearcoatNormalMapUv ).xyz * 2.0 - 1.0;
	clearcoatMapN.xy *= clearcoatNormalScale;
	clearcoatNormal = normalize( tbn2 * clearcoatMapN );
#endif`,tA=`#ifdef USE_CLEARCOATMAP
	uniform sampler2D clearcoatMap;
#endif
#ifdef USE_CLEARCOAT_NORMALMAP
	uniform sampler2D clearcoatNormalMap;
	uniform vec2 clearcoatNormalScale;
#endif
#ifdef USE_CLEARCOAT_ROUGHNESSMAP
	uniform sampler2D clearcoatRoughnessMap;
#endif`,iA=`#ifdef USE_IRIDESCENCEMAP
	uniform sampler2D iridescenceMap;
#endif
#ifdef USE_IRIDESCENCE_THICKNESSMAP
	uniform sampler2D iridescenceThicknessMap;
#endif`,rA=`#ifdef OPAQUE
diffuseColor.a = 1.0;
#endif
#ifdef USE_TRANSMISSION
diffuseColor.a *= material.transmissionAlpha;
#endif
gl_FragColor = vec4( outgoingLight, diffuseColor.a );`,aA=`vec3 packNormalToRGB( const in vec3 normal ) {
	return normalize( normal ) * 0.5 + 0.5;
}
vec3 unpackRGBToNormal( const in vec3 rgb ) {
	return 2.0 * rgb.xyz - 1.0;
}
const float PackUpscale = 256. / 255.;const float UnpackDownscale = 255. / 256.;const float ShiftRight8 = 1. / 256.;
const float Inv255 = 1. / 255.;
const vec4 PackFactors = vec4( 1.0, 256.0, 256.0 * 256.0, 256.0 * 256.0 * 256.0 );
const vec2 UnpackFactors2 = vec2( UnpackDownscale, 1.0 / PackFactors.g );
const vec3 UnpackFactors3 = vec3( UnpackDownscale / PackFactors.rg, 1.0 / PackFactors.b );
const vec4 UnpackFactors4 = vec4( UnpackDownscale / PackFactors.rgb, 1.0 / PackFactors.a );
vec4 packDepthToRGBA( const in float v ) {
	if( v <= 0.0 )
		return vec4( 0., 0., 0., 0. );
	if( v >= 1.0 )
		return vec4( 1., 1., 1., 1. );
	float vuf;
	float af = modf( v * PackFactors.a, vuf );
	float bf = modf( vuf * ShiftRight8, vuf );
	float gf = modf( vuf * ShiftRight8, vuf );
	return vec4( vuf * Inv255, gf * PackUpscale, bf * PackUpscale, af );
}
vec3 packDepthToRGB( const in float v ) {
	if( v <= 0.0 )
		return vec3( 0., 0., 0. );
	if( v >= 1.0 )
		return vec3( 1., 1., 1. );
	float vuf;
	float bf = modf( v * PackFactors.b, vuf );
	float gf = modf( vuf * ShiftRight8, vuf );
	return vec3( vuf * Inv255, gf * PackUpscale, bf );
}
vec2 packDepthToRG( const in float v ) {
	if( v <= 0.0 )
		return vec2( 0., 0. );
	if( v >= 1.0 )
		return vec2( 1., 1. );
	float vuf;
	float gf = modf( v * 256., vuf );
	return vec2( vuf * Inv255, gf );
}
float unpackRGBAToDepth( const in vec4 v ) {
	return dot( v, UnpackFactors4 );
}
float unpackRGBToDepth( const in vec3 v ) {
	return dot( v, UnpackFactors3 );
}
float unpackRGToDepth( const in vec2 v ) {
	return v.r * UnpackFactors2.r + v.g * UnpackFactors2.g;
}
vec4 pack2HalfToRGBA( const in vec2 v ) {
	vec4 r = vec4( v.x, fract( v.x * 255.0 ), v.y, fract( v.y * 255.0 ) );
	return vec4( r.x - r.y / 255.0, r.y, r.z - r.w / 255.0, r.w );
}
vec2 unpackRGBATo2Half( const in vec4 v ) {
	return vec2( v.x + ( v.y / 255.0 ), v.z + ( v.w / 255.0 ) );
}
float viewZToOrthographicDepth( const in float viewZ, const in float near, const in float far ) {
	return ( viewZ + near ) / ( near - far );
}
float orthographicDepthToViewZ( const in float depth, const in float near, const in float far ) {
	#ifdef USE_REVERSED_DEPTH_BUFFER
	
		return depth * ( far - near ) - far;
	#else
		return depth * ( near - far ) - near;
	#endif
}
float viewZToPerspectiveDepth( const in float viewZ, const in float near, const in float far ) {
	return ( ( near + viewZ ) * far ) / ( ( far - near ) * viewZ );
}
float perspectiveDepthToViewZ( const in float depth, const in float near, const in float far ) {
	
	#ifdef USE_REVERSED_DEPTH_BUFFER
		return ( near * far ) / ( ( near - far ) * depth - near );
	#else
		return ( near * far ) / ( ( far - near ) * depth - far );
	#endif
}`,nA=`#ifdef PREMULTIPLIED_ALPHA
	gl_FragColor.rgb *= gl_FragColor.a;
#endif`,sA=`vec4 mvPosition = vec4( transformed, 1.0 );
#ifdef USE_BATCHING
	mvPosition = batchingMatrix * mvPosition;
#endif
#ifdef USE_INSTANCING
	mvPosition = instanceMatrix * mvPosition;
#endif
mvPosition = modelViewMatrix * mvPosition;
gl_Position = projectionMatrix * mvPosition;`,oA=`#ifdef DITHERING
	gl_FragColor.rgb = dithering( gl_FragColor.rgb );
#endif`,lA=`#ifdef DITHERING
	vec3 dithering( vec3 color ) {
		float grid_position = rand( gl_FragCoord.xy );
		vec3 dither_shift_RGB = vec3( 0.25 / 255.0, -0.25 / 255.0, 0.25 / 255.0 );
		dither_shift_RGB = mix( 2.0 * dither_shift_RGB, -2.0 * dither_shift_RGB, grid_position );
		return color + dither_shift_RGB;
	}
#endif`,hA=`float roughnessFactor = roughness;
#ifdef USE_ROUGHNESSMAP
	vec4 texelRoughness = texture2D( roughnessMap, vRoughnessMapUv );
	roughnessFactor *= texelRoughness.g;
#endif`,cA=`#ifdef USE_ROUGHNESSMAP
	uniform sampler2D roughnessMap;
#endif`,uA=`#if NUM_SPOT_LIGHT_COORDS > 0
	varying vec4 vSpotLightCoord[ NUM_SPOT_LIGHT_COORDS ];
#endif
#if NUM_SPOT_LIGHT_MAPS > 0
	uniform sampler2D spotLightMap[ NUM_SPOT_LIGHT_MAPS ];
#endif
#ifdef USE_SHADOWMAP
	#if NUM_SUN_LIGHT_SHADOWS > 0
		#define SUN_LIGHT_CASCADES 2
		#if defined( SHADOWMAP_TYPE_PCF )
			uniform sampler2DShadow sunShadowMap[ NUM_SUN_LIGHT_SHADOWS ];
		#else
			uniform sampler2D sunShadowMap[ NUM_SUN_LIGHT_SHADOWS ];
		#endif
		uniform mat4 sunShadowMatrix[ NUM_SUN_LIGHT_SHADOWS * SUN_LIGHT_CASCADES ];
		uniform vec4 sunShadowCascade[ NUM_SUN_LIGHT_SHADOWS * SUN_LIGHT_CASCADES ];
		varying vec4 vSunShadowWorldPosition;
		varying vec3 vSunShadowWorldNormal;
		struct SunLightShadow {
			float shadowIntensity;
			float shadowBias;
			float shadowNormalBias;
			float shadowRadius;
			vec2 shadowMapSize;
		};
		uniform SunLightShadow sunLightShadows[ NUM_SUN_LIGHT_SHADOWS ];
	#endif
	#if NUM_DIR_LIGHT_SHADOWS > 0
		#if defined( SHADOWMAP_TYPE_PCF )
			uniform sampler2DShadow directionalShadowMap[ NUM_DIR_LIGHT_SHADOWS ];
		#else
			uniform sampler2D directionalShadowMap[ NUM_DIR_LIGHT_SHADOWS ];
		#endif
		varying vec4 vDirectionalShadowCoord[ NUM_DIR_LIGHT_SHADOWS ];
		struct DirectionalLightShadow {
			float shadowIntensity;
			float shadowBias;
			float shadowNormalBias;
			float shadowRadius;
			vec2 shadowMapSize;
		};
		uniform DirectionalLightShadow directionalLightShadows[ NUM_DIR_LIGHT_SHADOWS ];
	#endif
	#if NUM_SPOT_LIGHT_SHADOWS > 0
		#if defined( SHADOWMAP_TYPE_PCF )
			uniform sampler2DShadow spotShadowMap[ NUM_SPOT_LIGHT_SHADOWS ];
		#else
			uniform sampler2D spotShadowMap[ NUM_SPOT_LIGHT_SHADOWS ];
		#endif
		struct SpotLightShadow {
			float shadowIntensity;
			float shadowBias;
			float shadowNormalBias;
			float shadowRadius;
			vec2 shadowMapSize;
		};
		uniform SpotLightShadow spotLightShadows[ NUM_SPOT_LIGHT_SHADOWS ];
	#endif
	#if NUM_POINT_LIGHT_SHADOWS > 0
		#if defined( SHADOWMAP_TYPE_PCF )
			uniform samplerCubeShadow pointShadowMap[ NUM_POINT_LIGHT_SHADOWS ];
		#elif defined( SHADOWMAP_TYPE_BASIC )
			uniform samplerCube pointShadowMap[ NUM_POINT_LIGHT_SHADOWS ];
		#endif
		varying vec4 vPointShadowCoord[ NUM_POINT_LIGHT_SHADOWS ];
		struct PointLightShadow {
			float shadowIntensity;
			float shadowBias;
			float shadowNormalBias;
			float shadowRadius;
			vec2 shadowMapSize;
			float shadowCameraNear;
			float shadowCameraFar;
		};
		uniform PointLightShadow pointLightShadows[ NUM_POINT_LIGHT_SHADOWS ];
	#endif
	#if defined( SHADOWMAP_TYPE_PCF )
		float interleavedGradientNoise( vec2 position ) {
			return fract( 52.9829189 * fract( dot( position, vec2( 0.06711056, 0.00583715 ) ) ) );
		}
		vec2 vogelDiskSample( int sampleIndex, int samplesCount, float phi ) {
			const float goldenAngle = 2.399963229728653;
			float r = sqrt( ( float( sampleIndex ) + 0.5 ) / float( samplesCount ) );
			float theta = float( sampleIndex ) * goldenAngle + phi;
			return vec2( cos( theta ), sin( theta ) ) * r;
		}
	#endif
	#if defined( SHADOWMAP_TYPE_PCF )
		float getShadow( sampler2DShadow shadowMap, vec2 shadowMapSize, float shadowIntensity, float shadowBias, float shadowRadius, vec4 shadowCoord ) {
			float shadow = 1.0;
			shadowCoord.xyz /= shadowCoord.w;
			shadowCoord.z += shadowBias;
			bool inFrustum = shadowCoord.x >= 0.0 && shadowCoord.x <= 1.0 && shadowCoord.y >= 0.0 && shadowCoord.y <= 1.0;
			bool frustumTest = inFrustum && shadowCoord.z <= 1.0;
			if ( frustumTest ) {
				vec2 texelSize = vec2( 1.0 ) / shadowMapSize;
				float radius = shadowRadius * texelSize.x;
				float phi = interleavedGradientNoise( gl_FragCoord.xy ) * PI2;
				shadow = (
					texture( shadowMap, vec3( shadowCoord.xy + vogelDiskSample( 0, 5, phi ) * radius, shadowCoord.z ) ) +
					texture( shadowMap, vec3( shadowCoord.xy + vogelDiskSample( 1, 5, phi ) * radius, shadowCoord.z ) ) +
					texture( shadowMap, vec3( shadowCoord.xy + vogelDiskSample( 2, 5, phi ) * radius, shadowCoord.z ) ) +
					texture( shadowMap, vec3( shadowCoord.xy + vogelDiskSample( 3, 5, phi ) * radius, shadowCoord.z ) ) +
					texture( shadowMap, vec3( shadowCoord.xy + vogelDiskSample( 4, 5, phi ) * radius, shadowCoord.z ) )
				) * 0.2;
			}
			return mix( 1.0, shadow, shadowIntensity );
		}
	#elif defined( SHADOWMAP_TYPE_VSM )
		float getShadow( sampler2D shadowMap, vec2 shadowMapSize, float shadowIntensity, float shadowBias, float shadowRadius, vec4 shadowCoord ) {
			float shadow = 1.0;
			shadowCoord.xyz /= shadowCoord.w;
			#ifdef USE_REVERSED_DEPTH_BUFFER
				shadowCoord.z -= shadowBias;
			#else
				shadowCoord.z += shadowBias;
			#endif
			bool inFrustum = shadowCoord.x >= 0.0 && shadowCoord.x <= 1.0 && shadowCoord.y >= 0.0 && shadowCoord.y <= 1.0;
			bool frustumTest = inFrustum && shadowCoord.z <= 1.0;
			if ( frustumTest ) {
				vec2 distribution = texture2D( shadowMap, shadowCoord.xy ).rg;
				float mean = distribution.x;
				float variance = distribution.y * distribution.y;
				#ifdef USE_REVERSED_DEPTH_BUFFER
					float hard_shadow = step( mean, shadowCoord.z );
				#else
					float hard_shadow = step( shadowCoord.z, mean );
				#endif
				
				if ( hard_shadow == 1.0 ) {
					shadow = 1.0;
				} else {
					variance = max( variance, 0.0000001 );
					float d = shadowCoord.z - mean;
					float p_max = variance / ( variance + d * d );
					p_max = clamp( ( p_max - 0.3 ) / 0.65, 0.0, 1.0 );
					shadow = max( hard_shadow, p_max );
				}
			}
			return mix( 1.0, shadow, shadowIntensity );
		}
	#else
		float getShadow( sampler2D shadowMap, vec2 shadowMapSize, float shadowIntensity, float shadowBias, float shadowRadius, vec4 shadowCoord ) {
			float shadow = 1.0;
			shadowCoord.xyz /= shadowCoord.w;
			#ifdef USE_REVERSED_DEPTH_BUFFER
				shadowCoord.z -= shadowBias;
			#else
				shadowCoord.z += shadowBias;
			#endif
			bool inFrustum = shadowCoord.x >= 0.0 && shadowCoord.x <= 1.0 && shadowCoord.y >= 0.0 && shadowCoord.y <= 1.0;
			bool frustumTest = inFrustum && shadowCoord.z <= 1.0;
			if ( frustumTest ) {
				float depth = texture2D( shadowMap, shadowCoord.xy ).r;
				#ifdef USE_REVERSED_DEPTH_BUFFER
					shadow = step( depth, shadowCoord.z );
				#else
					shadow = step( shadowCoord.z, depth );
				#endif
			}
			return mix( 1.0, shadow, shadowIntensity );
		}
	#endif
	#if NUM_SUN_LIGHT_SHADOWS > 0
		float getSunShadow(
			#if defined( SHADOWMAP_TYPE_PCF )
				sampler2DShadow shadowMap,
			#else
				sampler2D shadowMap,
			#endif
			SunLightShadow sunLightShadow,
			int shadowIndex
		) {
			vec4 shadowWorldPosition = vec4( vSunShadowWorldPosition.xyz + vSunShadowWorldNormal * sunLightShadow.shadowNormalBias, 1.0 );
			float viewDepth = vSunShadowWorldPosition.w;
			int cascadeOffset = shadowIndex * SUN_LIGHT_CASCADES;
			float shadow = 1.0;
			for ( int i = SUN_LIGHT_CASCADES - 1; i >= 0; i -- ) {
				vec4 cascade = sunShadowCascade[ cascadeOffset + i ];
				if ( viewDepth >= cascade.x && viewDepth < cascade.y ) {
					float cascadeShadow = getShadow(
						shadowMap,
						sunLightShadow.shadowMapSize,
						sunLightShadow.shadowIntensity,
						sunLightShadow.shadowBias,
						sunLightShadow.shadowRadius,
						sunShadowMatrix[ cascadeOffset + i ] * shadowWorldPosition
					);
					shadow = mix( cascadeShadow, shadow, smoothstep( cascade.z, cascade.y, viewDepth ) );
				}
			}
			return shadow;
		}
	#endif
	#if NUM_POINT_LIGHT_SHADOWS > 0
	#if defined( SHADOWMAP_TYPE_PCF )
	float getPointShadow( samplerCubeShadow shadowMap, vec2 shadowMapSize, float shadowIntensity, float shadowBias, float shadowRadius, vec4 shadowCoord, float shadowCameraNear, float shadowCameraFar ) {
		float shadow = 1.0;
		vec3 lightToPosition = shadowCoord.xyz;
		vec3 bd3D = normalize( lightToPosition );
		vec3 absVec = abs( lightToPosition );
		float viewSpaceZ = max( max( absVec.x, absVec.y ), absVec.z );
		if ( viewSpaceZ - shadowCameraFar <= 0.0 && viewSpaceZ - shadowCameraNear >= 0.0 ) {
			#ifdef USE_REVERSED_DEPTH_BUFFER
				float dp = ( shadowCameraNear * ( shadowCameraFar - viewSpaceZ ) ) / ( viewSpaceZ * ( shadowCameraFar - shadowCameraNear ) );
				dp -= shadowBias;
			#else
				float dp = ( shadowCameraFar * ( viewSpaceZ - shadowCameraNear ) ) / ( viewSpaceZ * ( shadowCameraFar - shadowCameraNear ) );
				dp += shadowBias;
			#endif
			float texelSize = shadowRadius / shadowMapSize.x;
			vec3 absDir = abs( bd3D );
			vec3 tangent = absDir.x > absDir.z ? vec3( 0.0, 1.0, 0.0 ) : vec3( 1.0, 0.0, 0.0 );
			tangent = normalize( cross( bd3D, tangent ) );
			vec3 bitangent = cross( bd3D, tangent );
			float phi = interleavedGradientNoise( gl_FragCoord.xy ) * PI2;
			vec2 sample0 = vogelDiskSample( 0, 5, phi );
			vec2 sample1 = vogelDiskSample( 1, 5, phi );
			vec2 sample2 = vogelDiskSample( 2, 5, phi );
			vec2 sample3 = vogelDiskSample( 3, 5, phi );
			vec2 sample4 = vogelDiskSample( 4, 5, phi );
			shadow = (
				texture( shadowMap, vec4( bd3D + ( tangent * sample0.x + bitangent * sample0.y ) * texelSize, dp ) ) +
				texture( shadowMap, vec4( bd3D + ( tangent * sample1.x + bitangent * sample1.y ) * texelSize, dp ) ) +
				texture( shadowMap, vec4( bd3D + ( tangent * sample2.x + bitangent * sample2.y ) * texelSize, dp ) ) +
				texture( shadowMap, vec4( bd3D + ( tangent * sample3.x + bitangent * sample3.y ) * texelSize, dp ) ) +
				texture( shadowMap, vec4( bd3D + ( tangent * sample4.x + bitangent * sample4.y ) * texelSize, dp ) )
			) * 0.2;
		}
		return mix( 1.0, shadow, shadowIntensity );
	}
	#elif defined( SHADOWMAP_TYPE_BASIC )
	float getPointShadow( samplerCube shadowMap, vec2 shadowMapSize, float shadowIntensity, float shadowBias, float shadowRadius, vec4 shadowCoord, float shadowCameraNear, float shadowCameraFar ) {
		float shadow = 1.0;
		vec3 lightToPosition = shadowCoord.xyz;
		vec3 absVec = abs( lightToPosition );
		float viewSpaceZ = max( max( absVec.x, absVec.y ), absVec.z );
		if ( viewSpaceZ - shadowCameraFar <= 0.0 && viewSpaceZ - shadowCameraNear >= 0.0 ) {
			float dp = ( shadowCameraFar * ( viewSpaceZ - shadowCameraNear ) ) / ( viewSpaceZ * ( shadowCameraFar - shadowCameraNear ) );
			dp += shadowBias;
			vec3 bd3D = normalize( lightToPosition );
			float depth = textureCube( shadowMap, bd3D ).r;
			#ifdef USE_REVERSED_DEPTH_BUFFER
				depth = 1.0 - depth;
			#endif
			shadow = step( dp, depth );
		}
		return mix( 1.0, shadow, shadowIntensity );
	}
	#endif
	#endif
#endif`,dA=`#if NUM_SPOT_LIGHT_COORDS > 0
	uniform mat4 spotLightMatrix[ NUM_SPOT_LIGHT_COORDS ];
	varying vec4 vSpotLightCoord[ NUM_SPOT_LIGHT_COORDS ];
#endif
#ifdef USE_SHADOWMAP
	#if NUM_SUN_LIGHT_SHADOWS > 0
		varying vec4 vSunShadowWorldPosition;
		varying vec3 vSunShadowWorldNormal;
	#endif
	#if NUM_DIR_LIGHT_SHADOWS > 0
		uniform mat4 directionalShadowMatrix[ NUM_DIR_LIGHT_SHADOWS ];
		varying vec4 vDirectionalShadowCoord[ NUM_DIR_LIGHT_SHADOWS ];
		struct DirectionalLightShadow {
			float shadowIntensity;
			float shadowBias;
			float shadowNormalBias;
			float shadowRadius;
			vec2 shadowMapSize;
		};
		uniform DirectionalLightShadow directionalLightShadows[ NUM_DIR_LIGHT_SHADOWS ];
	#endif
	#if NUM_SPOT_LIGHT_SHADOWS > 0
		struct SpotLightShadow {
			float shadowIntensity;
			float shadowBias;
			float shadowNormalBias;
			float shadowRadius;
			vec2 shadowMapSize;
		};
		uniform SpotLightShadow spotLightShadows[ NUM_SPOT_LIGHT_SHADOWS ];
	#endif
	#if NUM_POINT_LIGHT_SHADOWS > 0
		uniform mat4 pointShadowMatrix[ NUM_POINT_LIGHT_SHADOWS ];
		varying vec4 vPointShadowCoord[ NUM_POINT_LIGHT_SHADOWS ];
		struct PointLightShadow {
			float shadowIntensity;
			float shadowBias;
			float shadowNormalBias;
			float shadowRadius;
			vec2 shadowMapSize;
			float shadowCameraNear;
			float shadowCameraFar;
		};
		uniform PointLightShadow pointLightShadows[ NUM_POINT_LIGHT_SHADOWS ];
	#endif
#endif`,pA=`#if ( defined( USE_SHADOWMAP ) && ( NUM_DIR_LIGHT_SHADOWS > 0 || NUM_SUN_LIGHT_SHADOWS > 0 || NUM_POINT_LIGHT_SHADOWS > 0 ) ) || ( NUM_SPOT_LIGHT_COORDS > 0 )
	#ifdef HAS_NORMAL
		vec3 shadowWorldNormal = transformNormalByInverseViewMatrix( transformedNormal, viewMatrix );
	#else
		vec3 shadowWorldNormal = vec3( 0.0 );
	#endif
	vec4 shadowWorldPosition;
#endif
#if defined( USE_SHADOWMAP )
	#if NUM_SUN_LIGHT_SHADOWS > 0
		vSunShadowWorldPosition = vec4( worldPosition.xyz, - mvPosition.z );
		vSunShadowWorldNormal = shadowWorldNormal;
	#endif
	#if NUM_DIR_LIGHT_SHADOWS > 0
		#pragma unroll_loop_start
		for ( int i = 0; i < NUM_DIR_LIGHT_SHADOWS; i ++ ) {
			shadowWorldPosition = worldPosition + vec4( shadowWorldNormal * directionalLightShadows[ i ].shadowNormalBias, 0 );
			vDirectionalShadowCoord[ i ] = directionalShadowMatrix[ i ] * shadowWorldPosition;
		}
		#pragma unroll_loop_end
	#endif
	#if NUM_POINT_LIGHT_SHADOWS > 0
		#pragma unroll_loop_start
		for ( int i = 0; i < NUM_POINT_LIGHT_SHADOWS; i ++ ) {
			shadowWorldPosition = worldPosition + vec4( shadowWorldNormal * pointLightShadows[ i ].shadowNormalBias, 0 );
			vPointShadowCoord[ i ] = pointShadowMatrix[ i ] * shadowWorldPosition;
		}
		#pragma unroll_loop_end
	#endif
#endif
#if NUM_SPOT_LIGHT_COORDS > 0
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_SPOT_LIGHT_COORDS; i ++ ) {
		shadowWorldPosition = worldPosition;
		#if ( defined( USE_SHADOWMAP ) && UNROLLED_LOOP_INDEX < NUM_SPOT_LIGHT_SHADOWS )
			shadowWorldPosition.xyz += shadowWorldNormal * spotLightShadows[ i ].shadowNormalBias;
		#endif
		vSpotLightCoord[ i ] = spotLightMatrix[ i ] * shadowWorldPosition;
	}
	#pragma unroll_loop_end
#endif`,AA=`float getShadowMask() {
	float shadow = 1.0;
	#ifdef USE_SHADOWMAP
	#if NUM_SUN_LIGHT_SHADOWS > 0
	SunLightShadow sunLight;
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_SUN_LIGHT_SHADOWS; i ++ ) {
		sunLight = sunLightShadows[ i ];
		shadow *= receiveShadow ? getSunShadow( sunShadowMap[ i ], sunLight, UNROLLED_LOOP_INDEX ) : 1.0;
	}
	#pragma unroll_loop_end
	#endif
	#if NUM_DIR_LIGHT_SHADOWS > 0
	DirectionalLightShadow directionalLight;
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_DIR_LIGHT_SHADOWS; i ++ ) {
		directionalLight = directionalLightShadows[ i ];
		shadow *= receiveShadow ? getShadow( directionalShadowMap[ i ], directionalLight.shadowMapSize, directionalLight.shadowIntensity, directionalLight.shadowBias, directionalLight.shadowRadius, vDirectionalShadowCoord[ i ] ) : 1.0;
	}
	#pragma unroll_loop_end
	#endif
	#if NUM_SPOT_LIGHT_SHADOWS > 0
	SpotLightShadow spotLight;
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_SPOT_LIGHT_SHADOWS; i ++ ) {
		spotLight = spotLightShadows[ i ];
		shadow *= receiveShadow ? getShadow( spotShadowMap[ i ], spotLight.shadowMapSize, spotLight.shadowIntensity, spotLight.shadowBias, spotLight.shadowRadius, vSpotLightCoord[ i ] ) : 1.0;
	}
	#pragma unroll_loop_end
	#endif
	#if NUM_POINT_LIGHT_SHADOWS > 0 && ( defined( SHADOWMAP_TYPE_PCF ) || defined( SHADOWMAP_TYPE_BASIC ) )
	PointLightShadow pointLight;
	#pragma unroll_loop_start
	for ( int i = 0; i < NUM_POINT_LIGHT_SHADOWS; i ++ ) {
		pointLight = pointLightShadows[ i ];
		shadow *= receiveShadow ? getPointShadow( pointShadowMap[ i ], pointLight.shadowMapSize, pointLight.shadowIntensity, pointLight.shadowBias, pointLight.shadowRadius, vPointShadowCoord[ i ], pointLight.shadowCameraNear, pointLight.shadowCameraFar ) : 1.0;
	}
	#pragma unroll_loop_end
	#endif
	#endif
	return shadow;
}`,fA=`#ifdef USE_SKINNING
	mat4 boneMatX = getBoneMatrix( skinIndex.x );
	mat4 boneMatY = getBoneMatrix( skinIndex.y );
	mat4 boneMatZ = getBoneMatrix( skinIndex.z );
	mat4 boneMatW = getBoneMatrix( skinIndex.w );
#endif`,mA=`#ifdef USE_SKINNING
	uniform mat4 bindMatrix;
	uniform mat4 bindMatrixInverse;
	uniform highp sampler2D boneTexture;
	mat4 getBoneMatrix( const in float i ) {
		int size = textureSize( boneTexture, 0 ).x;
		int j = int( i ) * 4;
		int x = j % size;
		int y = j / size;
		vec4 v1 = texelFetch( boneTexture, ivec2( x, y ), 0 );
		vec4 v2 = texelFetch( boneTexture, ivec2( x + 1, y ), 0 );
		vec4 v3 = texelFetch( boneTexture, ivec2( x + 2, y ), 0 );
		vec4 v4 = texelFetch( boneTexture, ivec2( x + 3, y ), 0 );
		return mat4( v1, v2, v3, v4 );
	}
#endif`,gA=`#ifdef USE_SKINNING
	vec4 skinVertex = bindMatrix * vec4( transformed, 1.0 );
	vec4 skinned = vec4( 0.0 );
	skinned += boneMatX * skinVertex * skinWeight.x;
	skinned += boneMatY * skinVertex * skinWeight.y;
	skinned += boneMatZ * skinVertex * skinWeight.z;
	skinned += boneMatW * skinVertex * skinWeight.w;
	transformed = ( bindMatrixInverse * skinned ).xyz;
#endif`,vA=`#ifdef USE_SKINNING
	mat4 skinMatrix = mat4( 0.0 );
	skinMatrix += skinWeight.x * boneMatX;
	skinMatrix += skinWeight.y * boneMatY;
	skinMatrix += skinWeight.z * boneMatZ;
	skinMatrix += skinWeight.w * boneMatW;
	skinMatrix = bindMatrixInverse * skinMatrix * bindMatrix;
	objectNormal = vec4( skinMatrix * vec4( objectNormal, 0.0 ) ).xyz;
	#ifdef USE_TANGENT
		objectTangent = vec4( skinMatrix * vec4( objectTangent, 0.0 ) ).xyz;
	#endif
#endif`,_A=`float specularStrength;
#ifdef USE_SPECULARMAP
	vec4 texelSpecular = texture2D( specularMap, vSpecularMapUv );
	specularStrength = texelSpecular.r;
#else
	specularStrength = 1.0;
#endif`,MA=`#ifdef USE_SPECULARMAP
	uniform sampler2D specularMap;
#endif`,xA=`#if defined( TONE_MAPPING )
	gl_FragColor.rgb = toneMapping( gl_FragColor.rgb );
#endif`,SA=`#ifndef saturate
#define saturate( a ) clamp( a, 0.0, 1.0 )
#endif
uniform float toneMappingExposure;
vec3 LinearToneMapping( vec3 color ) {
	return saturate( toneMappingExposure * color );
}
vec3 ReinhardToneMapping( vec3 color ) {
	color *= toneMappingExposure;
	return saturate( color / ( vec3( 1.0 ) + color ) );
}
vec3 CineonToneMapping( vec3 color ) {
	color *= toneMappingExposure;
	color = max( vec3( 0.0 ), color - 0.004 );
	return pow( ( color * ( 6.2 * color + 0.5 ) ) / ( color * ( 6.2 * color + 1.7 ) + 0.06 ), vec3( 2.2 ) );
}
vec3 RRTAndODTFit( vec3 v ) {
	vec3 a = v * ( v + 0.0245786 ) - 0.000090537;
	vec3 b = v * ( 0.983729 * v + 0.4329510 ) + 0.238081;
	return a / b;
}
vec3 ACESFilmicToneMapping( vec3 color ) {
	const mat3 ACESInputMat = mat3(
		vec3( 0.59719, 0.07600, 0.02840 ),		vec3( 0.35458, 0.90834, 0.13383 ),
		vec3( 0.04823, 0.01566, 0.83777 )
	);
	const mat3 ACESOutputMat = mat3(
		vec3(  1.60475, -0.10208, -0.00327 ),		vec3( -0.53108,  1.10813, -0.07276 ),
		vec3( -0.07367, -0.00605,  1.07602 )
	);
	color *= toneMappingExposure / 0.6;
	color = ACESInputMat * color;
	color = RRTAndODTFit( color );
	color = ACESOutputMat * color;
	return saturate( color );
}
const mat3 LINEAR_REC2020_TO_LINEAR_SRGB = mat3(
	vec3( 1.6605, - 0.1246, - 0.0182 ),
	vec3( - 0.5876, 1.1329, - 0.1006 ),
	vec3( - 0.0728, - 0.0083, 1.1187 )
);
const mat3 LINEAR_SRGB_TO_LINEAR_REC2020 = mat3(
	vec3( 0.6274, 0.0691, 0.0164 ),
	vec3( 0.3293, 0.9195, 0.0880 ),
	vec3( 0.0433, 0.0113, 0.8956 )
);
vec3 agxDefaultContrastApprox( vec3 x ) {
	vec3 x2 = x * x;
	vec3 x4 = x2 * x2;
	return + 15.5 * x4 * x2
		- 40.14 * x4 * x
		+ 31.96 * x4
		- 6.868 * x2 * x
		+ 0.4298 * x2
		+ 0.1191 * x
		- 0.00232;
}
vec3 AgXToneMapping( vec3 color ) {
	const mat3 AgXInsetMatrix = mat3(
		vec3( 0.856627153315983, 0.137318972929847, 0.11189821299995 ),
		vec3( 0.0951212405381588, 0.761241990602591, 0.0767994186031903 ),
		vec3( 0.0482516061458583, 0.101439036467562, 0.811302368396859 )
	);
	const mat3 AgXOutsetMatrix = mat3(
		vec3( 1.1271005818144368, - 0.1413297634984383, - 0.14132976349843826 ),
		vec3( - 0.11060664309660323, 1.157823702216272, - 0.11060664309660294 ),
		vec3( - 0.016493938717834573, - 0.016493938717834257, 1.2519364065950405 )
	);
	const float AgxMinEv = - 12.47393;	const float AgxMaxEv = 4.026069;
	color *= toneMappingExposure;
	color = LINEAR_SRGB_TO_LINEAR_REC2020 * color;
	color = AgXInsetMatrix * color;
	color = max( color, 1e-10 );	color = log2( color );
	color = ( color - AgxMinEv ) / ( AgxMaxEv - AgxMinEv );
	color = clamp( color, 0.0, 1.0 );
	color = agxDefaultContrastApprox( color );
	color = AgXOutsetMatrix * color;
	color = pow( max( vec3( 0.0 ), color ), vec3( 2.2 ) );
	color = LINEAR_REC2020_TO_LINEAR_SRGB * color;
	color = clamp( color, 0.0, 1.0 );
	return color;
}
vec3 NeutralToneMapping( vec3 color ) {
	const float StartCompression = 0.8 - 0.04;
	const float Desaturation = 0.15;
	color *= toneMappingExposure;
	float x = min( color.r, min( color.g, color.b ) );
	float offset = x < 0.08 ? x - 6.25 * x * x : 0.04;
	color -= offset;
	float peak = max( color.r, max( color.g, color.b ) );
	if ( peak < StartCompression ) return color;
	float d = 1. - StartCompression;
	float newPeak = 1. - d * d / ( peak + d - StartCompression );
	color *= newPeak / peak;
	float g = 1. - 1. / ( Desaturation * ( peak - newPeak ) + 1. );
	return mix( color, vec3( newPeak ), g );
}
vec3 CustomToneMapping( vec3 color ) { return color; }`,yA=`#ifdef USE_TRANSMISSION
	material.transmission = transmission;
	material.transmissionAlpha = 1.0;
	material.thickness = thickness;
	material.attenuationDistance = attenuationDistance;
	material.attenuationColor = attenuationColor;
	#ifdef USE_TRANSMISSIONMAP
		material.transmission *= texture2D( transmissionMap, vTransmissionMapUv ).r;
	#endif
	#ifdef USE_THICKNESSMAP
		material.thickness *= texture2D( thicknessMap, vThicknessMapUv ).g;
	#endif
	vec3 pos = vWorldPosition;
	vec3 v = normalize( cameraPosition - pos );
	vec3 n = transformNormalByInverseViewMatrix( normal, viewMatrix );
	vec4 transmitted = getIBLVolumeRefraction(
		n, v, material.roughness, material.diffuseContribution, material.specularColorBlended, material.specularF90,
		pos, modelMatrix, viewMatrix, projectionMatrix, material.dispersion, material.ior, material.thickness,
		material.attenuationColor, material.attenuationDistance );
	material.transmissionAlpha = mix( material.transmissionAlpha, transmitted.a, material.transmission );
	totalDiffuse = mix( totalDiffuse, transmitted.rgb, material.transmission );
#endif`,EA=`#ifdef USE_TRANSMISSION
	uniform float transmission;
	uniform float thickness;
	uniform float attenuationDistance;
	uniform vec3 attenuationColor;
	#ifdef USE_TRANSMISSIONMAP
		uniform sampler2D transmissionMap;
	#endif
	#ifdef USE_THICKNESSMAP
		uniform sampler2D thicknessMap;
	#endif
	uniform vec2 transmissionSamplerSize;
	uniform sampler2D transmissionSamplerMap;
	uniform mat4 modelMatrix;
	uniform mat4 projectionMatrix;
	varying vec3 vWorldPosition;
	float w0( float a ) {
		return ( 1.0 / 6.0 ) * ( a * ( a * ( - a + 3.0 ) - 3.0 ) + 1.0 );
	}
	float w1( float a ) {
		return ( 1.0 / 6.0 ) * ( a *  a * ( 3.0 * a - 6.0 ) + 4.0 );
	}
	float w2( float a ){
		return ( 1.0 / 6.0 ) * ( a * ( a * ( - 3.0 * a + 3.0 ) + 3.0 ) + 1.0 );
	}
	float w3( float a ) {
		return ( 1.0 / 6.0 ) * ( a * a * a );
	}
	float g0( float a ) {
		return w0( a ) + w1( a );
	}
	float g1( float a ) {
		return w2( a ) + w3( a );
	}
	float h0( float a ) {
		return - 1.0 + w1( a ) / ( w0( a ) + w1( a ) );
	}
	float h1( float a ) {
		return 1.0 + w3( a ) / ( w2( a ) + w3( a ) );
	}
	vec4 bicubic( sampler2D tex, vec2 uv, vec4 texelSize, float lod ) {
		uv = uv * texelSize.zw + 0.5;
		vec2 iuv = floor( uv );
		vec2 fuv = fract( uv );
		float g0x = g0( fuv.x );
		float g1x = g1( fuv.x );
		float h0x = h0( fuv.x );
		float h1x = h1( fuv.x );
		float h0y = h0( fuv.y );
		float h1y = h1( fuv.y );
		vec2 p0 = ( vec2( iuv.x + h0x, iuv.y + h0y ) - 0.5 ) * texelSize.xy;
		vec2 p1 = ( vec2( iuv.x + h1x, iuv.y + h0y ) - 0.5 ) * texelSize.xy;
		vec2 p2 = ( vec2( iuv.x + h0x, iuv.y + h1y ) - 0.5 ) * texelSize.xy;
		vec2 p3 = ( vec2( iuv.x + h1x, iuv.y + h1y ) - 0.5 ) * texelSize.xy;
		return g0( fuv.y ) * ( g0x * textureLod( tex, p0, lod ) + g1x * textureLod( tex, p1, lod ) ) +
			g1( fuv.y ) * ( g0x * textureLod( tex, p2, lod ) + g1x * textureLod( tex, p3, lod ) );
	}
	vec4 textureBicubic( sampler2D sampler, vec2 uv, float lod ) {
		vec2 fLodSize = vec2( textureSize( sampler, int( lod ) ) );
		vec2 cLodSize = vec2( textureSize( sampler, int( lod + 1.0 ) ) );
		vec2 fLodSizeInv = 1.0 / fLodSize;
		vec2 cLodSizeInv = 1.0 / cLodSize;
		vec4 fSample = bicubic( sampler, uv, vec4( fLodSizeInv, fLodSize ), floor( lod ) );
		vec4 cSample = bicubic( sampler, uv, vec4( cLodSizeInv, cLodSize ), ceil( lod ) );
		return mix( fSample, cSample, fract( lod ) );
	}
	vec3 getVolumeTransmissionRay( const in vec3 n, const in vec3 v, const in float thickness, const in float ior, const in mat4 modelMatrix ) {
		vec3 refractionVector = refract( - v, normalize( n ), 1.0 / ior );
		vec3 modelScale;
		modelScale.x = length( vec3( modelMatrix[ 0 ].xyz ) );
		modelScale.y = length( vec3( modelMatrix[ 1 ].xyz ) );
		modelScale.z = length( vec3( modelMatrix[ 2 ].xyz ) );
		return normalize( refractionVector ) * thickness * modelScale;
	}
	float applyIorToRoughness( const in float roughness, const in float ior ) {
		return roughness * clamp( ior * 2.0 - 2.0, 0.0, 1.0 );
	}
	vec4 getTransmissionSample( const in vec2 fragCoord, const in float roughness, const in float ior ) {
		float lod = log2( transmissionSamplerSize.x ) * applyIorToRoughness( roughness, ior );
		return textureBicubic( transmissionSamplerMap, fragCoord.xy, lod );
	}
	vec3 volumeAttenuation( const in float transmissionDistance, const in vec3 attenuationColor, const in float attenuationDistance ) {
		if ( isinf( attenuationDistance ) ) {
			return vec3( 1.0 );
		} else {
			vec3 attenuationCoefficient = -log( attenuationColor ) / attenuationDistance;
			vec3 transmittance = exp( - attenuationCoefficient * transmissionDistance );			return transmittance;
		}
	}
	vec4 getIBLVolumeRefraction( const in vec3 n, const in vec3 v, const in float roughness, const in vec3 diffuseColor,
		const in vec3 specularColor, const in float specularF90, const in vec3 position, const in mat4 modelMatrix,
		const in mat4 viewMatrix, const in mat4 projMatrix, const in float dispersion, const in float ior, const in float thickness,
		const in vec3 attenuationColor, const in float attenuationDistance ) {
		vec4 transmittedLight;
		vec3 transmittance;
		#ifdef USE_DISPERSION
			float halfSpread = ( ior - 1.0 ) * 0.025 * dispersion;
			vec3 iors = vec3( ior - halfSpread, ior, ior + halfSpread );
			for ( int i = 0; i < 3; i ++ ) {
				vec3 transmissionRay = getVolumeTransmissionRay( n, v, thickness, iors[ i ], modelMatrix );
				vec3 refractedRayExit = position + transmissionRay;
				vec4 ndcPos = projMatrix * viewMatrix * vec4( refractedRayExit, 1.0 );
				vec2 refractionCoords = ndcPos.xy / ndcPos.w;
				refractionCoords += 1.0;
				refractionCoords /= 2.0;
				vec4 transmissionSample = getTransmissionSample( refractionCoords, roughness, iors[ i ] );
				transmittedLight[ i ] = transmissionSample[ i ];
				transmittedLight.a += transmissionSample.a;
				transmittance[ i ] = diffuseColor[ i ] * volumeAttenuation( length( transmissionRay ), attenuationColor, attenuationDistance )[ i ];
			}
			transmittedLight.a /= 3.0;
		#else
			vec3 transmissionRay = getVolumeTransmissionRay( n, v, thickness, ior, modelMatrix );
			vec3 refractedRayExit = position + transmissionRay;
			vec4 ndcPos = projMatrix * viewMatrix * vec4( refractedRayExit, 1.0 );
			vec2 refractionCoords = ndcPos.xy / ndcPos.w;
			refractionCoords += 1.0;
			refractionCoords /= 2.0;
			transmittedLight = getTransmissionSample( refractionCoords, roughness, ior );
			transmittance = diffuseColor * volumeAttenuation( length( transmissionRay ), attenuationColor, attenuationDistance );
		#endif
		vec3 attenuatedColor = transmittance * transmittedLight.rgb;
		vec3 F = EnvironmentBRDF( n, v, specularColor, specularF90, roughness );
		float transmittanceFactor = ( transmittance.r + transmittance.g + transmittance.b ) / 3.0;
		return vec4( ( 1.0 - F ) * attenuatedColor, 1.0 - ( 1.0 - transmittedLight.a ) * transmittanceFactor );
	}
#endif`,wA=`#if defined( USE_UV ) || defined( USE_ANISOTROPY )
	varying vec2 vUv;
#endif
#ifdef USE_MAP
	varying vec2 vMapUv;
#endif
#ifdef USE_ALPHAMAP
	varying vec2 vAlphaMapUv;
#endif
#ifdef USE_LIGHTMAP
	varying vec2 vLightMapUv;
#endif
#ifdef USE_AOMAP
	varying vec2 vAoMapUv;
#endif
#ifdef USE_BUMPMAP
	varying vec2 vBumpMapUv;
#endif
#ifdef USE_NORMALMAP
	varying vec2 vNormalMapUv;
#endif
#ifdef USE_EMISSIVEMAP
	varying vec2 vEmissiveMapUv;
#endif
#ifdef USE_METALNESSMAP
	varying vec2 vMetalnessMapUv;
#endif
#ifdef USE_ROUGHNESSMAP
	varying vec2 vRoughnessMapUv;
#endif
#ifdef USE_ANISOTROPYMAP
	varying vec2 vAnisotropyMapUv;
#endif
#ifdef USE_CLEARCOATMAP
	varying vec2 vClearcoatMapUv;
#endif
#ifdef USE_CLEARCOAT_NORMALMAP
	varying vec2 vClearcoatNormalMapUv;
#endif
#ifdef USE_CLEARCOAT_ROUGHNESSMAP
	varying vec2 vClearcoatRoughnessMapUv;
#endif
#ifdef USE_IRIDESCENCEMAP
	varying vec2 vIridescenceMapUv;
#endif
#ifdef USE_IRIDESCENCE_THICKNESSMAP
	varying vec2 vIridescenceThicknessMapUv;
#endif
#ifdef USE_SHEEN_COLORMAP
	varying vec2 vSheenColorMapUv;
#endif
#ifdef USE_SHEEN_ROUGHNESSMAP
	varying vec2 vSheenRoughnessMapUv;
#endif
#ifdef USE_SPECULARMAP
	varying vec2 vSpecularMapUv;
#endif
#ifdef USE_SPECULAR_COLORMAP
	varying vec2 vSpecularColorMapUv;
#endif
#ifdef USE_SPECULAR_INTENSITYMAP
	varying vec2 vSpecularIntensityMapUv;
#endif
#ifdef USE_TRANSMISSIONMAP
	uniform mat3 transmissionMapTransform;
	varying vec2 vTransmissionMapUv;
#endif
#ifdef USE_THICKNESSMAP
	uniform mat3 thicknessMapTransform;
	varying vec2 vThicknessMapUv;
#endif`,TA=`#if defined( USE_UV ) || defined( USE_ANISOTROPY )
	varying vec2 vUv;
#endif
#ifdef USE_MAP
	uniform mat3 mapTransform;
	varying vec2 vMapUv;
#endif
#ifdef USE_ALPHAMAP
	uniform mat3 alphaMapTransform;
	varying vec2 vAlphaMapUv;
#endif
#ifdef USE_LIGHTMAP
	uniform mat3 lightMapTransform;
	varying vec2 vLightMapUv;
#endif
#ifdef USE_AOMAP
	uniform mat3 aoMapTransform;
	varying vec2 vAoMapUv;
#endif
#ifdef USE_BUMPMAP
	uniform mat3 bumpMapTransform;
	varying vec2 vBumpMapUv;
#endif
#ifdef USE_NORMALMAP
	uniform mat3 normalMapTransform;
	varying vec2 vNormalMapUv;
#endif
#ifdef USE_DISPLACEMENTMAP
	uniform mat3 displacementMapTransform;
	varying vec2 vDisplacementMapUv;
#endif
#ifdef USE_EMISSIVEMAP
	uniform mat3 emissiveMapTransform;
	varying vec2 vEmissiveMapUv;
#endif
#ifdef USE_METALNESSMAP
	uniform mat3 metalnessMapTransform;
	varying vec2 vMetalnessMapUv;
#endif
#ifdef USE_ROUGHNESSMAP
	uniform mat3 roughnessMapTransform;
	varying vec2 vRoughnessMapUv;
#endif
#ifdef USE_ANISOTROPYMAP
	uniform mat3 anisotropyMapTransform;
	varying vec2 vAnisotropyMapUv;
#endif
#ifdef USE_CLEARCOATMAP
	uniform mat3 clearcoatMapTransform;
	varying vec2 vClearcoatMapUv;
#endif
#ifdef USE_CLEARCOAT_NORMALMAP
	uniform mat3 clearcoatNormalMapTransform;
	varying vec2 vClearcoatNormalMapUv;
#endif
#ifdef USE_CLEARCOAT_ROUGHNESSMAP
	uniform mat3 clearcoatRoughnessMapTransform;
	varying vec2 vClearcoatRoughnessMapUv;
#endif
#ifdef USE_SHEEN_COLORMAP
	uniform mat3 sheenColorMapTransform;
	varying vec2 vSheenColorMapUv;
#endif
#ifdef USE_SHEEN_ROUGHNESSMAP
	uniform mat3 sheenRoughnessMapTransform;
	varying vec2 vSheenRoughnessMapUv;
#endif
#ifdef USE_IRIDESCENCEMAP
	uniform mat3 iridescenceMapTransform;
	varying vec2 vIridescenceMapUv;
#endif
#ifdef USE_IRIDESCENCE_THICKNESSMAP
	uniform mat3 iridescenceThicknessMapTransform;
	varying vec2 vIridescenceThicknessMapUv;
#endif
#ifdef USE_SPECULARMAP
	uniform mat3 specularMapTransform;
	varying vec2 vSpecularMapUv;
#endif
#ifdef USE_SPECULAR_COLORMAP
	uniform mat3 specularColorMapTransform;
	varying vec2 vSpecularColorMapUv;
#endif
#ifdef USE_SPECULAR_INTENSITYMAP
	uniform mat3 specularIntensityMapTransform;
	varying vec2 vSpecularIntensityMapUv;
#endif
#ifdef USE_TRANSMISSIONMAP
	uniform mat3 transmissionMapTransform;
	varying vec2 vTransmissionMapUv;
#endif
#ifdef USE_THICKNESSMAP
	uniform mat3 thicknessMapTransform;
	varying vec2 vThicknessMapUv;
#endif`,bA=`#if defined( USE_UV ) || defined( USE_ANISOTROPY )
	vUv = vec3( uv, 1 ).xy;
#endif
#ifdef USE_MAP
	vMapUv = ( mapTransform * vec3( MAP_UV, 1 ) ).xy;
#endif
#ifdef USE_ALPHAMAP
	vAlphaMapUv = ( alphaMapTransform * vec3( ALPHAMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_LIGHTMAP
	vLightMapUv = ( lightMapTransform * vec3( LIGHTMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_AOMAP
	vAoMapUv = ( aoMapTransform * vec3( AOMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_BUMPMAP
	vBumpMapUv = ( bumpMapTransform * vec3( BUMPMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_NORMALMAP
	vNormalMapUv = ( normalMapTransform * vec3( NORMALMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_DISPLACEMENTMAP
	vDisplacementMapUv = ( displacementMapTransform * vec3( DISPLACEMENTMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_EMISSIVEMAP
	vEmissiveMapUv = ( emissiveMapTransform * vec3( EMISSIVEMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_METALNESSMAP
	vMetalnessMapUv = ( metalnessMapTransform * vec3( METALNESSMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_ROUGHNESSMAP
	vRoughnessMapUv = ( roughnessMapTransform * vec3( ROUGHNESSMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_ANISOTROPYMAP
	vAnisotropyMapUv = ( anisotropyMapTransform * vec3( ANISOTROPYMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_CLEARCOATMAP
	vClearcoatMapUv = ( clearcoatMapTransform * vec3( CLEARCOATMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_CLEARCOAT_NORMALMAP
	vClearcoatNormalMapUv = ( clearcoatNormalMapTransform * vec3( CLEARCOAT_NORMALMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_CLEARCOAT_ROUGHNESSMAP
	vClearcoatRoughnessMapUv = ( clearcoatRoughnessMapTransform * vec3( CLEARCOAT_ROUGHNESSMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_IRIDESCENCEMAP
	vIridescenceMapUv = ( iridescenceMapTransform * vec3( IRIDESCENCEMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_IRIDESCENCE_THICKNESSMAP
	vIridescenceThicknessMapUv = ( iridescenceThicknessMapTransform * vec3( IRIDESCENCE_THICKNESSMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_SHEEN_COLORMAP
	vSheenColorMapUv = ( sheenColorMapTransform * vec3( SHEEN_COLORMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_SHEEN_ROUGHNESSMAP
	vSheenRoughnessMapUv = ( sheenRoughnessMapTransform * vec3( SHEEN_ROUGHNESSMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_SPECULARMAP
	vSpecularMapUv = ( specularMapTransform * vec3( SPECULARMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_SPECULAR_COLORMAP
	vSpecularColorMapUv = ( specularColorMapTransform * vec3( SPECULAR_COLORMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_SPECULAR_INTENSITYMAP
	vSpecularIntensityMapUv = ( specularIntensityMapTransform * vec3( SPECULAR_INTENSITYMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_TRANSMISSIONMAP
	vTransmissionMapUv = ( transmissionMapTransform * vec3( TRANSMISSIONMAP_UV, 1 ) ).xy;
#endif
#ifdef USE_THICKNESSMAP
	vThicknessMapUv = ( thicknessMapTransform * vec3( THICKNESSMAP_UV, 1 ) ).xy;
#endif`,CA=`#if defined( USE_ENVMAP ) || defined( DISTANCE ) || defined ( USE_SHADOWMAP ) || defined ( USE_TRANSMISSION ) || NUM_SPOT_LIGHT_COORDS > 0
	vec4 worldPosition = vec4( transformed, 1.0 );
	#ifdef USE_BATCHING
		worldPosition = batchingMatrix * worldPosition;
	#endif
	#ifdef USE_INSTANCING
		worldPosition = instanceMatrix * worldPosition;
	#endif
	worldPosition = modelMatrix * worldPosition;
#endif`,RA=`varying vec2 vUv;
uniform mat3 uvTransform;
void main() {
	vUv = ( uvTransform * vec3( uv, 1 ) ).xy;
	gl_Position = vec4( position.xy, 1.0, 1.0 );
}`,PA=`uniform sampler2D t2D;
uniform float backgroundIntensity;
varying vec2 vUv;
void main() {
	vec4 texColor = texture2D( t2D, vUv );
	#ifdef DECODE_VIDEO_TEXTURE
		texColor = vec4( mix( pow( texColor.rgb * 0.9478672986 + vec3( 0.0521327014 ), vec3( 2.4 ) ), texColor.rgb * 0.0773993808, vec3( lessThanEqual( texColor.rgb, vec3( 0.04045 ) ) ) ), texColor.w );
	#endif
	texColor.rgb *= backgroundIntensity;
	gl_FragColor = texColor;
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
}`,DA=`varying vec3 vWorldDirection;
#include <common>
void main() {
	vWorldDirection = transformDirection( position, modelMatrix );
	#include <begin_vertex>
	#include <project_vertex>
	gl_Position.z = gl_Position.w;
}`,IA=`#ifdef ENVMAP_TYPE_CUBE
	uniform samplerCube envMap;
#elif defined( ENVMAP_TYPE_CUBE_UV )
	uniform sampler2D envMap;
#endif
uniform float backgroundBlurriness;
uniform float backgroundIntensity;
uniform mat3 backgroundRotation;
varying vec3 vWorldDirection;
#include <cube_uv_reflection_fragment>
void main() {
	#ifdef ENVMAP_TYPE_CUBE
		vec4 texColor = textureCube( envMap, backgroundRotation * vWorldDirection );
	#elif defined( ENVMAP_TYPE_CUBE_UV )
		vec4 texColor = textureCubeUV( envMap, backgroundRotation * vWorldDirection, backgroundBlurriness );
	#else
		vec4 texColor = vec4( 0.0, 0.0, 0.0, 1.0 );
	#endif
	texColor.rgb *= backgroundIntensity;
	gl_FragColor = texColor;
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
}`,LA=`varying vec3 vWorldDirection;
#include <common>
void main() {
	vWorldDirection = transformDirection( position, modelMatrix );
	#include <begin_vertex>
	#include <project_vertex>
	gl_Position.z = gl_Position.w;
}`,NA=`uniform samplerCube tCube;
uniform float tFlip;
uniform float opacity;
varying vec3 vWorldDirection;
void main() {
	vec4 texColor = textureCube( tCube, vec3( tFlip * vWorldDirection.x, vWorldDirection.yz ) );
	gl_FragColor = texColor;
	gl_FragColor.a *= opacity;
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
}`,UA=`#include <common>
#include <batching_pars_vertex>
#include <uv_pars_vertex>
#include <displacementmap_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
varying vec2 vHighPrecisionZW;
void main() {
	#include <uv_vertex>
	#include <batching_vertex>
	#include <skinbase_vertex>
	#include <morphinstance_vertex>
	#ifdef USE_DISPLACEMENTMAP
		#include <beginnormal_vertex>
		#include <morphnormal_vertex>
		#include <skinnormal_vertex>
	#endif
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <displacementmap_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	vHighPrecisionZW = gl_Position.zw;
}`,BA=`#if DEPTH_PACKING == 3200
	uniform float opacity;
#endif
#include <common>
#include <packing>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <alphamap_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
varying vec2 vHighPrecisionZW;
void main() {
	vec4 diffuseColor = vec4( 1.0 );
	#include <clipping_planes_fragment>
	#if DEPTH_PACKING == 3200
		diffuseColor.a = opacity;
	#endif
	#include <map_fragment>
	#include <alphamap_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	#include <logdepthbuf_fragment>
	#ifdef USE_REVERSED_DEPTH_BUFFER
		float fragCoordZ = vHighPrecisionZW[ 0 ] / vHighPrecisionZW[ 1 ];
	#else
		float fragCoordZ = 0.5 * vHighPrecisionZW[ 0 ] / vHighPrecisionZW[ 1 ] + 0.5;
	#endif
	#if DEPTH_PACKING == 3200
		gl_FragColor = vec4( vec3( 1.0 - fragCoordZ ), opacity );
	#elif DEPTH_PACKING == 3201
		gl_FragColor = packDepthToRGBA( fragCoordZ );
	#elif DEPTH_PACKING == 3202
		gl_FragColor = vec4( packDepthToRGB( fragCoordZ ), 1.0 );
	#elif DEPTH_PACKING == 3203
		gl_FragColor = vec4( packDepthToRG( fragCoordZ ), 0.0, 1.0 );
	#endif
}`,FA=`#define DISTANCE
varying vec3 vWorldPosition;
#include <common>
#include <batching_pars_vertex>
#include <uv_pars_vertex>
#include <displacementmap_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	#include <uv_vertex>
	#include <batching_vertex>
	#include <skinbase_vertex>
	#include <morphinstance_vertex>
	#ifdef USE_DISPLACEMENTMAP
		#include <beginnormal_vertex>
		#include <morphnormal_vertex>
		#include <skinnormal_vertex>
	#endif
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <displacementmap_vertex>
	#include <project_vertex>
	#include <worldpos_vertex>
	#include <clipping_planes_vertex>
	vWorldPosition = worldPosition.xyz;
}`,OA=`#define DISTANCE
uniform vec3 referencePosition;
uniform float nearDistance;
uniform float farDistance;
varying vec3 vWorldPosition;
#include <common>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <alphamap_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( 1.0 );
	#include <clipping_planes_fragment>
	#include <map_fragment>
	#include <alphamap_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	float dist = length( vWorldPosition - referencePosition );
	dist = ( dist - nearDistance ) / ( farDistance - nearDistance );
	dist = saturate( dist );
	gl_FragColor = vec4( dist, 0.0, 0.0, 1.0 );
}`,HA=`varying vec3 vWorldDirection;
#include <common>
void main() {
	vWorldDirection = transformDirection( position, modelMatrix );
	#include <begin_vertex>
	#include <project_vertex>
}`,zA=`uniform sampler2D tEquirect;
varying vec3 vWorldDirection;
#include <common>
void main() {
	vec3 direction = normalize( vWorldDirection );
	vec2 sampleUV = equirectUv( direction );
	gl_FragColor = texture2D( tEquirect, sampleUV );
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
}`,GA=`uniform float scale;
attribute float lineDistance;
varying float vLineDistance;
#include <common>
#include <uv_pars_vertex>
#include <color_pars_vertex>
#include <fog_pars_vertex>
#include <morphtarget_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	vLineDistance = scale * lineDistance;
	#include <uv_vertex>
	#include <color_vertex>
	#include <morphinstance_vertex>
	#include <morphcolor_vertex>
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	#include <fog_vertex>
}`,VA=`uniform vec3 diffuse;
uniform float opacity;
uniform float dashSize;
uniform float totalSize;
varying float vLineDistance;
#include <common>
#include <color_pars_fragment>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <fog_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( diffuse, opacity );
	#include <clipping_planes_fragment>
	if ( mod( vLineDistance, totalSize ) > dashSize ) {
		discard;
	}
	vec3 outgoingLight = vec3( 0.0 );
	#include <logdepthbuf_fragment>
	#include <map_fragment>
	#include <color_fragment>
	outgoingLight = diffuseColor.rgb;
	#include <opaque_fragment>
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
	#include <premultiplied_alpha_fragment>
}`,kA=`#include <common>
#include <batching_pars_vertex>
#include <uv_pars_vertex>
#include <envmap_pars_vertex>
#include <color_pars_vertex>
#include <fog_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	#include <uv_vertex>
	#include <color_vertex>
	#include <morphinstance_vertex>
	#include <morphcolor_vertex>
	#include <batching_vertex>
	#if defined ( USE_ENVMAP ) || defined ( USE_SKINNING )
		#include <beginnormal_vertex>
		#include <morphnormal_vertex>
		#include <skinbase_vertex>
		#include <skinnormal_vertex>
		#include <defaultnormal_vertex>
	#endif
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	#include <worldpos_vertex>
	#include <envmap_vertex>
	#include <fog_vertex>
}`,WA=`uniform vec3 diffuse;
uniform float opacity;
#ifndef FLAT_SHADED
	varying vec3 vNormal;
#endif
#include <common>
#include <dithering_pars_fragment>
#include <color_pars_fragment>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <alphamap_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <aomap_pars_fragment>
#include <lightmap_pars_fragment>
#include <envmap_common_pars_fragment>
#include <envmap_pars_fragment>
#include <fog_pars_fragment>
#include <specularmap_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( diffuse, opacity );
	#include <clipping_planes_fragment>
	#include <logdepthbuf_fragment>
	#include <map_fragment>
	#include <color_fragment>
	#include <alphamap_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	#include <specularmap_fragment>
	ReflectedLight reflectedLight = ReflectedLight( vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ) );
	#ifdef USE_LIGHTMAP
		vec4 lightMapTexel = texture2D( lightMap, vLightMapUv );
		reflectedLight.indirectDiffuse += lightMapTexel.rgb * lightMapIntensity * RECIPROCAL_PI;
	#else
		reflectedLight.indirectDiffuse += vec3( 1.0 );
	#endif
	#include <aomap_fragment>
	reflectedLight.indirectDiffuse *= diffuseColor.rgb;
	vec3 outgoingLight = reflectedLight.indirectDiffuse;
	#include <envmap_fragment>
	#include <opaque_fragment>
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
	#include <premultiplied_alpha_fragment>
	#include <dithering_fragment>
}`,QA=`#define LAMBERT
varying vec3 vViewPosition;
#include <common>
#include <batching_pars_vertex>
#include <uv_pars_vertex>
#include <displacementmap_pars_vertex>
#include <envmap_pars_vertex>
#include <color_pars_vertex>
#include <fog_pars_vertex>
#include <normal_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <shadowmap_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	#include <uv_vertex>
	#include <color_vertex>
	#include <morphinstance_vertex>
	#include <morphcolor_vertex>
	#include <batching_vertex>
	#include <beginnormal_vertex>
	#include <morphnormal_vertex>
	#include <skinbase_vertex>
	#include <skinnormal_vertex>
	#include <defaultnormal_vertex>
	#include <normal_vertex>
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <displacementmap_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	vViewPosition = - mvPosition.xyz;
	#include <worldpos_vertex>
	#include <envmap_vertex>
	#include <shadowmap_vertex>
	#include <fog_vertex>
}`,XA=`#define LAMBERT
uniform vec3 diffuse;
uniform vec3 emissive;
uniform float opacity;
#include <common>
#include <dithering_pars_fragment>
#include <color_pars_fragment>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <alphamap_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <aomap_pars_fragment>
#include <lightmap_pars_fragment>
#include <emissivemap_pars_fragment>
#include <cube_uv_reflection_fragment>
#include <envmap_common_pars_fragment>
#include <envmap_pars_fragment>
#include <envmap_physical_pars_fragment>
#include <fog_pars_fragment>
#include <bsdfs>
#include <lights_pars_begin>
#include <normal_pars_fragment>
#include <lights_lambert_pars_fragment>
#include <shadowmap_pars_fragment>
#include <bumpmap_pars_fragment>
#include <normalmap_pars_fragment>
#include <specularmap_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( diffuse, opacity );
	#include <clipping_planes_fragment>
	ReflectedLight reflectedLight = ReflectedLight( vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ) );
	vec3 totalEmissiveRadiance = emissive;
	#include <logdepthbuf_fragment>
	#include <map_fragment>
	#include <color_fragment>
	#include <alphamap_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	#include <specularmap_fragment>
	#include <normal_fragment_begin>
	#include <normal_fragment_maps>
	#include <emissivemap_fragment>
	#include <lights_lambert_fragment>
	#include <lights_fragment_begin>
	#include <lights_fragment_maps>
	#include <lights_fragment_end>
	#include <aomap_fragment>
	vec3 outgoingLight = reflectedLight.directDiffuse + reflectedLight.indirectDiffuse + totalEmissiveRadiance;
	#include <envmap_fragment>
	#include <opaque_fragment>
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
	#include <premultiplied_alpha_fragment>
	#include <dithering_fragment>
}`,jA=`#define MATCAP
varying vec3 vViewPosition;
#include <common>
#include <batching_pars_vertex>
#include <uv_pars_vertex>
#include <color_pars_vertex>
#include <displacementmap_pars_vertex>
#include <fog_pars_vertex>
#include <normal_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	#include <uv_vertex>
	#include <color_vertex>
	#include <morphinstance_vertex>
	#include <morphcolor_vertex>
	#include <batching_vertex>
	#include <beginnormal_vertex>
	#include <morphnormal_vertex>
	#include <skinbase_vertex>
	#include <skinnormal_vertex>
	#include <defaultnormal_vertex>
	#include <normal_vertex>
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <displacementmap_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	#include <fog_vertex>
	vViewPosition = - mvPosition.xyz;
}`,YA=`#define MATCAP
uniform vec3 diffuse;
uniform float opacity;
uniform sampler2D matcap;
varying vec3 vViewPosition;
#include <common>
#include <dithering_pars_fragment>
#include <color_pars_fragment>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <alphamap_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <fog_pars_fragment>
#include <normal_pars_fragment>
#include <bumpmap_pars_fragment>
#include <normalmap_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( diffuse, opacity );
	#include <clipping_planes_fragment>
	#include <logdepthbuf_fragment>
	#include <map_fragment>
	#include <color_fragment>
	#include <alphamap_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	#include <normal_fragment_begin>
	#include <normal_fragment_maps>
	vec3 viewDir = normalize( vViewPosition );
	vec3 x = normalize( vec3( viewDir.z, 0.0, - viewDir.x ) );
	vec3 y = cross( viewDir, x );
	vec2 uv = vec2( dot( x, normal ), dot( y, normal ) ) * 0.495 + 0.5;
	#ifdef USE_MATCAP
		vec4 matcapColor = texture2D( matcap, uv );
	#else
		vec4 matcapColor = vec4( vec3( mix( 0.2, 0.8, uv.y ) ), 1.0 );
	#endif
	vec3 outgoingLight = diffuseColor.rgb * matcapColor.rgb;
	#include <opaque_fragment>
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
	#include <premultiplied_alpha_fragment>
	#include <dithering_fragment>
}`,KA=`#define NORMAL
#if defined( FLAT_SHADED ) || defined( USE_BUMPMAP ) || defined( USE_NORMALMAP_TANGENTSPACE )
	varying vec3 vViewPosition;
#endif
#include <common>
#include <batching_pars_vertex>
#include <uv_pars_vertex>
#include <displacementmap_pars_vertex>
#include <normal_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	#include <uv_vertex>
	#include <batching_vertex>
	#include <beginnormal_vertex>
	#include <morphinstance_vertex>
	#include <morphnormal_vertex>
	#include <skinbase_vertex>
	#include <skinnormal_vertex>
	#include <defaultnormal_vertex>
	#include <normal_vertex>
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <displacementmap_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
#if defined( FLAT_SHADED ) || defined( USE_BUMPMAP ) || defined( USE_NORMALMAP_TANGENTSPACE )
	vViewPosition = - mvPosition.xyz;
#endif
}`,JA=`#define NORMAL
uniform float opacity;
#if defined( FLAT_SHADED ) || defined( USE_BUMPMAP ) || defined( USE_NORMALMAP_TANGENTSPACE )
	varying vec3 vViewPosition;
#endif
#include <uv_pars_fragment>
#include <normal_pars_fragment>
#include <bumpmap_pars_fragment>
#include <normalmap_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( 0.0, 0.0, 0.0, opacity );
	#include <clipping_planes_fragment>
	#include <logdepthbuf_fragment>
	#include <normal_fragment_begin>
	#include <normal_fragment_maps>
	gl_FragColor = vec4( normalize( normal ) * 0.5 + 0.5, diffuseColor.a );
	#ifdef OPAQUE
		gl_FragColor.a = 1.0;
	#endif
}`,qA=`#define PHONG
varying vec3 vViewPosition;
#include <common>
#include <batching_pars_vertex>
#include <uv_pars_vertex>
#include <displacementmap_pars_vertex>
#include <envmap_pars_vertex>
#include <color_pars_vertex>
#include <fog_pars_vertex>
#include <normal_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <shadowmap_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	#include <uv_vertex>
	#include <color_vertex>
	#include <morphcolor_vertex>
	#include <batching_vertex>
	#include <beginnormal_vertex>
	#include <morphinstance_vertex>
	#include <morphnormal_vertex>
	#include <skinbase_vertex>
	#include <skinnormal_vertex>
	#include <defaultnormal_vertex>
	#include <normal_vertex>
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <displacementmap_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	vViewPosition = - mvPosition.xyz;
	#include <worldpos_vertex>
	#include <envmap_vertex>
	#include <shadowmap_vertex>
	#include <fog_vertex>
}`,ZA=`#define PHONG
uniform vec3 diffuse;
uniform vec3 emissive;
uniform vec3 specular;
uniform float shininess;
uniform float opacity;
#include <common>
#include <dithering_pars_fragment>
#include <color_pars_fragment>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <alphamap_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <aomap_pars_fragment>
#include <lightmap_pars_fragment>
#include <emissivemap_pars_fragment>
#include <cube_uv_reflection_fragment>
#include <envmap_common_pars_fragment>
#include <envmap_pars_fragment>
#include <envmap_physical_pars_fragment>
#include <fog_pars_fragment>
#include <bsdfs>
#include <lights_pars_begin>
#include <normal_pars_fragment>
#include <lights_phong_pars_fragment>
#include <shadowmap_pars_fragment>
#include <bumpmap_pars_fragment>
#include <normalmap_pars_fragment>
#include <specularmap_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( diffuse, opacity );
	#include <clipping_planes_fragment>
	ReflectedLight reflectedLight = ReflectedLight( vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ) );
	vec3 totalEmissiveRadiance = emissive;
	#include <logdepthbuf_fragment>
	#include <map_fragment>
	#include <color_fragment>
	#include <alphamap_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	#include <specularmap_fragment>
	#include <normal_fragment_begin>
	#include <normal_fragment_maps>
	#include <emissivemap_fragment>
	#include <lights_phong_fragment>
	#include <lights_fragment_begin>
	#include <lights_fragment_maps>
	#include <lights_fragment_end>
	#include <aomap_fragment>
	vec3 outgoingLight = reflectedLight.directDiffuse + reflectedLight.indirectDiffuse + reflectedLight.directSpecular + reflectedLight.indirectSpecular + totalEmissiveRadiance;
	#include <envmap_fragment>
	#include <opaque_fragment>
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
	#include <premultiplied_alpha_fragment>
	#include <dithering_fragment>
}`,$A=`#define STANDARD
varying vec3 vViewPosition;
#ifdef USE_TRANSMISSION
	varying vec3 vWorldPosition;
#endif
#include <common>
#include <batching_pars_vertex>
#include <uv_pars_vertex>
#include <displacementmap_pars_vertex>
#include <color_pars_vertex>
#include <fog_pars_vertex>
#include <normal_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <shadowmap_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	#include <uv_vertex>
	#include <color_vertex>
	#include <morphinstance_vertex>
	#include <morphcolor_vertex>
	#include <batching_vertex>
	#include <beginnormal_vertex>
	#include <morphnormal_vertex>
	#include <skinbase_vertex>
	#include <skinnormal_vertex>
	#include <defaultnormal_vertex>
	#include <normal_vertex>
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <displacementmap_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	vViewPosition = - mvPosition.xyz;
	#include <worldpos_vertex>
	#include <shadowmap_vertex>
	#include <fog_vertex>
#ifdef USE_TRANSMISSION
	vWorldPosition = worldPosition.xyz;
#endif
}`,ef=`#define STANDARD
#ifdef PHYSICAL
	#define IOR
	#define USE_SPECULAR
#endif
uniform vec3 diffuse;
uniform vec3 emissive;
uniform float roughness;
uniform float metalness;
uniform float opacity;
#ifdef IOR
	uniform float ior;
#endif
#ifdef USE_SPECULAR
	uniform float specularIntensity;
	uniform vec3 specularColor;
	#ifdef USE_SPECULAR_COLORMAP
		uniform sampler2D specularColorMap;
	#endif
	#ifdef USE_SPECULAR_INTENSITYMAP
		uniform sampler2D specularIntensityMap;
	#endif
#endif
#ifdef USE_CLEARCOAT
	uniform float clearcoat;
	uniform float clearcoatRoughness;
#endif
#ifdef USE_DISPERSION
	uniform float dispersion;
#endif
#ifdef USE_RETROREFLECTION
	uniform float retroreflectivity;
#endif
#ifdef USE_IRIDESCENCE
	uniform float iridescence;
	uniform float iridescenceIOR;
	uniform float iridescenceThicknessMinimum;
	uniform float iridescenceThicknessMaximum;
#endif
#ifdef USE_SHEEN
	uniform vec3 sheenColor;
	uniform float sheenRoughness;
	#ifdef USE_SHEEN_COLORMAP
		uniform sampler2D sheenColorMap;
	#endif
	#ifdef USE_SHEEN_ROUGHNESSMAP
		uniform sampler2D sheenRoughnessMap;
	#endif
#endif
#ifdef USE_ANISOTROPY
	uniform vec2 anisotropyVector;
	#ifdef USE_ANISOTROPYMAP
		uniform sampler2D anisotropyMap;
	#endif
#endif
varying vec3 vViewPosition;
#include <common>
#include <dithering_pars_fragment>
#include <color_pars_fragment>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <alphamap_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <aomap_pars_fragment>
#include <lightmap_pars_fragment>
#include <emissivemap_pars_fragment>
#include <iridescence_fragment>
#include <cube_uv_reflection_fragment>
#include <envmap_common_pars_fragment>
#include <envmap_physical_pars_fragment>
#include <fog_pars_fragment>
#include <lights_pars_begin>
#include <normal_pars_fragment>
#include <lights_physical_pars_fragment>
#include <transmission_pars_fragment>
#include <shadowmap_pars_fragment>
#include <bumpmap_pars_fragment>
#include <normalmap_pars_fragment>
#include <clearcoat_pars_fragment>
#include <iridescence_pars_fragment>
#include <roughnessmap_pars_fragment>
#include <metalnessmap_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( diffuse, opacity );
	#include <clipping_planes_fragment>
	ReflectedLight reflectedLight = ReflectedLight( vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ) );
	vec3 totalEmissiveRadiance = emissive;
	#include <logdepthbuf_fragment>
	#include <map_fragment>
	#include <color_fragment>
	#include <alphamap_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	#include <roughnessmap_fragment>
	#include <metalnessmap_fragment>
	#include <normal_fragment_begin>
	#include <normal_fragment_maps>
	#include <clearcoat_normal_fragment_begin>
	#include <clearcoat_normal_fragment_maps>
	#include <emissivemap_fragment>
	#include <lights_physical_fragment>
	#include <lights_fragment_begin>
	#include <lights_fragment_maps>
	#include <lights_fragment_end>
	#include <aomap_fragment>
	vec3 totalDiffuse = reflectedLight.directDiffuse + reflectedLight.indirectDiffuse;
	vec3 totalSpecular = reflectedLight.directSpecular + reflectedLight.indirectSpecular;
	#include <transmission_fragment>
	vec3 outgoingLight = totalDiffuse + totalSpecular + totalEmissiveRadiance;
	#ifdef USE_SHEEN
 
		outgoingLight = outgoingLight + sheenSpecularDirect + sheenSpecularIndirect;
 
 	#endif
	#ifdef USE_CLEARCOAT
		float dotNVcc = saturate( dot( geometryClearcoatNormal, geometryViewDir ) );
		vec3 Fcc = F_Schlick( material.clearcoatF0, material.clearcoatF90, dotNVcc );
		outgoingLight = outgoingLight * ( 1.0 - material.clearcoat * Fcc ) + ( clearcoatSpecularDirect + clearcoatSpecularIndirect ) * material.clearcoat;
	#endif
	#include <opaque_fragment>
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
	#include <premultiplied_alpha_fragment>
	#include <dithering_fragment>
}`,tf=`#define TOON
varying vec3 vViewPosition;
#include <common>
#include <batching_pars_vertex>
#include <uv_pars_vertex>
#include <displacementmap_pars_vertex>
#include <color_pars_vertex>
#include <fog_pars_vertex>
#include <normal_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <shadowmap_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	#include <uv_vertex>
	#include <color_vertex>
	#include <morphinstance_vertex>
	#include <morphcolor_vertex>
	#include <batching_vertex>
	#include <beginnormal_vertex>
	#include <morphnormal_vertex>
	#include <skinbase_vertex>
	#include <skinnormal_vertex>
	#include <defaultnormal_vertex>
	#include <normal_vertex>
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <displacementmap_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	vViewPosition = - mvPosition.xyz;
	#include <worldpos_vertex>
	#include <shadowmap_vertex>
	#include <fog_vertex>
}`,rf=`#define TOON
uniform vec3 diffuse;
uniform vec3 emissive;
uniform float opacity;
#include <common>
#include <dithering_pars_fragment>
#include <color_pars_fragment>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <alphamap_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <aomap_pars_fragment>
#include <lightmap_pars_fragment>
#include <emissivemap_pars_fragment>
#include <gradientmap_pars_fragment>
#include <fog_pars_fragment>
#include <bsdfs>
#include <lights_pars_begin>
#include <normal_pars_fragment>
#include <lights_toon_pars_fragment>
#include <shadowmap_pars_fragment>
#include <bumpmap_pars_fragment>
#include <normalmap_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( diffuse, opacity );
	#include <clipping_planes_fragment>
	ReflectedLight reflectedLight = ReflectedLight( vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ), vec3( 0.0 ) );
	vec3 totalEmissiveRadiance = emissive;
	#include <logdepthbuf_fragment>
	#include <map_fragment>
	#include <color_fragment>
	#include <alphamap_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	#include <normal_fragment_begin>
	#include <normal_fragment_maps>
	#include <emissivemap_fragment>
	#include <lights_toon_fragment>
	#include <lights_fragment_begin>
	#include <lights_fragment_maps>
	#include <lights_fragment_end>
	#include <aomap_fragment>
	vec3 outgoingLight = reflectedLight.directDiffuse + reflectedLight.indirectDiffuse + totalEmissiveRadiance;
	#include <opaque_fragment>
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
	#include <premultiplied_alpha_fragment>
	#include <dithering_fragment>
}`,af=`uniform float size;
uniform float scale;
#include <common>
#include <color_pars_vertex>
#include <fog_pars_vertex>
#include <morphtarget_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
#ifdef USE_POINTS_UV
	varying vec2 vUv;
	uniform mat3 uvTransform;
#endif
void main() {
	#ifdef USE_POINTS_UV
		vUv = ( uvTransform * vec3( uv, 1 ) ).xy;
	#endif
	#include <color_vertex>
	#include <morphinstance_vertex>
	#include <morphcolor_vertex>
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <project_vertex>
	gl_PointSize = size;
	#ifdef USE_SIZEATTENUATION
		bool isPerspective = isPerspectiveMatrix( projectionMatrix );
		if ( isPerspective ) gl_PointSize *= ( scale / - mvPosition.z );
	#endif
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	#include <worldpos_vertex>
	#include <fog_vertex>
}`,nf=`uniform vec3 diffuse;
uniform float opacity;
#include <common>
#include <color_pars_fragment>
#include <map_particle_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <fog_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( diffuse, opacity );
	#include <clipping_planes_fragment>
	vec3 outgoingLight = vec3( 0.0 );
	#include <logdepthbuf_fragment>
	#include <map_particle_fragment>
	#include <color_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	outgoingLight = diffuseColor.rgb;
	#include <opaque_fragment>
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
	#include <premultiplied_alpha_fragment>
}`,sf=`#include <common>
#include <batching_pars_vertex>
#include <fog_pars_vertex>
#include <morphtarget_pars_vertex>
#include <skinning_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <shadowmap_pars_vertex>
void main() {
	#include <batching_vertex>
	#include <beginnormal_vertex>
	#include <morphinstance_vertex>
	#include <morphnormal_vertex>
	#include <skinbase_vertex>
	#include <skinnormal_vertex>
	#include <defaultnormal_vertex>
	#include <begin_vertex>
	#include <morphtarget_vertex>
	#include <skinning_vertex>
	#include <project_vertex>
	#include <logdepthbuf_vertex>
	#include <worldpos_vertex>
	#include <shadowmap_vertex>
	#include <fog_vertex>
}`,of=`uniform vec3 color;
uniform float opacity;
#include <common>
#include <fog_pars_fragment>
#include <bsdfs>
#include <lights_pars_begin>
#include <logdepthbuf_pars_fragment>
#include <shadowmap_pars_fragment>
#include <shadowmask_pars_fragment>
void main() {
	#include <logdepthbuf_fragment>
	gl_FragColor = vec4( color, opacity * ( 1.0 - getShadowMask() ) );
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
	#include <premultiplied_alpha_fragment>
}`,lf=`uniform float rotation;
uniform vec2 center;
#include <common>
#include <uv_pars_vertex>
#include <fog_pars_vertex>
#include <logdepthbuf_pars_vertex>
#include <clipping_planes_pars_vertex>
void main() {
	#include <uv_vertex>
	vec4 mvPosition = modelViewMatrix[ 3 ];
	vec2 scale = vec2( length( modelMatrix[ 0 ].xyz ), length( modelMatrix[ 1 ].xyz ) );
	#ifndef USE_SIZEATTENUATION
		bool isPerspective = isPerspectiveMatrix( projectionMatrix );
		if ( isPerspective ) scale *= - mvPosition.z;
	#endif
	vec2 alignedPosition = ( position.xy - ( center - vec2( 0.5 ) ) ) * scale;
	vec2 rotatedPosition;
	rotatedPosition.x = cos( rotation ) * alignedPosition.x - sin( rotation ) * alignedPosition.y;
	rotatedPosition.y = sin( rotation ) * alignedPosition.x + cos( rotation ) * alignedPosition.y;
	mvPosition.xy += rotatedPosition;
	gl_Position = projectionMatrix * mvPosition;
	#include <logdepthbuf_vertex>
	#include <clipping_planes_vertex>
	#include <fog_vertex>
}`,hf=`uniform vec3 diffuse;
uniform float opacity;
#include <common>
#include <uv_pars_fragment>
#include <map_pars_fragment>
#include <alphamap_pars_fragment>
#include <alphatest_pars_fragment>
#include <alphahash_pars_fragment>
#include <fog_pars_fragment>
#include <logdepthbuf_pars_fragment>
#include <clipping_planes_pars_fragment>
void main() {
	vec4 diffuseColor = vec4( diffuse, opacity );
	#include <clipping_planes_fragment>
	vec3 outgoingLight = vec3( 0.0 );
	#include <logdepthbuf_fragment>
	#include <map_fragment>
	#include <alphamap_fragment>
	#include <alphatest_fragment>
	#include <alphahash_fragment>
	outgoingLight = diffuseColor.rgb;
	#include <opaque_fragment>
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
	#include <fog_fragment>
}`,rt={alphahash_fragment:Rd,alphahash_pars_fragment:Pd,alphamap_fragment:Dd,alphamap_pars_fragment:Id,alphatest_fragment:Ld,alphatest_pars_fragment:Nd,aomap_fragment:Ud,aomap_pars_fragment:Bd,batching_pars_vertex:Fd,batching_vertex:Od,begin_vertex:Hd,beginnormal_vertex:zd,bsdfs:Gd,iridescence_fragment:Vd,bumpmap_pars_fragment:kd,clipping_planes_fragment:Wd,clipping_planes_pars_fragment:Qd,clipping_planes_pars_vertex:Xd,clipping_planes_vertex:jd,color_fragment:Yd,color_pars_fragment:Kd,color_pars_vertex:Jd,color_vertex:qd,common:Zd,cube_uv_reflection_fragment:$d,defaultnormal_vertex:ep,displacementmap_pars_vertex:tp,displacementmap_vertex:ip,emissivemap_fragment:rp,emissivemap_pars_fragment:ap,colorspace_fragment:np,colorspace_pars_fragment:sp,envmap_fragment:op,envmap_common_pars_fragment:lp,envmap_pars_fragment:hp,envmap_pars_vertex:cp,envmap_physical_pars_fragment:xp,envmap_vertex:up,fog_vertex:dp,fog_pars_vertex:pp,fog_fragment:Ap,fog_pars_fragment:fp,gradientmap_pars_fragment:mp,lightmap_pars_fragment:gp,lights_lambert_fragment:vp,lights_lambert_pars_fragment:_p,lights_pars_begin:Mp,lights_toon_fragment:Sp,lights_toon_pars_fragment:yp,lights_phong_fragment:Ep,lights_phong_pars_fragment:wp,lights_physical_fragment:Tp,lights_physical_pars_fragment:bp,lights_fragment_begin:Cp,lights_fragment_maps:Rp,lights_fragment_end:Pp,lightprobes_pars_fragment:Dp,logdepthbuf_fragment:Ip,logdepthbuf_pars_fragment:Lp,logdepthbuf_pars_vertex:Np,logdepthbuf_vertex:Up,map_fragment:Bp,map_pars_fragment:Fp,map_particle_fragment:Op,map_particle_pars_fragment:Hp,metalnessmap_fragment:zp,metalnessmap_pars_fragment:Gp,morphinstance_vertex:Vp,morphcolor_vertex:kp,morphnormal_vertex:Wp,morphtarget_pars_vertex:Qp,morphtarget_vertex:Xp,normal_fragment_begin:jp,normal_fragment_maps:Yp,normal_pars_fragment:Kp,normal_pars_vertex:Jp,normal_vertex:qp,normalmap_pars_fragment:Zp,clearcoat_normal_fragment_begin:$p,clearcoat_normal_fragment_maps:eA,clearcoat_pars_fragment:tA,iridescence_pars_fragment:iA,opaque_fragment:rA,packing:aA,premultiplied_alpha_fragment:nA,project_vertex:sA,dithering_fragment:oA,dithering_pars_fragment:lA,roughnessmap_fragment:hA,roughnessmap_pars_fragment:cA,shadowmap_pars_fragment:uA,shadowmap_pars_vertex:dA,shadowmap_vertex:pA,shadowmask_pars_fragment:AA,skinbase_vertex:fA,skinning_pars_vertex:mA,skinning_vertex:gA,skinnormal_vertex:vA,specularmap_fragment:_A,specularmap_pars_fragment:MA,tonemapping_fragment:xA,tonemapping_pars_fragment:SA,transmission_fragment:yA,transmission_pars_fragment:EA,uv_pars_fragment:wA,uv_pars_vertex:TA,uv_vertex:bA,worldpos_vertex:CA,background_vert:RA,background_frag:PA,backgroundCube_vert:DA,backgroundCube_frag:IA,cube_vert:LA,cube_frag:NA,depth_vert:UA,depth_frag:BA,distance_vert:FA,distance_frag:OA,equirect_vert:HA,equirect_frag:zA,linedashed_vert:GA,linedashed_frag:VA,meshbasic_vert:kA,meshbasic_frag:WA,meshlambert_vert:QA,meshlambert_frag:XA,meshmatcap_vert:jA,meshmatcap_frag:YA,meshnormal_vert:KA,meshnormal_frag:JA,meshphong_vert:qA,meshphong_frag:ZA,meshphysical_vert:$A,meshphysical_frag:ef,meshtoon_vert:tf,meshtoon_frag:rf,points_vert:af,points_frag:nf,shadow_vert:sf,shadow_frag:of,sprite_vert:lf,sprite_frag:hf},Re={common:{diffuse:{value:new Ze(16777215)},opacity:{value:1},map:{value:null},mapTransform:{value:new et},alphaMap:{value:null},alphaMapTransform:{value:new et},alphaTest:{value:0}},specularmap:{specularMap:{value:null},specularMapTransform:{value:new et}},envmap:{envMap:{value:null},envMapRotation:{value:new et},reflectivity:{value:1},ior:{value:1.5},refractionRatio:{value:.98},dfgLUT:{value:null}},aomap:{aoMap:{value:null},aoMapIntensity:{value:1},aoMapTransform:{value:new et}},lightmap:{lightMap:{value:null},lightMapIntensity:{value:1},lightMapTransform:{value:new et}},bumpmap:{bumpMap:{value:null},bumpMapTransform:{value:new et},bumpScale:{value:1}},normalmap:{normalMap:{value:null},normalMapTransform:{value:new et},normalScale:{value:new _e(1,1)}},displacementmap:{displacementMap:{value:null},displacementMapTransform:{value:new et},displacementScale:{value:1},displacementBias:{value:0}},emissivemap:{emissiveMap:{value:null},emissiveMapTransform:{value:new et}},metalnessmap:{metalnessMap:{value:null},metalnessMapTransform:{value:new et}},roughnessmap:{roughnessMap:{value:null},roughnessMapTransform:{value:new et}},gradientmap:{gradientMap:{value:null}},fog:{fogDensity:{value:25e-5},fogNear:{value:1},fogFar:{value:2e3},fogColor:{value:new Ze(16777215)}},lights:{ambientLightColor:{value:[]},lightProbe:{value:[]},sunLights:{value:[],properties:{direction:{},color:{}}},sunLightShadows:{value:[],properties:{shadowIntensity:1,shadowBias:{},shadowNormalBias:{},shadowRadius:{},shadowMapSize:{}}},sunShadowMatrix:{value:[]},sunShadowCascade:{value:[]},directionalLights:{value:[],properties:{direction:{},color:{}}},directionalLightShadows:{value:[],properties:{shadowIntensity:1,shadowBias:{},shadowNormalBias:{},shadowRadius:{},shadowMapSize:{}}},directionalShadowMatrix:{value:[]},spotLights:{value:[],properties:{color:{},position:{},direction:{},distance:{},coneCos:{},penumbraCos:{},decay:{}}},spotLightShadows:{value:[],properties:{shadowIntensity:1,shadowBias:{},shadowNormalBias:{},shadowRadius:{},shadowMapSize:{}}},spotLightMap:{value:[]},spotLightMatrix:{value:[]},pointLights:{value:[],properties:{color:{},position:{},decay:{},distance:{}}},pointLightShadows:{value:[],properties:{shadowIntensity:1,shadowBias:{},shadowNormalBias:{},shadowRadius:{},shadowMapSize:{},shadowCameraNear:{},shadowCameraFar:{}}},pointShadowMatrix:{value:[]},hemisphereLights:{value:[],properties:{direction:{},skyColor:{},groundColor:{}}},rectAreaLights:{value:[],properties:{color:{},position:{},width:{},height:{}}},ltc_1:{value:null},ltc_2:{value:null},probesSH:{value:null},probesMin:{value:new F},probesMax:{value:new F},probesResolution:{value:new F}},points:{diffuse:{value:new Ze(16777215)},opacity:{value:1},size:{value:1},scale:{value:1},map:{value:null},alphaMap:{value:null},alphaMapTransform:{value:new et},alphaTest:{value:0},uvTransform:{value:new et}},sprite:{diffuse:{value:new Ze(16777215)},opacity:{value:1},center:{value:new _e(.5,.5)},rotation:{value:0},map:{value:null},mapTransform:{value:new et},alphaMap:{value:null},alphaMapTransform:{value:new et},alphaTest:{value:0}}},Ei={basic:{uniforms:Qt([Re.common,Re.specularmap,Re.envmap,Re.aomap,Re.lightmap,Re.fog]),vertexShader:rt.meshbasic_vert,fragmentShader:rt.meshbasic_frag},lambert:{uniforms:Qt([Re.common,Re.specularmap,Re.envmap,Re.aomap,Re.lightmap,Re.emissivemap,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.fog,Re.lights,{emissive:{value:new Ze(0)},envMapIntensity:{value:1}}]),vertexShader:rt.meshlambert_vert,fragmentShader:rt.meshlambert_frag},phong:{uniforms:Qt([Re.common,Re.specularmap,Re.envmap,Re.aomap,Re.lightmap,Re.emissivemap,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.fog,Re.lights,{emissive:{value:new Ze(0)},specular:{value:new Ze(1118481)},shininess:{value:30},envMapIntensity:{value:1}}]),vertexShader:rt.meshphong_vert,fragmentShader:rt.meshphong_frag},standard:{uniforms:Qt([Re.common,Re.envmap,Re.aomap,Re.lightmap,Re.emissivemap,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.roughnessmap,Re.metalnessmap,Re.fog,Re.lights,{emissive:{value:new Ze(0)},roughness:{value:1},metalness:{value:0},envMapIntensity:{value:1}}]),vertexShader:rt.meshphysical_vert,fragmentShader:rt.meshphysical_frag},toon:{uniforms:Qt([Re.common,Re.aomap,Re.lightmap,Re.emissivemap,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.gradientmap,Re.fog,Re.lights,{emissive:{value:new Ze(0)}}]),vertexShader:rt.meshtoon_vert,fragmentShader:rt.meshtoon_frag},matcap:{uniforms:Qt([Re.common,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.fog,{matcap:{value:null}}]),vertexShader:rt.meshmatcap_vert,fragmentShader:rt.meshmatcap_frag},points:{uniforms:Qt([Re.points,Re.fog]),vertexShader:rt.points_vert,fragmentShader:rt.points_frag},dashed:{uniforms:Qt([Re.common,Re.fog,{scale:{value:1},dashSize:{value:1},totalSize:{value:2}}]),vertexShader:rt.linedashed_vert,fragmentShader:rt.linedashed_frag},depth:{uniforms:Qt([Re.common,Re.displacementmap]),vertexShader:rt.depth_vert,fragmentShader:rt.depth_frag},normal:{uniforms:Qt([Re.common,Re.bumpmap,Re.normalmap,Re.displacementmap,{opacity:{value:1}}]),vertexShader:rt.meshnormal_vert,fragmentShader:rt.meshnormal_frag},sprite:{uniforms:Qt([Re.sprite,Re.fog]),vertexShader:rt.sprite_vert,fragmentShader:rt.sprite_frag},background:{uniforms:{uvTransform:{value:new et},t2D:{value:null},backgroundIntensity:{value:1}},vertexShader:rt.background_vert,fragmentShader:rt.background_frag},backgroundCube:{uniforms:{envMap:{value:null},backgroundBlurriness:{value:0},backgroundIntensity:{value:1},backgroundRotation:{value:new et}},vertexShader:rt.backgroundCube_vert,fragmentShader:rt.backgroundCube_frag},cube:{uniforms:{tCube:{value:null},tFlip:{value:-1},opacity:{value:1}},vertexShader:rt.cube_vert,fragmentShader:rt.cube_frag},equirect:{uniforms:{tEquirect:{value:null}},vertexShader:rt.equirect_vert,fragmentShader:rt.equirect_frag},distance:{uniforms:Qt([Re.common,Re.displacementmap,{referencePosition:{value:new F},nearDistance:{value:1},farDistance:{value:1e3}}]),vertexShader:rt.distance_vert,fragmentShader:rt.distance_frag},shadow:{uniforms:Qt([Re.lights,Re.fog,{color:{value:new Ze(0)},opacity:{value:1}}]),vertexShader:rt.shadow_vert,fragmentShader:rt.shadow_frag}};Ei.physical={uniforms:Qt([Ei.standard.uniforms,{clearcoat:{value:0},clearcoatMap:{value:null},clearcoatMapTransform:{value:new et},clearcoatNormalMap:{value:null},clearcoatNormalMapTransform:{value:new et},clearcoatNormalScale:{value:new _e(1,1)},clearcoatRoughness:{value:0},clearcoatRoughnessMap:{value:null},clearcoatRoughnessMapTransform:{value:new et},dispersion:{value:0},retroreflectivity:{value:0},iridescence:{value:0},iridescenceMap:{value:null},iridescenceMapTransform:{value:new et},iridescenceIOR:{value:1.3},iridescenceThicknessMinimum:{value:100},iridescenceThicknessMaximum:{value:400},iridescenceThicknessMap:{value:null},iridescenceThicknessMapTransform:{value:new et},sheen:{value:0},sheenColor:{value:new Ze(0)},sheenColorMap:{value:null},sheenColorMapTransform:{value:new et},sheenRoughness:{value:1},sheenRoughnessMap:{value:null},sheenRoughnessMapTransform:{value:new et},transmission:{value:0},transmissionMap:{value:null},transmissionMapTransform:{value:new et},transmissionSamplerSize:{value:new _e},transmissionSamplerMap:{value:null},thickness:{value:0},thicknessMap:{value:null},thicknessMapTransform:{value:new et},attenuationDistance:{value:0},attenuationColor:{value:new Ze(0)},specularColor:{value:new Ze(1,1,1)},specularColorMap:{value:null},specularColorMapTransform:{value:new et},specularIntensity:{value:1},specularIntensityMap:{value:null},specularIntensityMapTransform:{value:new et},anisotropyVector:{value:new _e},anisotropyMap:{value:null},anisotropyMapTransform:{value:new et}}]),vertexShader:rt.meshphysical_vert,fragmentShader:rt.meshphysical_frag};var rn={r:0,b:0,g:0},cf=new xt,kh=new et;kh.set(-1,0,0,0,1,0,0,0,1);function uf(e,t,i,r,a,n){let s=new Ze(0),o=a===!0?0:1,l,h,u=null,p=0,c=null;function A(w){let b=w.isScene===!0?w.background:null;if(b&&b.isTexture){let x=w.backgroundBlurriness>0;b=t.get(b,x)}return b}function _(w){let b=!1,x=A(w);x===null?f(s,o):x&&x.isColor&&(f(x,1),b=!0);let E=e.xr.getEnvironmentBlendMode();E==="additive"?i.buffers.color.setClear(0,0,0,1,n):E==="alpha-blend"&&i.buffers.color.setClear(0,0,0,0,n),(e.autoClear||b)&&(i.buffers.depth.setTest(!0),i.buffers.depth.setMask(!0),i.buffers.color.setMask(!0),e.clear(e.autoClearColor,e.autoClearDepth,e.autoClearStencil))}function M(w,b){let x=A(b);x&&(x.isCubeTexture||x.mapping===wn)?(h===void 0&&(h=new Lt(new wa(1,1,1),new Pi({name:"BackgroundCubeMaterial",uniforms:Vr(Ei.backgroundCube.uniforms),vertexShader:Ei.backgroundCube.vertexShader,fragmentShader:Ei.backgroundCube.fragmentShader,side:Xt,depthTest:!1,depthWrite:!1,fog:!1,allowOverride:!1})),h.geometry.deleteAttribute("normal"),h.geometry.deleteAttribute("uv"),h.onBeforeRender=function(E,T,C){this.matrixWorld.copyPosition(C.matrixWorld)},Object.defineProperty(h.material,"envMap",{get:function(){return this.uniforms.envMap.value}}),r.update(h)),h.material.uniforms.envMap.value=x,h.material.uniforms.backgroundBlurriness.value=b.backgroundBlurriness,h.material.uniforms.backgroundIntensity.value=b.backgroundIntensity,h.material.uniforms.backgroundRotation.value.setFromMatrix4(cf.makeRotationFromEuler(b.backgroundRotation)).transpose(),x.isCubeTexture&&x.isRenderTargetTexture===!1&&h.material.uniforms.backgroundRotation.value.premultiply(kh),h.material.toneMapped=dt.getTransfer(x.colorSpace)!==_t,(u!==x||p!==x.version||c!==e.toneMapping)&&(h.material.needsUpdate=!0,u=x,p=x.version,c=e.toneMapping),h.layers.enableAll(),w.unshift(h,h.geometry,h.material,0,0,null)):x&&x.isTexture&&(l===void 0&&(l=new Lt(new En(2,2),new Pi({name:"BackgroundMaterial",uniforms:Vr(Ei.background.uniforms),vertexShader:Ei.background.vertexShader,fragmentShader:Ei.background.fragmentShader,side:hr,depthTest:!1,depthWrite:!1,fog:!1,allowOverride:!1})),l.geometry.deleteAttribute("normal"),Object.defineProperty(l.material,"map",{get:function(){return this.uniforms.t2D.value}}),r.update(l)),l.material.uniforms.t2D.value=x,l.material.uniforms.backgroundIntensity.value=b.backgroundIntensity,l.material.toneMapped=dt.getTransfer(x.colorSpace)!==_t,x.matrixAutoUpdate===!0&&x.updateMatrix(),l.material.uniforms.uvTransform.value.copy(x.matrix),(u!==x||p!==x.version||c!==e.toneMapping)&&(l.material.needsUpdate=!0,u=x,p=x.version,c=e.toneMapping),l.layers.enableAll(),w.unshift(l,l.geometry,l.material,0,0,null))}function f(w,b){w.getRGB(rn,Fh(e)),i.buffers.color.setClear(rn.r,rn.g,rn.b,b,n)}function d(){h!==void 0&&(h.geometry.dispose(),h.material.dispose(),h=void 0),l!==void 0&&(l.geometry.dispose(),l.material.dispose(),l=void 0)}return{getClearColor:function(){return s},setClearColor:function(w,b=1){s.set(w),o=b,f(s,o)},getClearAlpha:function(){return o},setClearAlpha:function(w){o=w,f(s,o)},render:_,addToRenderList:M,dispose:d}}function df(e,t){let i=e.getParameter(e.MAX_VERTEX_ATTRIBS),r={},a=c(null),n=a,s=!1;function o(I,L,Q,D,O){let q=!1,k=p(I,D,Q,L);n!==k&&(n=k,h(n.object)),q=A(I,D,Q,O),q&&_(I,D,Q,O),O!==null&&t.update(O,e.ELEMENT_ARRAY_BUFFER),(q||s)&&(s=!1,x(I,L,Q,D),O!==null&&e.bindBuffer(e.ELEMENT_ARRAY_BUFFER,t.get(O).buffer))}function l(){return e.createVertexArray()}function h(I){return e.bindVertexArray(I)}function u(I){return e.deleteVertexArray(I)}function p(I,L,Q,D){let O=D.wireframe===!0,q=r[L.id];q===void 0&&(q={},r[L.id]=q);let k=I.isInstancedMesh===!0?I.id:0,de=q[k];de===void 0&&(de={},q[k]=de);let X=de[Q.id];X===void 0&&(X={},de[Q.id]=X);let K=X[O];return K===void 0&&(K=c(l()),X[O]=K),K}function c(I){let L=[],Q=[],D=[];for(let O=0;O<i;O++)L[O]=0,Q[O]=0,D[O]=0;return{geometry:null,program:null,wireframe:!1,newAttributes:L,enabledAttributes:Q,attributeDivisors:D,object:I,attributes:{},index:null}}function A(I,L,Q,D){let O=n.attributes,q=L.attributes,k=0,de=Q.getAttributes();for(let X in de)if(de[X].location>=0){let K=O[X],re=q[X];if(re===void 0&&(X==="instanceMatrix"&&I.instanceMatrix&&(re=I.instanceMatrix),X==="instanceColor"&&I.instanceColor&&(re=I.instanceColor)),K===void 0||K.attribute!==re||re&&K.data!==re.data)return!0;k++}return n.attributesNum!==k||n.index!==D}function _(I,L,Q,D){let O={},q=L.attributes,k=0,de=Q.getAttributes();for(let X in de)if(de[X].location>=0){let K=q[X];K===void 0&&(X==="instanceMatrix"&&I.instanceMatrix&&(K=I.instanceMatrix),X==="instanceColor"&&I.instanceColor&&(K=I.instanceColor));let re={};re.attribute=K,K&&K.data&&(re.data=K.data),O[X]=re,k++}n.attributes=O,n.attributesNum=k,n.index=D}function M(){let I=n.newAttributes;for(let L=0,Q=I.length;L<Q;L++)I[L]=0}function f(I){d(I,0)}function d(I,L){let Q=n.newAttributes,D=n.enabledAttributes,O=n.attributeDivisors;Q[I]=1,D[I]===0&&(e.enableVertexAttribArray(I),D[I]=1),O[I]!==L&&(e.vertexAttribDivisor(I,L),O[I]=L)}function w(){let I=n.newAttributes,L=n.enabledAttributes;for(let Q=0,D=L.length;Q<D;Q++)L[Q]!==I[Q]&&(e.disableVertexAttribArray(Q),L[Q]=0)}function b(I,L,Q,D,O,q,k){k===!0?e.vertexAttribIPointer(I,L,Q,O,q):e.vertexAttribPointer(I,L,Q,D,O,q)}function x(I,L,Q,D){M();let O=D.attributes,q=Q.getAttributes(),k=L.defaultAttributeValues;for(let de in q){let X=q[de];if(X.location>=0){let K=O[de];if(K===void 0&&(de==="instanceMatrix"&&I.instanceMatrix&&(K=I.instanceMatrix),de==="instanceColor"&&I.instanceColor&&(K=I.instanceColor)),K!==void 0){let re=K.normalized,ke=K.itemSize,Ne=t.get(K);if(Ne===void 0)continue;let mt=Ne.buffer,Ye=Ne.type,j=Ne.bytesPerElement,ae=Ye===e.INT||Ye===e.UNSIGNED_INT||K.gpuType===co;if(K.isInterleavedBufferAttribute){let J=K.data,we=J.stride,Fe=K.offset;if(J.isInstancedInterleavedBuffer){for(let ge=0;ge<X.locationSize;ge++)d(X.location+ge,J.meshPerAttribute);I.isInstancedMesh!==!0&&D._maxInstanceCount===void 0&&(D._maxInstanceCount=J.meshPerAttribute*J.count)}else for(let ge=0;ge<X.locationSize;ge++)f(X.location+ge);e.bindBuffer(e.ARRAY_BUFFER,mt);for(let ge=0;ge<X.locationSize;ge++)b(X.location+ge,ke/X.locationSize,Ye,re,we*j,(Fe+ke/X.locationSize*ge)*j,ae)}else{if(K.isInstancedBufferAttribute){for(let J=0;J<X.locationSize;J++)d(X.location+J,K.meshPerAttribute);I.isInstancedMesh!==!0&&D._maxInstanceCount===void 0&&(D._maxInstanceCount=K.meshPerAttribute*K.count)}else for(let J=0;J<X.locationSize;J++)f(X.location+J);e.bindBuffer(e.ARRAY_BUFFER,mt);for(let J=0;J<X.locationSize;J++)b(X.location+J,ke/X.locationSize,Ye,re,ke*j,ke/X.locationSize*J*j,ae)}}else if(k!==void 0){let re=k[de];if(re!==void 0)switch(re.length){case 2:e.vertexAttrib2fv(X.location,re);break;case 3:e.vertexAttrib3fv(X.location,re);break;case 4:e.vertexAttrib4fv(X.location,re);break;default:e.vertexAttrib1fv(X.location,re)}}}}w()}function E(){S();for(let I in r){let L=r[I];for(let Q in L){let D=L[Q];for(let O in D){let q=D[O];for(let k in q)u(q[k].object),delete q[k];delete D[O]}}delete r[I]}}function T(I){if(r[I.id]===void 0)return;let L=r[I.id];for(let Q in L){let D=L[Q];for(let O in D){let q=D[O];for(let k in q)u(q[k].object),delete q[k];delete D[O]}}delete r[I.id]}function C(I){for(let L in r){let Q=r[L];for(let D in Q){let O=Q[D];if(O[I.id]===void 0)continue;let q=O[I.id];for(let k in q)u(q[k].object),delete q[k];delete O[I.id]}}}function m(I){for(let L in r){let Q=r[L],D=I.isInstancedMesh===!0?I.id:0,O=Q[D];if(O!==void 0){for(let q in O){let k=O[q];for(let de in k)u(k[de].object),delete k[de];delete O[q]}delete Q[D],Object.keys(Q).length===0&&delete r[L]}}}function S(){H(),s=!0,n!==a&&(n=a,h(n.object))}function H(){a.geometry=null,a.program=null,a.wireframe=!1}return{setup:o,reset:S,resetDefaultState:H,dispose:E,releaseStatesOfGeometry:T,releaseStatesOfObject:m,releaseStatesOfProgram:C,initAttributes:M,enableAttribute:f,disableUnusedAttributes:w}}function pf(e,t,i){let r;function a(l){r=l}function n(l,h){e.drawArrays(r,l,h),i.update(h,r,1)}function s(l,h,u){u!==0&&(e.drawArraysInstanced(r,l,h,u),i.update(h,r,u))}function o(l,h,u){if(u===0)return;t.get("WEBGL_multi_draw").multiDrawArraysWEBGL(r,l,0,h,0,u);let p=0;for(let c=0;c<u;c++)p+=h[c];i.update(p,r,1)}this.setMode=a,this.render=n,this.renderInstances=s,this.renderMultiDraw=o}function Af(e,t,i,r){let a;function n(){if(a!==void 0)return a;if(t.has("EXT_texture_filter_anisotropic")===!0){let C=t.get("EXT_texture_filter_anisotropic");a=e.getParameter(C.MAX_TEXTURE_MAX_ANISOTROPY_EXT)}else a=0;return a}function s(C){return!(C!==mi&&r.convert(C)!==e.getParameter(e.IMPLEMENTATION_COLOR_READ_FORMAT))}function o(C){let m=C===Ri&&(t.has("EXT_color_buffer_half_float")||t.has("EXT_color_buffer_float"));return!(C!==ri&&C!==fi&&!m&&r.convert(C)!==e.getParameter(e.IMPLEMENTATION_COLOR_READ_TYPE))}function l(C){if(C==="highp"){if(e.getShaderPrecisionFormat(e.VERTEX_SHADER,e.HIGH_FLOAT).precision>0&&e.getShaderPrecisionFormat(e.FRAGMENT_SHADER,e.HIGH_FLOAT).precision>0)return"highp";C="mediump"}return C==="mediump"&&e.getShaderPrecisionFormat(e.VERTEX_SHADER,e.MEDIUM_FLOAT).precision>0&&e.getShaderPrecisionFormat(e.FRAGMENT_SHADER,e.MEDIUM_FLOAT).precision>0?"mediump":"lowp"}let h=i.precision!==void 0?i.precision:"highp",u=l(h);u!==h&&(Qe("WebGLRenderer:",h,"not supported, using",u,"instead."),h=u);let p=i.logarithmicDepthBuffer===!0,c=i.reversedDepthBuffer===!0&&t.has("EXT_clip_control");i.reversedDepthBuffer===!0&&c===!1&&Qe("WebGLRenderer: Unable to use reversed depth buffer due to missing EXT_clip_control extension. Fallback to default depth buffer.");let A=e.getParameter(e.MAX_TEXTURE_IMAGE_UNITS),_=e.getParameter(e.MAX_VERTEX_TEXTURE_IMAGE_UNITS),M=e.getParameter(e.MAX_TEXTURE_SIZE),f=e.getParameter(e.MAX_CUBE_MAP_TEXTURE_SIZE),d=e.getParameter(e.MAX_VERTEX_ATTRIBS),w=e.getParameter(e.MAX_VERTEX_UNIFORM_VECTORS),b=e.getParameter(e.MAX_VARYING_VECTORS),x=e.getParameter(e.MAX_FRAGMENT_UNIFORM_VECTORS),E=e.getParameter(e.MAX_SAMPLES),T=e.getParameter(e.SAMPLES);return{isWebGL2:!0,getMaxAnisotropy:n,getMaxPrecision:l,textureFormatReadable:s,textureTypeReadable:o,precision:h,logarithmicDepthBuffer:p,reversedDepthBuffer:c,maxTextures:A,maxVertexTextures:_,maxTextureSize:M,maxCubemapSize:f,maxAttributes:d,maxVertexUniforms:w,maxVaryings:b,maxFragmentUniforms:x,maxSamples:E,samples:T}}function ff(e){let t=this,i=null,r=0,a=!1,n=!1,s=new Ji,o=new et,l={value:null,needsUpdate:!1};this.uniform=l,this.numPlanes=0,this.numIntersection=0,this.init=function(p,c){let A=p.length!==0||c||r!==0||a;return a=c,r=p.length,A},this.beginShadows=function(){n=!0,u(null)},this.endShadows=function(){n=!1},this.setGlobalState=function(p,c){i=u(p,c,0)},this.setState=function(p,c,A){let _=p.clippingPlanes,M=p.clipIntersection,f=p.clipShadows,d=e.get(p);if(!a||_===null||_.length===0||n&&!f)n?u(null):h();else{let w=n?0:r,b=w*4,x=d.clippingState||null;l.value=x,x=u(_,c,b,A);for(let E=0;E!==b;++E)x[E]=i[E];d.clippingState=x,this.numIntersection=M?this.numPlanes:0,this.numPlanes+=w}};function h(){l.value!==i&&(l.value=i,l.needsUpdate=r>0),t.numPlanes=r,t.numIntersection=0}function u(p,c,A,_){let M=p!==null?p.length:0,f=null;if(M!==0){if(f=l.value,_!==!0||f===null){let d=A+M*4,w=c.matrixWorldInverse;o.getNormalMatrix(w),(f===null||f.length<d)&&(f=new Float32Array(d));for(let b=0,x=A;b!==M;++b,x+=4)s.copy(p[b]).applyMatrix4(w,o),s.normal.toArray(f,x),f[x+3]=s.constant}l.value=f,l.needsUpdate=!0}return t.numPlanes=M,t.numIntersection=0,f}}var Ur=4,mf=6,gf=20,vf=256,ta=new Eo,gl=new Ze,os=null,ls=0,hs=0,cs=!1,_f=new F,rr=new F,no=class{constructor(e){this._renderer=e,this._pingPongRenderTarget=null,this._lodMax=0,this._cubeSize=0,this._sizeLods=[],this._lodMeshes=[],this._backgroundBox=null,this._cubemapMaterial=null,this._equirectMaterial=null,this._blurMaterial=null,this._ggxMaterial=null}fromScene(e,t=0,i=.1,r=100,a={}){let{size:n=256,position:s=_f}=a;os=this._renderer.getRenderTarget(),ls=this._renderer.getActiveCubeFace(),hs=this._renderer.getActiveMipmapLevel(),cs=this._renderer.xr.enabled,this._renderer.xr.enabled=!1,this._setSize(n);let o=this._allocateTargets();return o.depthBuffer=!0,this._sceneToCubeUV(e,i,r,o,s),t>0&&this._blur(o,0,0,t),this._applyPMREM(o),this._cleanup(o),o}fromEquirectangular(e,t=null){return this._fromTexture(e,t)}fromCubemap(e,t=null){return this._fromTexture(e,t)}compileCubemapShader(){this._cubemapMaterial===null&&(this._cubemapMaterial=Ml(),this._compileMaterial(this._cubemapMaterial))}compileEquirectangularShader(){this._equirectMaterial===null&&(this._equirectMaterial=_l(),this._compileMaterial(this._equirectMaterial))}dispose(){this._dispose(),this._cubemapMaterial!==null&&this._cubemapMaterial.dispose(),this._equirectMaterial!==null&&this._equirectMaterial.dispose(),this._backgroundBox!==null&&(this._backgroundBox.geometry.dispose(),this._backgroundBox.material.dispose())}_setSize(e){this._lodMax=Math.floor(Math.log2(e)),this._cubeSize=Math.pow(2,this._lodMax)}_dispose(){this._blurMaterial!==null&&this._blurMaterial.dispose(),this._ggxMaterial!==null&&this._ggxMaterial.dispose(),this._pingPongRenderTarget!==null&&this._pingPongRenderTarget.dispose();for(let e=0;e<this._lodMeshes.length;e++)this._lodMeshes[e].geometry.dispose()}_cleanup(e){this._renderer.setRenderTarget(os,ls,hs),this._renderer.xr.enabled=cs,e.scissorTest=!1,Dr(e,0,0,e.width,e.height)}_fromTexture(e,t){e.mapping===cr||e.mapping===Or?this._setSize(e.image.length===0?16:e.image[0].width||e.image[0].image.width):this._setSize(e.image.width/4),os=this._renderer.getRenderTarget(),ls=this._renderer.getActiveCubeFace(),hs=this._renderer.getActiveMipmapLevel(),cs=this._renderer.xr.enabled,this._renderer.xr.enabled=!1;let i=t||this._allocateTargets();return this._textureToCubeUV(e,i),this._applyPMREM(i),this._cleanup(i),i}_allocateTargets(){let e=3*Math.max(this._cubeSize,112),t=4*this._cubeSize,i={magFilter:zt,minFilter:zt,generateMipmaps:!1,type:Ri,format:mi,colorSpace:Mn,depthBuffer:!1},r=vl(e,t,i);if(this._pingPongRenderTarget===null||this._pingPongRenderTarget.width!==e||this._pingPongRenderTarget.height!==t){this._pingPongRenderTarget!==null&&this._dispose(),this._pingPongRenderTarget=vl(e,t,i);let{_lodMax:a}=this;({lodMeshes:this._lodMeshes,sizeLods:this._sizeLods}=Mf(a)),this._blurMaterial=Sf(a,e,t),this._ggxMaterial=xf(a,e,t)}return r}_compileMaterial(e){let t=new Lt(new Jt,e);this._renderer.compile(t,ta)}_sceneToCubeUV(e,t,i,r,a){let n=new ii(90,1,t,i),s=[1,-1,1,1,1,1],o=[1,1,1,-1,-1,-1],l=this._renderer,h=l.autoClear,u=l.toneMapping;l.getClearColor(gl),l.toneMapping=gi,l.autoClear=!1,l.state.buffers.depth.getReversed()&&(l.setRenderTarget(r),l.clearDepth(),l.setRenderTarget(null)),this._backgroundBox===null&&(this._backgroundBox=new Lt(new wa,new va({name:"PMREM.Background",side:Xt,depthWrite:!1,depthTest:!1})));let p=this._backgroundBox,c=p.material,A=!1,_=e.background;_?_.isColor&&(c.color.copy(_),e.background=null,A=!0):(c.color.copy(gl),A=!0);for(let M=0;M<6;M++){let f=M%3;f===0?(n.up.set(0,s[M],0),n.position.set(a.x,a.y,a.z),n.lookAt(a.x+o[M],a.y,a.z)):f===1?(n.up.set(0,0,s[M]),n.position.set(a.x,a.y,a.z),n.lookAt(a.x,a.y+o[M],a.z)):(n.up.set(0,s[M],0),n.position.set(a.x,a.y,a.z),n.lookAt(a.x,a.y,a.z+o[M]));let d=this._cubeSize;Dr(r,f*d,M>2?d:0,d,d),l.setRenderTarget(r),A&&l.render(p,n),l.render(e,n)}l.toneMapping=u,l.autoClear=h,e.background=_}_textureToCubeUV(e,t){let i=this._renderer,r=e.mapping===cr||e.mapping===Or;r?(this._cubemapMaterial===null&&(this._cubemapMaterial=Ml()),this._cubemapMaterial.uniforms.flipEnvMap.value=e.isRenderTargetTexture===!1?-1:1):this._equirectMaterial===null&&(this._equirectMaterial=_l());let a=r?this._cubemapMaterial:this._equirectMaterial,n=this._lodMeshes[0];n.material=a;let s=a.uniforms;s.envMap.value=e;let o=this._cubeSize;Dr(t,0,0,3*o,2*o),i.setRenderTarget(t),i.render(n,ta)}_applyPMREM(e){let t=this._renderer,i=t.autoClear;t.autoClear=!1;let r=this._lodMeshes.length;for(let a=1;a<r;a++)this._applyGGXFilter(e,a-1,a);t.autoClear=i}_applyGGXFilter(e,t,i){let r=this._renderer,a=this._pingPongRenderTarget,n=this._ggxMaterial,s=this._lodMeshes[i];s.material=n;let o=n.uniforms,l=i/(this._lodMeshes.length-1),h=t/(this._lodMeshes.length-1),u=Math.sqrt(l*l-h*h),p=l*1.25,c=u*p,{_lodMax:A}=this,_=this._sizeLods[i],M=3*_*(i>A-Ur?i-A+Ur:0),f=4*(this._cubeSize-_);o.envMap.value=e.texture,o.roughness.value=c,o.mipInt.value=A-t,Dr(a,M,f,3*_,2*_),r.setRenderTarget(a),r.render(s,ta),o.envMap.value=a.texture,o.roughness.value=0,o.mipInt.value=A-i,Dr(e,M,f,3*_,2*_),r.setRenderTarget(e),r.render(s,ta)}_blur(e,t,i,r){let a=this._pingPongRenderTarget,n=Math.min(r,Math.PI)/Math.SQRT2;this._blurPass(e,a,t,i,n),this._blurPass(a,e,i,i,n)}_blurPass(e,t,i,r,a){let n=this._renderer,s=this._blurMaterial,o=this._lodMeshes[r];o.material=s;let l=s.uniforms;l.envMap.value=e.texture,l.sigma.value=a,l.mipInt.value=this._lodMax-i;let h=this._sizeLods[r],u=3*h*(r>this._lodMax-Ur?r-this._lodMax+Ur:0),p=4*(this._cubeSize-h);Dr(t,u,p,3*h,2*h),n.setRenderTarget(t),n.render(o,ta)}};function Mf(e){let t=[],i=[],r=e,a=e-Ur+1+mf;for(let n=0;n<a;n++){let s=Math.pow(2,r);t.push(s);let o=1/(s-2),l=-o,h=1+o,u=[l,l,h,l,h,h,l,l,h,h,l,h],p=6,c=6,A=3,_=new Float32Array(A*c*p),M=new Float32Array(A*c*p);for(let d=0;d<p;d++){let w=d%3*2/3-1,b=d>2?0:-1,x=[w,b,0,w+2/3,b,0,w+2/3,b+1,0,w,b,0,w+2/3,b+1,0,w,b+1,0];_.set(x,A*c*d);for(let E=0;E<c;E++){let T=u[E*2]*2-1,C=u[E*2+1]*2-1;d===0?rr.set(1,C,T):d===1?rr.set(-T,1,-C):d===2?rr.set(-T,C,1):d===3?rr.set(-1,C,-T):d===4?rr.set(-T,-1,C):rr.set(T,C,-1),rr.toArray(M,(d*c+E)*A)}}let f=new Jt;f.setAttribute("position",new bi(_,A)),f.setAttribute("outputDirection",new bi(M,A)),i.push(new Lt(f,null)),r>Ur&&r--}return{lodMeshes:i,sizeLods:t}}function vl(e,t,i){let r=new vi(e,t,i);return r.texture.mapping=wn,r.texture.name="PMREM.cubeUv",r.scissorTest=!0,r}function Dr(e,t,i,r,a){e.viewport.set(t,i,r,a),e.scissor.set(t,i,r,a)}function xf(e,t,i){return new Pi({name:"PMREMGGXConvolution",defines:{GGX_SAMPLES:vf,CUBEUV_TEXEL_WIDTH:1/t,CUBEUV_TEXEL_HEIGHT:1/i,CUBEUV_MAX_MIP:`${e}.0`},uniforms:{envMap:{value:null},roughness:{value:0},mipInt:{value:0}},vertexShader:Tn(),fragmentShader:`

			precision highp float;
			precision highp int;

			varying vec3 vOutputDirection;

			uniform sampler2D envMap;
			uniform float roughness;
			uniform float mipInt;

			#define ENVMAP_TYPE_CUBE_UV
			#include <cube_uv_reflection_fragment>

			#define PI 3.14159265359

			// Van der Corput radical inverse
			float radicalInverse_VdC(uint bits) {
				bits = (bits << 16u) | (bits >> 16u);
				bits = ((bits & 0x55555555u) << 1u) | ((bits & 0xAAAAAAAAu) >> 1u);
				bits = ((bits & 0x33333333u) << 2u) | ((bits & 0xCCCCCCCCu) >> 2u);
				bits = ((bits & 0x0F0F0F0Fu) << 4u) | ((bits & 0xF0F0F0F0u) >> 4u);
				bits = ((bits & 0x00FF00FFu) << 8u) | ((bits & 0xFF00FF00u) >> 8u);
				return float(bits) * 2.3283064365386963e-10; // / 0x100000000
			}

			// Hammersley sequence
			vec2 hammersley(uint i, uint N) {
				return vec2(float(i) / float(N), radicalInverse_VdC(i));
			}

			// GGX VNDF importance sampling (Eric Heitz 2018)
			// "Sampling the GGX Distribution of Visible Normals"
			// https://jcgt.org/published/0007/04/01/
			vec3 importanceSampleGGX_VNDF(vec2 Xi, vec3 V, float roughness) {
				float alpha = roughness * roughness;

				// Section 4.1: Orthonormal basis
				vec3 T1 = vec3(1.0, 0.0, 0.0);
				vec3 T2 = cross(V, T1);

				// Section 4.2: Parameterization of projected area
				float r = sqrt(Xi.x);
				float phi = 2.0 * PI * Xi.y;
				float t1 = r * cos(phi);
				float t2 = r * sin(phi);
				float s = 0.5 * (1.0 + V.z);
				t2 = (1.0 - s) * sqrt(1.0 - t1 * t1) + s * t2;

				// Section 4.3: Reprojection onto hemisphere
				vec3 Nh = t1 * T1 + t2 * T2 + sqrt(max(0.0, 1.0 - t1 * t1 - t2 * t2)) * V;

				// Section 3.4: Transform back to ellipsoid configuration
				return normalize(vec3(alpha * Nh.x, alpha * Nh.y, max(0.0, Nh.z)));
			}

			void main() {
				vec3 N = normalize(vOutputDirection);
				vec3 V = N; // Assume view direction equals normal for pre-filtering

				vec3 prefilteredColor = vec3(0.0);
				float totalWeight = 0.0;

				// For very low roughness, just sample the environment directly
				if (roughness < 0.001) {
					gl_FragColor = vec4(bilinearCubeUV(envMap, N, mipInt), 1.0);
					return;
				}

				// Tangent space basis for VNDF sampling
				vec3 up = abs(N.z) < 0.999 ? vec3(0.0, 0.0, 1.0) : vec3(1.0, 0.0, 0.0);
				vec3 tangent = normalize(cross(up, N));
				vec3 bitangent = cross(N, tangent);

				for(uint i = 0u; i < uint(GGX_SAMPLES); i++) {
					vec2 Xi = hammersley(i, uint(GGX_SAMPLES));

					// For PMREM, V = N, so in tangent space V is always (0, 0, 1)
					vec3 H_tangent = importanceSampleGGX_VNDF(Xi, vec3(0.0, 0.0, 1.0), roughness);

					// Transform H back to world space
					vec3 H = normalize(tangent * H_tangent.x + bitangent * H_tangent.y + N * H_tangent.z);
					vec3 L = normalize(2.0 * dot(V, H) * H - V);

					float NdotL = max(dot(N, L), 0.0);

					if(NdotL > 0.0) {
						// Sample environment at fixed mip level
						// VNDF importance sampling handles the distribution filtering
						vec3 sampleColor = bilinearCubeUV(envMap, L, mipInt);

						// Weight by NdotL for the split-sum approximation
						// VNDF PDF naturally accounts for the visible microfacet distribution
						prefilteredColor += sampleColor * NdotL;
						totalWeight += NdotL;
					}
				}

				if (totalWeight > 0.0) {
					prefilteredColor = prefilteredColor / totalWeight;
				}

				gl_FragColor = vec4(prefilteredColor, 1.0);
			}
		`,blending:Gi,depthTest:!1,depthWrite:!1})}function Sf(e,t,i){return new Pi({name:"SphericalGaussianBlur",defines:{SAMPLES:gf,CUBEUV_TEXEL_WIDTH:1/t,CUBEUV_TEXEL_HEIGHT:1/i,CUBEUV_MAX_MIP:`${e}.0`},uniforms:{envMap:{value:null},sigma:{value:0},mipInt:{value:0}},vertexShader:Tn(),fragmentShader:`

			precision highp float;
			precision highp int;

			varying vec3 vOutputDirection;

			uniform sampler2D envMap;
			uniform float sigma;
			uniform float mipInt;

			#define ENVMAP_TYPE_CUBE_UV
			#include <cube_uv_reflection_fragment>

			#define PI 3.14159265359
			#define GOLDEN_ANGLE 2.39996322973

			void main() {

				if ( sigma == 0.0 ) {

					gl_FragColor = vec4( bilinearCubeUV( envMap, vOutputDirection, mipInt ), 1.0 );
					return;

				}

				vec3 outputDirection = normalize( vOutputDirection );

				vec3 up = abs( outputDirection.z ) < 0.999 ? vec3( 0.0, 0.0, 1.0 ) : vec3( 1.0, 0.0, 0.0 );
				vec3 tangent = normalize( cross( up, outputDirection ) );
				vec3 bitangent = cross( outputDirection, tangent );

				// Truncate the kernel at three standard deviations or at the antipode.
				float thetaMax = min( 3.0 * sigma, PI );
				float truncation = 1.0 - exp( - 0.5 * thetaMax * thetaMax / ( sigma * sigma ) );

				vec3 accumColor = vec3( 0.0 );
				float accumWeight = 0.0;

				for ( int i = 0; i < SAMPLES; i ++ ) {

					// Stratified inverse-CDF sampling of the Gaussian, placed on a golden-angle spiral.
					float stratum = ( float( i ) + 0.5 ) / float( SAMPLES );
					float theta = sigma * sqrt( - 2.0 * log( 1.0 - stratum * truncation ) );
					float phi = float( i ) * GOLDEN_ANGLE;

					vec3 offset = cos( phi ) * tangent + sin( phi ) * bitangent;
					vec3 sampleDirection = cos( theta ) * outputDirection + sin( theta ) * offset;

					// Correct the planar sample density to solid angle.
					float weight = sin( theta ) / theta;

					accumColor += weight * bilinearCubeUV( envMap, sampleDirection, mipInt );
					accumWeight += weight;

				}

				gl_FragColor = vec4( accumColor / accumWeight, 1.0 );

			}
		`,blending:Gi,depthTest:!1,depthWrite:!1})}function _l(){return new Pi({name:"EquirectangularToCubeUV",uniforms:{envMap:{value:null}},vertexShader:Tn(),fragmentShader:`

			precision mediump float;
			precision mediump int;

			varying vec3 vOutputDirection;

			uniform sampler2D envMap;

			#include <common>

			void main() {

				vec3 outputDirection = normalize( vOutputDirection );
				vec2 uv = equirectUv( outputDirection );

				gl_FragColor = vec4( texture2D ( envMap, uv ).rgb, 1.0 );

			}
		`,blending:Gi,depthTest:!1,depthWrite:!1})}function Ml(){return new Pi({name:"CubemapToCubeUV",uniforms:{envMap:{value:null},flipEnvMap:{value:-1}},vertexShader:Tn(),fragmentShader:`

			precision mediump float;
			precision mediump int;

			uniform float flipEnvMap;

			varying vec3 vOutputDirection;

			uniform samplerCube envMap;

			void main() {

				gl_FragColor = textureCube( envMap, vec3( flipEnvMap * vOutputDirection.x, vOutputDirection.yz ) );

			}
		`,blending:Gi,depthTest:!1,depthWrite:!1})}function Tn(){return`

		precision mediump float;
		precision mediump int;

		attribute vec3 outputDirection;

		varying vec3 vOutputDirection;

		void main() {

			vOutputDirection = outputDirection;
			gl_Position = vec4( position, 1.0 );

		}
	`}var Wh=class extends vi{constructor(e=1,t={}){super(e,e,t),this.isWebGLCubeRenderTarget=!0;let i={width:e,height:e,depth:1},r=[i,i,i,i,i,i];this.texture=new vh(r),this._setTextureOptions(t),this.texture.isRenderTargetTexture=!0}fromEquirectangularTexture(e,t){this.texture.type=t.type,this.texture.colorSpace=t.colorSpace,this.texture.generateMipmaps=t.generateMipmaps,this.texture.minFilter=t.minFilter,this.texture.magFilter=t.magFilter;let i={uniforms:{tEquirect:{value:null}},vertexShader:`

				varying vec3 vWorldDirection;

				vec3 transformDirection( in vec3 dir, in mat4 matrix ) {

					return normalize( ( matrix * vec4( dir, 0.0 ) ).xyz );

				}

				void main() {

					vWorldDirection = transformDirection( position, modelMatrix );

					#include <begin_vertex>
					#include <project_vertex>

				}
			`,fragmentShader:`

				uniform sampler2D tEquirect;

				varying vec3 vWorldDirection;

				#include <common>

				void main() {

					vec3 direction = normalize( vWorldDirection );

					vec2 sampleUV = equirectUv( direction );

					gl_FragColor = texture2D( tEquirect, sampleUV );

				}
			`},r=new wa(5,5,5),a=new Pi({name:"CubemapFromEquirect",uniforms:Vr(i.uniforms),vertexShader:i.vertexShader,fragmentShader:i.fragmentShader,side:Xt,blending:Gi});a.uniforms.tEquirect.value=t;let n=new Lt(r,a),s=t.minFilter;return t.minFilter===or&&(t.minFilter=zt),new fd(1,10,this).update(e,n),t.minFilter=s,n.geometry.dispose(),n.material.dispose(),this}clear(e,t=!0,i=!0,r=!0){let a=e.getRenderTarget();for(let n=0;n<6;n++)e.setRenderTarget(this,n),e.clear(t,i,r);e.setRenderTarget(a)}};function yf(e){let t=new WeakMap,i=new WeakMap,r=null;function a(c,A=!1){return c==null?null:A?s(c):n(c)}function n(c){if(c&&c.isTexture){let A=c.mapping;if(A===Cn||A===Rn)if(t.has(c)){let _=t.get(c).texture;return o(_,c.mapping)}else{let _=c.image;if(_&&_.height>0){let M=new Wh(_.height);return M.fromEquirectangularTexture(e,c),t.set(c,M),c.addEventListener("dispose",h),o(M.texture,c.mapping)}else return null}}return c}function s(c){if(c&&c.isTexture){let A=c.mapping,_=A===Cn||A===Rn,M=A===cr||A===Or;if(_||M){let f=i.get(c),d=f!==void 0?f.texture.pmremVersion:0;if(c.isRenderTargetTexture&&c.pmremVersion!==d)return r===null&&(r=new no(e)),f=_?r.fromEquirectangular(c,f):r.fromCubemap(c,f),f.texture.pmremVersion=c.pmremVersion,i.set(c,f),f.texture;if(f!==void 0)return f.texture;{let w=c.image;return _&&w&&w.height>0||M&&w&&l(w)?(r===null&&(r=new no(e)),f=_?r.fromEquirectangular(c):r.fromCubemap(c),f.texture.pmremVersion=c.pmremVersion,i.set(c,f),c.addEventListener("dispose",u),f.texture):null}}}return c}function o(c,A){return A===Cn?c.mapping=cr:A===Rn&&(c.mapping=Or),c}function l(c){let A=0,_=6;for(let M=0;M<_;M++)c[M]!==void 0&&A++;return A===_}function h(c){let A=c.target;A.removeEventListener("dispose",h);let _=t.get(A);_!==void 0&&(t.delete(A),_.dispose())}function u(c){let A=c.target;A.removeEventListener("dispose",u);let _=i.get(A);_!==void 0&&(i.delete(A),_.dispose())}function p(){t=new WeakMap,i=new WeakMap,r!==null&&(r.dispose(),r=null)}return{get:a,dispose:p}}function Ef(e){let t={};function i(r){if(t[r]!==void 0)return t[r];let a=e.getExtension(r);return t[r]=a,a}return{has:function(r){return i(r)!==null},init:function(){i("EXT_color_buffer_float"),i("WEBGL_clip_cull_distance"),i("OES_texture_float_linear"),i("EXT_color_buffer_half_float"),i("WEBGL_multisampled_render_to_texture"),i("WEBGL_render_shared_exponent")},get:function(r){let a=i(r);return a===null&&Br("WebGLRenderer: "+r+" extension not supported."),a}}}function wf(e,t,i,r){let a={},n=new WeakMap;function s(p){let c=p.target;c.index!==null&&t.remove(c.index);for(let _ in c.attributes)t.remove(c.attributes[_]);c.removeEventListener("dispose",s),delete a[c.id];let A=n.get(c);A&&(t.remove(A),n.delete(c)),r.releaseStatesOfGeometry(c),c.isInstancedBufferGeometry===!0&&delete c._maxInstanceCount,i.memory.geometries--}function o(p,c){return a[c.id]===!0||(c.addEventListener("dispose",s),a[c.id]=!0,i.memory.geometries++),c}function l(p){let c=p.attributes;for(let A in c)t.update(c[A],e.ARRAY_BUFFER)}function h(p){let c=[],A=p.index,_=p.attributes.position,M=0;if(_===void 0)return;if(A!==null){let w=A.array;M=A.version;for(let b=0,x=w.length;b<x;b+=3){let E=w[b+0],T=w[b+1],C=w[b+2];c.push(E,T,T,C,C,E)}}else{let w=_.array;M=_.version;for(let b=0,x=w.length/3-1;b<x;b+=3){let E=b+0,T=b+1,C=b+2;c.push(E,T,T,C,C,E)}}let f=new(_.count>=65535?Ah:ph)(c,1);f.version=M;let d=n.get(p);d&&t.remove(d),n.set(p,f)}function u(p){let c=n.get(p);if(c){let A=p.index;A!==null&&c.version<A.version&&h(p)}else h(p);return n.get(p)}return{get:o,update:l,getWireframeAttribute:u}}function Tf(e,t,i){let r;function a(p){r=p}let n,s;function o(p){n=p.type,s=p.bytesPerElement}function l(p,c){e.drawElements(r,c,n,p*s),i.update(c,r,1)}function h(p,c,A){A!==0&&(e.drawElementsInstanced(r,c,n,p*s,A),i.update(c,r,A))}function u(p,c,A){if(A===0)return;t.get("WEBGL_multi_draw").multiDrawElementsWEBGL(r,c,0,n,p,0,A);let _=0;for(let M=0;M<A;M++)_+=c[M];i.update(_,r,1)}this.setMode=a,this.setIndex=o,this.render=l,this.renderInstances=h,this.renderMultiDraw=u}function bf(e){let t={geometries:0,textures:0},i={frame:0,calls:0,triangles:0,points:0,lines:0};function r(n,s,o){switch(i.calls++,s){case e.TRIANGLES:i.triangles+=o*(n/3);break;case e.LINES:i.lines+=o*(n/2);break;case e.LINE_STRIP:i.lines+=o*(n-1);break;case e.LINE_LOOP:i.lines+=o*n;break;case e.POINTS:i.points+=o*n;break;default:Xe("WebGLInfo: Unknown draw mode:",s);break}}function a(){i.calls=0,i.triangles=0,i.points=0,i.lines=0}return{memory:t,render:i,programs:null,autoReset:!0,reset:a,update:r}}function Cf(e,t,i){let r=new WeakMap,a=new Dt;function n(s,o,l){let h=s.morphTargetInfluences,u=o.morphAttributes.position||o.morphAttributes.normal||o.morphAttributes.color,p=u!==void 0?u.length:0,c=r.get(o);if(c===void 0||c.count!==p){let A=function(){m.dispose(),r.delete(o),o.removeEventListener("dispose",A)};c!==void 0&&c.texture.dispose();let _=o.morphAttributes.position!==void 0,M=o.morphAttributes.normal!==void 0,f=o.morphAttributes.color!==void 0,d=o.morphAttributes.position||[],w=o.morphAttributes.normal||[],b=o.morphAttributes.color||[],x=0;_===!0&&(x=1),M===!0&&(x=2),f===!0&&(x=3);let E=o.attributes.position.count*x,T=1;E>t.maxTextureSize&&(T=Math.ceil(E/t.maxTextureSize),E=t.maxTextureSize);let C=new Float32Array(E*T*4*p),m=new oh(C,E,T,p);m.type=fi,m.needsUpdate=!0;let S=x*4;for(let H=0;H<p;H++){let I=d[H],L=w[H],Q=b[H],D=E*T*4*H;for(let O=0;O<I.count;O++){let q=O*S;_===!0&&(a.fromBufferAttribute(I,O),C[D+q+0]=a.x,C[D+q+1]=a.y,C[D+q+2]=a.z,C[D+q+3]=0),M===!0&&(a.fromBufferAttribute(L,O),C[D+q+4]=a.x,C[D+q+5]=a.y,C[D+q+6]=a.z,C[D+q+7]=0),f===!0&&(a.fromBufferAttribute(Q,O),C[D+q+8]=a.x,C[D+q+9]=a.y,C[D+q+10]=a.z,C[D+q+11]=Q.itemSize===4?a.w:1)}}c={count:p,texture:m,size:new _e(E,T)},r.set(o,c),o.addEventListener("dispose",A)}if(s.isInstancedMesh===!0&&s.morphTexture!==null)l.getUniforms().setValue(e,"morphTexture",s.morphTexture,i);else{let A=0;for(let M=0;M<h.length;M++)A+=h[M];let _=o.morphTargetsRelative?1:1-A;l.getUniforms().setValue(e,"morphTargetBaseInfluence",_),l.getUniforms().setValue(e,"morphTargetInfluences",h)}l.getUniforms().setValue(e,"morphTargetsTexture",c.texture,i),l.getUniforms().setValue(e,"morphTargetsTextureSize",c.size)}return{update:n}}function Rf(e,t,i,r,a){let n=new WeakMap;function s(h){let u=a.render.frame,p=h.geometry,c=t.get(h,p);if(n.get(c)!==u&&(t.update(c),n.set(c,u)),h.isInstancedMesh&&(h.hasEventListener("dispose",l)===!1&&h.addEventListener("dispose",l),n.get(h)!==u&&(i.update(h.instanceMatrix,e.ARRAY_BUFFER),h.instanceColor!==null&&i.update(h.instanceColor,e.ARRAY_BUFFER),n.set(h,u))),h.isSkinnedMesh){let A=h.skeleton;n.get(A)!==u&&(A.update(),n.set(A,u))}return c}function o(){n=new WeakMap}function l(h){let u=h.target;u.removeEventListener("dispose",l),r.releaseStatesOfObject(u),i.remove(u.instanceMatrix),u.instanceColor!==null&&i.remove(u.instanceColor)}return{update:s,dispose:o}}var Pf={[kl]:"LINEAR_TONE_MAPPING",[Wl]:"REINHARD_TONE_MAPPING",[Ql]:"CINEON_TONE_MAPPING",[Xl]:"ACES_FILMIC_TONE_MAPPING",[Yl]:"AGX_TONE_MAPPING",[ho]:"NEUTRAL_TONE_MAPPING",[jl]:"CUSTOM_TONE_MAPPING"};function Df(e,t,i,r,a,n){let s=new vi(t,i,{type:e,depthBuffer:a,stencilBuffer:n,samples:r?4:0,storeMultisampledDepthBuffer:!1,storeMultisampledStencilBuffer:!1,resolveDepthBuffer:!1,resolveStencilBuffer:!1}),o=null,l=null,h=new Jt;h.setAttribute("position",new St([-1,3,0,-1,-1,0,3,-1,0],3)),h.setAttribute("uv",new St([0,2,0,0,2,0],2));let u=new Yu({uniforms:{tDiffuse:{value:null}},vertexShader:`
			precision highp float;

			uniform mat4 modelViewMatrix;
			uniform mat4 projectionMatrix;

			attribute vec3 position;
			attribute vec2 uv;

			varying vec2 vUv;

			void main() {
				vUv = uv;
				gl_Position = projectionMatrix * modelViewMatrix * vec4( position, 1.0 );
			}`,fragmentShader:`
			precision highp float;

			uniform sampler2D tDiffuse;

			varying vec2 vUv;

			#include <tonemapping_pars_fragment>
			#include <colorspace_pars_fragment>

			void main() {
				gl_FragColor = texture2D( tDiffuse, vUv );

				#ifdef LINEAR_TONE_MAPPING
					gl_FragColor.rgb = LinearToneMapping( gl_FragColor.rgb );
				#elif defined( REINHARD_TONE_MAPPING )
					gl_FragColor.rgb = ReinhardToneMapping( gl_FragColor.rgb );
				#elif defined( CINEON_TONE_MAPPING )
					gl_FragColor.rgb = CineonToneMapping( gl_FragColor.rgb );
				#elif defined( ACES_FILMIC_TONE_MAPPING )
					gl_FragColor.rgb = ACESFilmicToneMapping( gl_FragColor.rgb );
				#elif defined( AGX_TONE_MAPPING )
					gl_FragColor.rgb = AgXToneMapping( gl_FragColor.rgb );
				#elif defined( NEUTRAL_TONE_MAPPING )
					gl_FragColor.rgb = NeutralToneMapping( gl_FragColor.rgb );
				#elif defined( CUSTOM_TONE_MAPPING )
					gl_FragColor.rgb = CustomToneMapping( gl_FragColor.rgb );
				#endif

				#ifdef SRGB_TRANSFER
					gl_FragColor = sRGBTransferOETF( gl_FragColor );
				#endif
			}`,depthTest:!1,depthWrite:!1}),p=new Lt(h,u),c=new Eo(-1,1,1,-1,0,1),A=null,_=null,M=!1,f,d=null,w=[],b=!1;this.setSize=function(x,E){s.setSize(x,E),o!==null&&o.setSize(x,E),l!==null&&l.setSize(x,E);for(let T=0;T<w.length;T++){let C=w[T];C.setSize&&C.setSize(x,E)}},this.setEffects=function(x){w=x,b=w.length>0&&w[0].isRenderPass===!0;let E=s.width,T=s.height;w.length>0&&o===null&&(o=new vi(E,T,{type:Ri,depthBuffer:!1,stencilBuffer:!1}),l=new vi(E,T,{type:Ri,depthBuffer:!1,stencilBuffer:!1}));for(let C=0;C<w.length;C++){let m=w[C];m.setSize&&m.setSize(E,T)}},this.begin=function(x,E){if(M||x.toneMapping===gi&&w.length===0)return!1;if(d=E,E!==null){let T=E.width,C=E.height;(s.width!==T||s.height!==C)&&this.setSize(T,C)}return b===!1&&x.setRenderTarget(s),f=x.toneMapping,x.toneMapping=gi,!0},this.hasRenderPass=function(){return b},this.end=function(x,E){x.toneMapping=f,M=!0;let T=s,C=o;for(let m=0;m<w.length;m++){let S=w[m];S.enabled!==!1&&(S.render(x,C,T,E),S.needsSwap!==!1&&(T=C,C=C===o?l:o))}if(A!==x.outputColorSpace||_!==x.toneMapping){A=x.outputColorSpace,_=x.toneMapping,u.defines={},dt.getTransfer(A)===_t&&(u.defines.SRGB_TRANSFER="");let m=Pf[_];m&&(u.defines[m]=""),u.needsUpdate=!0}u.uniforms.tDiffuse.value=T.texture,x.setRenderTarget(d),x.render(p,c),d=null,M=!1},this.isCompositing=function(){return M},this.dispose=function(){s.dispose(),o!==null&&o.dispose(),l!==null&&l.dispose(),h.dispose(),u.dispose()}}var Qh=new li,so=new _a(1,1),Xh=new oh,jh=new kc,Yh=new vh,xl=[],Sl=[],yl=new Float32Array(16),El=new Float32Array(9),wl=new Float32Array(4);function Wr(e,t,i){let r=e[0];if(r<=0||r>0)return e;let a=t*i,n=xl[a];if(n===void 0&&(n=new Float32Array(a),xl[a]=n),t!==0){r.toArray(n,0);for(let s=1,o=0;s!==t;++s)o+=i,e[s].toArray(n,o)}return n}function Nt(e,t){if(e.length!==t.length)return!1;for(let i=0,r=e.length;i<r;i++)if(e[i]!==t[i])return!1;return!0}function Ut(e,t){for(let i=0,r=t.length;i<r;i++)e[i]=t[i]}function bn(e,t){let i=Sl[t];i===void 0&&(i=new Int32Array(t),Sl[t]=i);for(let r=0;r!==t;++r)i[r]=e.allocateTextureUnit();return i}function If(e,t){let i=this.cache;i[0]!==t&&(e.uniform1f(this.addr,t),i[0]=t)}function Lf(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y)&&(e.uniform2f(this.addr,t.x,t.y),i[0]=t.x,i[1]=t.y);else{if(Nt(i,t))return;e.uniform2fv(this.addr,t),Ut(i,t)}}function Nf(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z)&&(e.uniform3f(this.addr,t.x,t.y,t.z),i[0]=t.x,i[1]=t.y,i[2]=t.z);else if(t.r!==void 0)(i[0]!==t.r||i[1]!==t.g||i[2]!==t.b)&&(e.uniform3f(this.addr,t.r,t.g,t.b),i[0]=t.r,i[1]=t.g,i[2]=t.b);else{if(Nt(i,t))return;e.uniform3fv(this.addr,t),Ut(i,t)}}function Uf(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z||i[3]!==t.w)&&(e.uniform4f(this.addr,t.x,t.y,t.z,t.w),i[0]=t.x,i[1]=t.y,i[2]=t.z,i[3]=t.w);else{if(Nt(i,t))return;e.uniform4fv(this.addr,t),Ut(i,t)}}function Bf(e,t){let i=this.cache,r=t.elements;if(r===void 0){if(Nt(i,t))return;e.uniformMatrix2fv(this.addr,!1,t),Ut(i,t)}else{if(Nt(i,r))return;wl.set(r),e.uniformMatrix2fv(this.addr,!1,wl),Ut(i,r)}}function Ff(e,t){let i=this.cache,r=t.elements;if(r===void 0){if(Nt(i,t))return;e.uniformMatrix3fv(this.addr,!1,t),Ut(i,t)}else{if(Nt(i,r))return;El.set(r),e.uniformMatrix3fv(this.addr,!1,El),Ut(i,r)}}function Of(e,t){let i=this.cache,r=t.elements;if(r===void 0){if(Nt(i,t))return;e.uniformMatrix4fv(this.addr,!1,t),Ut(i,t)}else{if(Nt(i,r))return;yl.set(r),e.uniformMatrix4fv(this.addr,!1,yl),Ut(i,r)}}function Hf(e,t){let i=this.cache;i[0]!==t&&(e.uniform1i(this.addr,t),i[0]=t)}function zf(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y)&&(e.uniform2i(this.addr,t.x,t.y),i[0]=t.x,i[1]=t.y);else{if(Nt(i,t))return;e.uniform2iv(this.addr,t),Ut(i,t)}}function Gf(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z)&&(e.uniform3i(this.addr,t.x,t.y,t.z),i[0]=t.x,i[1]=t.y,i[2]=t.z);else{if(Nt(i,t))return;e.uniform3iv(this.addr,t),Ut(i,t)}}function Vf(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z||i[3]!==t.w)&&(e.uniform4i(this.addr,t.x,t.y,t.z,t.w),i[0]=t.x,i[1]=t.y,i[2]=t.z,i[3]=t.w);else{if(Nt(i,t))return;e.uniform4iv(this.addr,t),Ut(i,t)}}function kf(e,t){let i=this.cache;i[0]!==t&&(e.uniform1ui(this.addr,t),i[0]=t)}function Wf(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y)&&(e.uniform2ui(this.addr,t.x,t.y),i[0]=t.x,i[1]=t.y);else{if(Nt(i,t))return;e.uniform2uiv(this.addr,t),Ut(i,t)}}function Qf(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z)&&(e.uniform3ui(this.addr,t.x,t.y,t.z),i[0]=t.x,i[1]=t.y,i[2]=t.z);else{if(Nt(i,t))return;e.uniform3uiv(this.addr,t),Ut(i,t)}}function Xf(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z||i[3]!==t.w)&&(e.uniform4ui(this.addr,t.x,t.y,t.z,t.w),i[0]=t.x,i[1]=t.y,i[2]=t.z,i[3]=t.w);else{if(Nt(i,t))return;e.uniform4uiv(this.addr,t),Ut(i,t)}}function jf(e,t,i){let r=this.cache,a=i.allocateTextureUnit();r[0]!==a&&(e.uniform1i(this.addr,a),r[0]=a);let n;this.type===e.SAMPLER_2D_SHADOW?(so.compareFunction=i.isReversedDepthBuffer()?_o:vo,n=so):n=Qh,i.setTexture2D(t||n,a)}function Yf(e,t,i){let r=this.cache,a=i.allocateTextureUnit();r[0]!==a&&(e.uniform1i(this.addr,a),r[0]=a),i.setTexture3D(t||jh,a)}function Kf(e,t,i){let r=this.cache,a=i.allocateTextureUnit();r[0]!==a&&(e.uniform1i(this.addr,a),r[0]=a),i.setTextureCube(t||Yh,a)}function Jf(e,t,i){let r=this.cache,a=i.allocateTextureUnit();r[0]!==a&&(e.uniform1i(this.addr,a),r[0]=a),i.setTexture2DArray(t||Xh,a)}function qf(e){switch(e){case 5126:return If;case 35664:return Lf;case 35665:return Nf;case 35666:return Uf;case 35674:return Bf;case 35675:return Ff;case 35676:return Of;case 5124:case 35670:return Hf;case 35667:case 35671:return zf;case 35668:case 35672:return Gf;case 35669:case 35673:return Vf;case 5125:return kf;case 36294:return Wf;case 36295:return Qf;case 36296:return Xf;case 35678:case 36198:case 36298:case 36306:case 35682:return jf;case 35679:case 36299:case 36307:return Yf;case 35680:case 36300:case 36308:case 36293:return Kf;case 36289:case 36303:case 36311:case 36292:return Jf}}function Zf(e,t){e.uniform1fv(this.addr,t)}function $f(e,t){let i=Wr(t,this.size,2);e.uniform2fv(this.addr,i)}function em(e,t){let i=Wr(t,this.size,3);e.uniform3fv(this.addr,i)}function tm(e,t){let i=Wr(t,this.size,4);e.uniform4fv(this.addr,i)}function im(e,t){let i=Wr(t,this.size,4);e.uniformMatrix2fv(this.addr,!1,i)}function rm(e,t){let i=Wr(t,this.size,9);e.uniformMatrix3fv(this.addr,!1,i)}function am(e,t){let i=Wr(t,this.size,16);e.uniformMatrix4fv(this.addr,!1,i)}function nm(e,t){e.uniform1iv(this.addr,t)}function sm(e,t){e.uniform2iv(this.addr,t)}function om(e,t){e.uniform3iv(this.addr,t)}function lm(e,t){e.uniform4iv(this.addr,t)}function hm(e,t){e.uniform1uiv(this.addr,t)}function cm(e,t){e.uniform2uiv(this.addr,t)}function um(e,t){e.uniform3uiv(this.addr,t)}function dm(e,t){e.uniform4uiv(this.addr,t)}function pm(e,t,i){let r=this.cache,a=t.length,n=bn(i,a);Nt(r,n)||(e.uniform1iv(this.addr,n),Ut(r,n));let s;this.type===e.SAMPLER_2D_SHADOW?s=so:s=Qh;for(let o=0;o!==a;++o)i.setTexture2D(t[o]||s,n[o])}function Am(e,t,i){let r=this.cache,a=t.length,n=bn(i,a);Nt(r,n)||(e.uniform1iv(this.addr,n),Ut(r,n));for(let s=0;s!==a;++s)i.setTexture3D(t[s]||jh,n[s])}function fm(e,t,i){let r=this.cache,a=t.length,n=bn(i,a);Nt(r,n)||(e.uniform1iv(this.addr,n),Ut(r,n));for(let s=0;s!==a;++s)i.setTextureCube(t[s]||Yh,n[s])}function mm(e,t,i){let r=this.cache,a=t.length,n=bn(i,a);Nt(r,n)||(e.uniform1iv(this.addr,n),Ut(r,n));for(let s=0;s!==a;++s)i.setTexture2DArray(t[s]||Xh,n[s])}function gm(e){switch(e){case 5126:return Zf;case 35664:return $f;case 35665:return em;case 35666:return tm;case 35674:return im;case 35675:return rm;case 35676:return am;case 5124:case 35670:return nm;case 35667:case 35671:return sm;case 35668:case 35672:return om;case 35669:case 35673:return lm;case 5125:return hm;case 36294:return cm;case 36295:return um;case 36296:return dm;case 35678:case 36198:case 36298:case 36306:case 35682:return pm;case 35679:case 36299:case 36307:return Am;case 35680:case 36300:case 36308:case 36293:return fm;case 36289:case 36303:case 36311:case 36292:return mm}}var vm=class{constructor(e,t,i){this.id=e,this.addr=i,this.cache=[],this.type=t.type,this.setValue=qf(t.type)}},_m=class{constructor(e,t,i){this.id=e,this.addr=i,this.cache=[],this.type=t.type,this.size=t.size,this.setValue=gm(t.type)}},Mm=class{constructor(e){this.id=e,this.seq=[],this.map={}}setValue(e,t,i){let r=this.seq;for(let a=0,n=r.length;a!==n;++a){let s=r[a];s.setValue(e,t[s.id],i)}}},us=/(\w+)(\])?(\[|\.)?/g;function Tl(e,t){e.seq.push(t),e.map[t.id]=t}function xm(e,t,i){let r=e.name,a=r.length;for(us.lastIndex=0;;){let n=us.exec(r),s=us.lastIndex,o=n[1],l=n[2]==="]",h=n[3];if(l&&(o=o|0),h===void 0||h==="["&&s+2===a){Tl(i,h===void 0?new vm(o,e,t):new _m(o,e,t));break}else{let u=i.map[o];u===void 0&&(u=new Mm(o),Tl(i,u)),i=u}}}var mn=class{constructor(e,t){this.seq=[],this.map={};let i=e.getProgramParameter(t,e.ACTIVE_UNIFORMS);for(let n=0;n<i;++n){let s=e.getActiveUniform(t,n),o=e.getUniformLocation(t,s.name);xm(s,o,this)}let r=[],a=[];for(let n of this.seq)n.type===e.SAMPLER_2D_SHADOW||n.type===e.SAMPLER_CUBE_SHADOW||n.type===e.SAMPLER_2D_ARRAY_SHADOW?r.push(n):a.push(n);r.length>0&&(this.seq=r.concat(a))}setValue(e,t,i,r){let a=this.map[t];a!==void 0&&a.setValue(e,i,r)}setOptional(e,t,i){let r=t[i];r!==void 0&&this.setValue(e,i,r)}static upload(e,t,i,r){for(let a=0,n=t.length;a!==n;++a){let s=t[a],o=i[s.id];o.needsUpdate!==!1&&s.setValue(e,o.value,r)}}static seqWithValue(e,t){let i=[];for(let r=0,a=e.length;r!==a;++r){let n=e[r];n.id in t&&i.push(n)}return i}};function bl(e,t,i){let r=e.createShader(t);return e.shaderSource(r,i),e.compileShader(r),r}var Sm=37297,ym=0;function Em(e,t){let i=e.split(`
`),r=[],a=Math.max(t-6,0),n=Math.min(t+6,i.length);for(let s=a;s<n;s++){let o=s+1;r.push(`${o===t?">":" "} ${o}: ${i[s]}`)}return r.join(`
`)}var Cl=new et;function wm(e){dt._getMatrix(Cl,dt.workingColorSpace,e);let t=`mat3( ${Cl.elements.map(i=>i.toFixed(4))} )`;switch(dt.getTransfer(e)){case xn:return[t,"LinearTransferOETF"];case _t:return[t,"sRGBTransferOETF"];default:return Qe("WebGLProgram: Unsupported color space: ",e),[t,"LinearTransferOETF"]}}function Rl(e,t,i){let r=e.getShaderParameter(t,e.COMPILE_STATUS),a=(e.getShaderInfoLog(t)||"").trim();if(r&&a==="")return"";let n=/ERROR: 0:(\d+)/.exec(a);if(n){let s=parseInt(n[1]);return i.toUpperCase()+`

`+a+`

`+Em(e.getShaderSource(t),s)}else return a}function Tm(e,t){let i=wm(t);return[`vec4 ${e}( vec4 value ) {`,`	return ${i[1]}( vec4( value.rgb * ${i[0]}, value.a ) );`,"}"].join(`
`)}var bm={[kl]:"Linear",[Wl]:"Reinhard",[Ql]:"Cineon",[Xl]:"ACESFilmic",[Yl]:"AgX",[ho]:"Neutral",[jl]:"Custom"};function Cm(e,t){let i=bm[t];return i===void 0?(Qe("WebGLProgram: Unsupported toneMapping:",t),"vec3 "+e+"( vec3 color ) { return LinearToneMapping( color ); }"):"vec3 "+e+"( vec3 color ) { return "+i+"ToneMapping( color ); }"}var an=new F;function Rm(){dt.getLuminanceCoefficients(an);let e=an.x.toFixed(4),t=an.y.toFixed(4),i=an.z.toFixed(4);return["float luminance( const in vec3 rgb ) {",`	const vec3 weights = vec3( ${e}, ${t}, ${i} );`,"	return dot( weights, rgb );","}"].join(`
`)}function Pm(e){return[e.extensionClipCullDistance?"#extension GL_ANGLE_clip_cull_distance : require":"",e.extensionMultiDraw?"#extension GL_ANGLE_multi_draw : require":""].filter(oa).join(`
`)}function Dm(e){let t=[];for(let i in e){let r=e[i];r!==!1&&t.push("#define "+i+" "+r)}return t.join(`
`)}function Im(e,t){let i={},r=e.getProgramParameter(t,e.ACTIVE_ATTRIBUTES);for(let a=0;a<r;a++){let n=e.getActiveAttrib(t,a),s=n.name,o=1;n.type===e.FLOAT_MAT2&&(o=2),n.type===e.FLOAT_MAT3&&(o=3),n.type===e.FLOAT_MAT4&&(o=4),i[s]={type:n.type,location:e.getAttribLocation(t,s),locationSize:o}}return i}function oa(e){return e!==""}function Pl(e,t){let i=t.numSpotLightShadows+t.numSpotLightMaps-t.numSpotLightShadowsWithMaps;return e.replace(/NUM_SUN_LIGHTS/g,t.numSunLights).replace(/NUM_DIR_LIGHTS/g,t.numDirLights).replace(/NUM_SPOT_LIGHTS/g,t.numSpotLights).replace(/NUM_SPOT_LIGHT_MAPS/g,t.numSpotLightMaps).replace(/NUM_SPOT_LIGHT_COORDS/g,i).replace(/NUM_RECT_AREA_LIGHTS/g,t.numRectAreaLights).replace(/NUM_POINT_LIGHTS/g,t.numPointLights).replace(/NUM_HEMI_LIGHTS/g,t.numHemiLights).replace(/NUM_SUN_LIGHT_SHADOWS/g,t.numSunLightShadows).replace(/NUM_DIR_LIGHT_SHADOWS/g,t.numDirLightShadows).replace(/NUM_SPOT_LIGHT_SHADOWS_WITH_MAPS/g,t.numSpotLightShadowsWithMaps).replace(/NUM_SPOT_LIGHT_SHADOWS/g,t.numSpotLightShadows).replace(/NUM_POINT_LIGHT_SHADOWS/g,t.numPointLightShadows)}function Dl(e,t){return e.replace(/NUM_CLIPPING_PLANES/g,t.numClippingPlanes).replace(/UNION_CLIPPING_PLANES/g,t.numClippingPlanes-t.numClipIntersection)}var Lm=/^[ \t]*#include +<([\w\d./]+)>/gm;function oo(e){return e.replace(Lm,Um)}var Nm=new Map;function Um(e,t){let i=rt[t];if(i===void 0){let r=Nm.get(t);if(r!==void 0)i=rt[r],Qe('WebGLRenderer: Shader chunk "%s" has been deprecated. Use "%s" instead.',t,r);else throw new Error("THREE.WebGLProgram: Can not resolve #include <"+t+">")}return oo(i)}var Bm=/#pragma unroll_loop_start\s+for\s*\(\s*int\s+i\s*=\s*(\d+)\s*;\s*i\s*<\s*(\d+)\s*;\s*i\s*\+\+\s*\)\s*{([\s\S]+?)}\s+#pragma unroll_loop_end/g;function Il(e){return e.replace(Bm,Fm)}function Fm(e,t,i,r){let a="";for(let n=parseInt(t);n<parseInt(i);n++)a+=r.replace(/\[\s*i\s*\]/g,"[ "+n+" ]").replace(/UNROLLED_LOOP_INDEX/g,n);return a}function Ll(e){let t=`precision ${e.precision} float;
	precision ${e.precision} int;
	precision ${e.precision} sampler2D;
	precision ${e.precision} samplerCube;
	precision ${e.precision} sampler3D;
	precision ${e.precision} sampler2DArray;
	precision ${e.precision} sampler2DShadow;
	precision ${e.precision} samplerCubeShadow;
	precision ${e.precision} sampler2DArrayShadow;
	precision ${e.precision} isampler2D;
	precision ${e.precision} isampler3D;
	precision ${e.precision} isamplerCube;
	precision ${e.precision} isampler2DArray;
	precision ${e.precision} usampler2D;
	precision ${e.precision} usampler3D;
	precision ${e.precision} usamplerCube;
	precision ${e.precision} usampler2DArray;
	`;return e.precision==="highp"?t+=`
#define HIGH_PRECISION`:e.precision==="mediump"?t+=`
#define MEDIUM_PRECISION`:e.precision==="lowp"&&(t+=`
#define LOW_PRECISION`),t}var Om={[ha]:"SHADOWMAP_TYPE_PCF",[na]:"SHADOWMAP_TYPE_VSM"};function Hm(e){return Om[e.shadowMapType]||"SHADOWMAP_TYPE_BASIC"}var zm={[cr]:"ENVMAP_TYPE_CUBE",[Or]:"ENVMAP_TYPE_CUBE",[wn]:"ENVMAP_TYPE_CUBE_UV"};function Gm(e){return e.envMap===!1?"ENVMAP_TYPE_CUBE":zm[e.envMapMode]||"ENVMAP_TYPE_CUBE"}var Vm={[Or]:"ENVMAP_MODE_REFRACTION"};function km(e){return e.envMap===!1?"ENVMAP_MODE_REFLECTION":Vm[e.envMapMode]||"ENVMAP_MODE_REFLECTION"}var Wm={[Vl]:"ENVMAP_BLENDING_MULTIPLY",[_c]:"ENVMAP_BLENDING_MIX",[Mc]:"ENVMAP_BLENDING_ADD"};function Qm(e){return e.envMap===!1?"ENVMAP_BLENDING_NONE":Wm[e.combine]||"ENVMAP_BLENDING_NONE"}function Xm(e){let t=e.envMapCubeUVHeight;if(t===null)return null;let i=Math.log2(t)-2,r=1/t;return{texelWidth:1/(3*Math.max(Math.pow(2,i),112)),texelHeight:r,maxMip:i}}function jm(e,t,i,r){let a=e.getContext(),n=i.defines,s=i.vertexShader,o=i.fragmentShader,l=Hm(i),h=Gm(i),u=km(i),p=Qm(i),c=Xm(i),A=Pm(i),_=Dm(n),M=a.createProgram(),f,d,w=i.glslVersion?"#version "+i.glslVersion+`
`:"";i.isRawShaderMaterial?(f=["#define SHADER_TYPE "+i.shaderType,"#define SHADER_NAME "+i.shaderName,_].filter(oa).join(`
`),f.length>0&&(f+=`
`),d=["#define SHADER_TYPE "+i.shaderType,"#define SHADER_NAME "+i.shaderName,_].filter(oa).join(`
`),d.length>0&&(d+=`
`)):(f=[Ll(i),"#define SHADER_TYPE "+i.shaderType,"#define SHADER_NAME "+i.shaderName,_,i.extensionClipCullDistance?"#define USE_CLIP_DISTANCE":"",i.batching?"#define USE_BATCHING":"",i.batchingColor?"#define USE_BATCHING_COLOR":"",i.instancing?"#define USE_INSTANCING":"",i.instancingColor?"#define USE_INSTANCING_COLOR":"",i.instancingMorph?"#define USE_INSTANCING_MORPH":"",i.useFog&&i.fog?"#define USE_FOG":"",i.useFog&&i.fogExp2?"#define FOG_EXP2":"",i.map?"#define USE_MAP":"",i.envMap?"#define USE_ENVMAP":"",i.envMap?"#define "+u:"",i.lightMap?"#define USE_LIGHTMAP":"",i.aoMap?"#define USE_AOMAP":"",i.bumpMap?"#define USE_BUMPMAP":"",i.normalMap?"#define USE_NORMALMAP":"",i.normalMapObjectSpace?"#define USE_NORMALMAP_OBJECTSPACE":"",i.normalMapTangentSpace?"#define USE_NORMALMAP_TANGENTSPACE":"",i.displacementMap?"#define USE_DISPLACEMENTMAP":"",i.emissiveMap?"#define USE_EMISSIVEMAP":"",i.anisotropy?"#define USE_ANISOTROPY":"",i.anisotropyMap?"#define USE_ANISOTROPYMAP":"",i.clearcoatMap?"#define USE_CLEARCOATMAP":"",i.clearcoatRoughnessMap?"#define USE_CLEARCOAT_ROUGHNESSMAP":"",i.clearcoatNormalMap?"#define USE_CLEARCOAT_NORMALMAP":"",i.iridescenceMap?"#define USE_IRIDESCENCEMAP":"",i.iridescenceThicknessMap?"#define USE_IRIDESCENCE_THICKNESSMAP":"",i.specularMap?"#define USE_SPECULARMAP":"",i.specularColorMap?"#define USE_SPECULAR_COLORMAP":"",i.specularIntensityMap?"#define USE_SPECULAR_INTENSITYMAP":"",i.roughnessMap?"#define USE_ROUGHNESSMAP":"",i.metalnessMap?"#define USE_METALNESSMAP":"",i.alphaMap?"#define USE_ALPHAMAP":"",i.alphaHash?"#define USE_ALPHAHASH":"",i.transmission?"#define USE_TRANSMISSION":"",i.transmissionMap?"#define USE_TRANSMISSIONMAP":"",i.thicknessMap?"#define USE_THICKNESSMAP":"",i.sheenColorMap?"#define USE_SHEEN_COLORMAP":"",i.sheenRoughnessMap?"#define USE_SHEEN_ROUGHNESSMAP":"",i.mapUv?"#define MAP_UV "+i.mapUv:"",i.alphaMapUv?"#define ALPHAMAP_UV "+i.alphaMapUv:"",i.lightMapUv?"#define LIGHTMAP_UV "+i.lightMapUv:"",i.aoMapUv?"#define AOMAP_UV "+i.aoMapUv:"",i.emissiveMapUv?"#define EMISSIVEMAP_UV "+i.emissiveMapUv:"",i.bumpMapUv?"#define BUMPMAP_UV "+i.bumpMapUv:"",i.normalMapUv?"#define NORMALMAP_UV "+i.normalMapUv:"",i.displacementMapUv?"#define DISPLACEMENTMAP_UV "+i.displacementMapUv:"",i.metalnessMapUv?"#define METALNESSMAP_UV "+i.metalnessMapUv:"",i.roughnessMapUv?"#define ROUGHNESSMAP_UV "+i.roughnessMapUv:"",i.anisotropyMapUv?"#define ANISOTROPYMAP_UV "+i.anisotropyMapUv:"",i.clearcoatMapUv?"#define CLEARCOATMAP_UV "+i.clearcoatMapUv:"",i.clearcoatNormalMapUv?"#define CLEARCOAT_NORMALMAP_UV "+i.clearcoatNormalMapUv:"",i.clearcoatRoughnessMapUv?"#define CLEARCOAT_ROUGHNESSMAP_UV "+i.clearcoatRoughnessMapUv:"",i.iridescenceMapUv?"#define IRIDESCENCEMAP_UV "+i.iridescenceMapUv:"",i.iridescenceThicknessMapUv?"#define IRIDESCENCE_THICKNESSMAP_UV "+i.iridescenceThicknessMapUv:"",i.sheenColorMapUv?"#define SHEEN_COLORMAP_UV "+i.sheenColorMapUv:"",i.sheenRoughnessMapUv?"#define SHEEN_ROUGHNESSMAP_UV "+i.sheenRoughnessMapUv:"",i.specularMapUv?"#define SPECULARMAP_UV "+i.specularMapUv:"",i.specularColorMapUv?"#define SPECULAR_COLORMAP_UV "+i.specularColorMapUv:"",i.specularIntensityMapUv?"#define SPECULAR_INTENSITYMAP_UV "+i.specularIntensityMapUv:"",i.transmissionMapUv?"#define TRANSMISSIONMAP_UV "+i.transmissionMapUv:"",i.thicknessMapUv?"#define THICKNESSMAP_UV "+i.thicknessMapUv:"",i.vertexTangents&&i.flatShading===!1?"#define USE_TANGENT":"",i.vertexNormals?"#define HAS_NORMAL":"",i.vertexColors?"#define USE_COLOR":"",i.vertexAlphas?"#define USE_COLOR_ALPHA":"",i.vertexUv1s?"#define USE_UV1":"",i.vertexUv2s?"#define USE_UV2":"",i.vertexUv3s?"#define USE_UV3":"",i.pointsUvs?"#define USE_POINTS_UV":"",i.flatShading?"#define FLAT_SHADED":"",i.skinning?"#define USE_SKINNING":"",i.morphTargets?"#define USE_MORPHTARGETS":"",i.morphNormals&&i.flatShading===!1?"#define USE_MORPHNORMALS":"",i.morphColors?"#define USE_MORPHCOLORS":"",i.morphTargetsCount>0?"#define MORPHTARGETS_TEXTURE_STRIDE "+i.morphTextureStride:"",i.morphTargetsCount>0?"#define MORPHTARGETS_COUNT "+i.morphTargetsCount:"",i.doubleSided?"#define DOUBLE_SIDED":"",i.flipSided?"#define FLIP_SIDED":"",i.shadowMapEnabled?"#define USE_SHADOWMAP":"",i.shadowMapEnabled?"#define "+l:"",i.sizeAttenuation?"#define USE_SIZEATTENUATION":"",i.numLightProbes>0?"#define USE_LIGHT_PROBES":"",i.logarithmicDepthBuffer?"#define USE_LOGARITHMIC_DEPTH_BUFFER":"",i.reversedDepthBuffer?"#define USE_REVERSED_DEPTH_BUFFER":"","uniform mat4 modelMatrix;","uniform mat4 modelViewMatrix;","uniform mat4 projectionMatrix;","uniform mat4 viewMatrix;","uniform mat3 normalMatrix;","uniform vec3 cameraPosition;","uniform bool isOrthographic;","#ifdef USE_INSTANCING","	attribute mat4 instanceMatrix;","#endif","#ifdef USE_INSTANCING_COLOR","	attribute vec3 instanceColor;","#endif","#ifdef USE_INSTANCING_MORPH","	uniform sampler2D morphTexture;","#endif","attribute vec3 position;","attribute vec3 normal;","attribute vec2 uv;","#ifdef USE_UV1","	attribute vec2 uv1;","#endif","#ifdef USE_UV2","	attribute vec2 uv2;","#endif","#ifdef USE_UV3","	attribute vec2 uv3;","#endif","#ifdef USE_TANGENT","	attribute vec4 tangent;","#endif","#if defined( USE_COLOR_ALPHA )","	attribute vec4 color;","#elif defined( USE_COLOR )","	attribute vec3 color;","#endif","#ifdef USE_SKINNING","	attribute vec4 skinIndex;","	attribute vec4 skinWeight;","#endif",`
`].filter(oa).join(`
`),d=[Ll(i),"#define SHADER_TYPE "+i.shaderType,"#define SHADER_NAME "+i.shaderName,_,i.useFog&&i.fog?"#define USE_FOG":"",i.useFog&&i.fogExp2?"#define FOG_EXP2":"",i.alphaToCoverage?"#define ALPHA_TO_COVERAGE":"",i.map?"#define USE_MAP":"",i.matcap?"#define USE_MATCAP":"",i.envMap?"#define USE_ENVMAP":"",i.envMap?"#define "+h:"",i.envMap?"#define "+u:"",i.envMap?"#define "+p:"",c?"#define CUBEUV_TEXEL_WIDTH "+c.texelWidth:"",c?"#define CUBEUV_TEXEL_HEIGHT "+c.texelHeight:"",c?"#define CUBEUV_MAX_MIP "+c.maxMip+".0":"",i.lightMap?"#define USE_LIGHTMAP":"",i.aoMap?"#define USE_AOMAP":"",i.bumpMap?"#define USE_BUMPMAP":"",i.normalMap?"#define USE_NORMALMAP":"",i.normalMapObjectSpace?"#define USE_NORMALMAP_OBJECTSPACE":"",i.normalMapTangentSpace?"#define USE_NORMALMAP_TANGENTSPACE":"",i.packedNormalMap?"#define USE_PACKED_NORMALMAP":"",i.emissiveMap?"#define USE_EMISSIVEMAP":"",i.anisotropy?"#define USE_ANISOTROPY":"",i.anisotropyMap?"#define USE_ANISOTROPYMAP":"",i.clearcoat?"#define USE_CLEARCOAT":"",i.clearcoatMap?"#define USE_CLEARCOATMAP":"",i.clearcoatRoughnessMap?"#define USE_CLEARCOAT_ROUGHNESSMAP":"",i.clearcoatNormalMap?"#define USE_CLEARCOAT_NORMALMAP":"",i.dispersion?"#define USE_DISPERSION":"",i.retroreflection?"#define USE_RETROREFLECTION":"",i.iridescence?"#define USE_IRIDESCENCE":"",i.iridescenceMap?"#define USE_IRIDESCENCEMAP":"",i.iridescenceThicknessMap?"#define USE_IRIDESCENCE_THICKNESSMAP":"",i.specularMap?"#define USE_SPECULARMAP":"",i.specularColorMap?"#define USE_SPECULAR_COLORMAP":"",i.specularIntensityMap?"#define USE_SPECULAR_INTENSITYMAP":"",i.roughnessMap?"#define USE_ROUGHNESSMAP":"",i.metalnessMap?"#define USE_METALNESSMAP":"",i.alphaMap?"#define USE_ALPHAMAP":"",i.alphaTest?"#define USE_ALPHATEST":"",i.alphaHash?"#define USE_ALPHAHASH":"",i.sheen?"#define USE_SHEEN":"",i.sheenColorMap?"#define USE_SHEEN_COLORMAP":"",i.sheenRoughnessMap?"#define USE_SHEEN_ROUGHNESSMAP":"",i.transmission?"#define USE_TRANSMISSION":"",i.transmissionMap?"#define USE_TRANSMISSIONMAP":"",i.thicknessMap?"#define USE_THICKNESSMAP":"",i.vertexTangents&&i.flatShading===!1?"#define USE_TANGENT":"",i.vertexColors||i.instancingColor?"#define USE_COLOR":"",i.vertexAlphas||i.batchingColor?"#define USE_COLOR_ALPHA":"",i.vertexUv1s?"#define USE_UV1":"",i.vertexUv2s?"#define USE_UV2":"",i.vertexUv3s?"#define USE_UV3":"",i.pointsUvs?"#define USE_POINTS_UV":"",i.gradientMap?"#define USE_GRADIENTMAP":"",i.flatShading?"#define FLAT_SHADED":"",i.doubleSided?"#define DOUBLE_SIDED":"",i.flipSided?"#define FLIP_SIDED":"",i.shadowMapEnabled?"#define USE_SHADOWMAP":"",i.shadowMapEnabled?"#define "+l:"",i.premultipliedAlpha?"#define PREMULTIPLIED_ALPHA":"",i.numLightProbes>0?"#define USE_LIGHT_PROBES":"",i.numLightProbeGrids>0?"#define USE_LIGHT_PROBES_GRID":"",i.decodeVideoTexture?"#define DECODE_VIDEO_TEXTURE":"",i.decodeVideoTextureEmissive?"#define DECODE_VIDEO_TEXTURE_EMISSIVE":"",i.logarithmicDepthBuffer?"#define USE_LOGARITHMIC_DEPTH_BUFFER":"",i.reversedDepthBuffer?"#define USE_REVERSED_DEPTH_BUFFER":"","uniform mat4 viewMatrix;","uniform vec3 cameraPosition;","uniform bool isOrthographic;",i.toneMapping!==gi?"#define TONE_MAPPING":"",i.toneMapping!==gi?rt.tonemapping_pars_fragment:"",i.toneMapping!==gi?Cm("toneMapping",i.toneMapping):"",i.dithering?"#define DITHERING":"",i.opaque?"#define OPAQUE":"",rt.colorspace_pars_fragment,Tm("linearToOutputTexel",i.outputColorSpace),Rm(),i.useDepthPacking?"#define DEPTH_PACKING "+i.depthPacking:"",`
`].filter(oa).join(`
`)),s=oo(s),s=Pl(s,i),s=Dl(s,i),o=oo(o),o=Pl(o,i),o=Dl(o,i),s=Il(s),o=Il(o),i.isRawShaderMaterial!==!0&&(w=`#version 300 es
`,f=[A,"#define attribute in","#define varying out","#define texture2D texture"].join(`
`)+`
`+f,d=["#define varying in",i.glslVersion===Bo?"":"layout(location = 0) out highp vec4 pc_fragColor;",i.glslVersion===Bo?"":"#define gl_FragColor pc_fragColor","#define gl_FragDepthEXT gl_FragDepth","#define texture2D texture","#define textureCube texture","#define texture2DProj textureProj","#define texture2DLodEXT textureLod","#define texture2DProjLodEXT textureProjLod","#define textureCubeLodEXT textureLod","#define texture2DGradEXT textureGrad","#define texture2DProjGradEXT textureProjGrad","#define textureCubeGradEXT textureGrad"].join(`
`)+`
`+d);let b=w+f+s,x=w+d+o,E=bl(a,a.VERTEX_SHADER,b),T=bl(a,a.FRAGMENT_SHADER,x);a.attachShader(M,E),a.attachShader(M,T),i.index0AttributeName!==void 0?a.bindAttribLocation(M,0,i.index0AttributeName):i.hasPositionAttribute===!0&&a.bindAttribLocation(M,0,"position"),a.linkProgram(M);function C(I){if(e.debug.checkShaderErrors){let L=a.getProgramInfoLog(M)||"",Q=a.getShaderInfoLog(E)||"",D=a.getShaderInfoLog(T)||"",O=L.trim(),q=Q.trim(),k=D.trim(),de=!0,X=!0;if(a.getProgramParameter(M,a.LINK_STATUS)===!1)if(de=!1,typeof e.debug.onShaderError=="function")e.debug.onShaderError(a,M,E,T);else{let K=Rl(a,E,"vertex"),re=Rl(a,T,"fragment");Xe("WebGLProgram: Shader Error "+a.getError()+" - VALIDATE_STATUS "+a.getProgramParameter(M,a.VALIDATE_STATUS)+`

Material Name: `+I.name+`
Material Type: `+I.type+`

Program Info Log: `+O+`
`+K+`
`+re)}else O!==""?Qe("WebGLProgram: Program Info Log:",O):(q===""||k==="")&&(X=!1);X&&(I.diagnostics={runnable:de,programLog:O,vertexShader:{log:q,prefix:f},fragmentShader:{log:k,prefix:d}})}a.deleteShader(E),a.deleteShader(T),m=new mn(a,M),S=Im(a,M)}let m;this.getUniforms=function(){return m===void 0&&C(this),m};let S;this.getAttributes=function(){return S===void 0&&C(this),S};let H=i.rendererExtensionParallelShaderCompile===!1;return this.isReady=function(){return H===!1&&(H=a.getProgramParameter(M,Sm)),H},this.destroy=function(){r.releaseStatesOfProgram(this),a.deleteProgram(M),this.program=void 0},this.type=i.shaderType,this.name=i.shaderName,this.id=ym++,this.cacheKey=t,this.usedTimes=1,this.program=M,this.vertexShader=E,this.fragmentShader=T,this}var Ym=0,Km=class{constructor(){this.shaderCache=new Map,this.materialCache=new Map}update(e,t,i){let r=this._getShaderCacheForMaterial(e);return r.has(t)===!1&&(r.add(t),t.usedTimes++),r.has(i)===!1&&(r.add(i),i.usedTimes++),this}remove(e){let t=this.materialCache.get(e);for(let i of t)i.usedTimes--,i.usedTimes===0&&this.shaderCache.delete(i.code);return this.materialCache.delete(e),this}getVertexShaderStage(e){return this._getShaderStage(e.vertexShader)}getFragmentShaderStage(e){return this._getShaderStage(e.fragmentShader)}dispose(){this.shaderCache.clear(),this.materialCache.clear()}_getShaderCacheForMaterial(e){let t=this.materialCache,i=t.get(e);return i===void 0&&(i=new Set,t.set(e,i)),i}_getShaderStage(e){let t=this.shaderCache,i=t.get(e);return i===void 0&&(i=new Jm(e),t.set(e,i)),i}},Jm=class{constructor(e){this.id=Ym++,this.code=e,this.usedTimes=0}};function qm(e){return e===ur||e===gn||e===vn}function Zm(e,t,i,r,a,n){let s=new uh,o=new Km,l=new Set,h=[],u=new Map,p=r.logarithmicDepthBuffer,c=r.precision,A={MeshDepthMaterial:"depth",MeshDistanceMaterial:"distance",MeshNormalMaterial:"normal",MeshBasicMaterial:"basic",MeshLambertMaterial:"lambert",MeshPhongMaterial:"phong",MeshToonMaterial:"toon",MeshStandardMaterial:"physical",MeshPhysicalMaterial:"physical",MeshMatcapMaterial:"matcap",LineBasicMaterial:"basic",LineDashedMaterial:"dashed",PointsMaterial:"points",ShadowMaterial:"shadow",SpriteMaterial:"sprite"};function _(m){return l.add(m),m===0?"uv":`uv${m}`}function M(m,S,H,I,L,Q){let D=I.fog,O=L.geometry,q=m.isMeshStandardMaterial||m.isMeshLambertMaterial||m.isMeshPhongMaterial?I.environment:null,k=m.isMeshStandardMaterial||m.isMeshLambertMaterial&&!m.envMap||m.isMeshPhongMaterial&&!m.envMap,de=t.get(m.envMap||q,k),X=de&&de.mapping===wn?de.image.height:null,K=A[m.type];m.precision!==null&&(c=r.getMaxPrecision(m.precision),c!==m.precision&&Qe("WebGLProgram.getParameters:",m.precision,"not supported, using",c,"instead."));let re=O.morphAttributes.position||O.morphAttributes.normal||O.morphAttributes.color,ke=re!==void 0?re.length:0,Ne=0;O.morphAttributes.position!==void 0&&(Ne=1),O.morphAttributes.normal!==void 0&&(Ne=2),O.morphAttributes.color!==void 0&&(Ne=3);let mt,Ye,j,ae;if(K){let Ct=Ei[K];mt=Ct.vertexShader,Ye=Ct.fragmentShader}else{mt=m.vertexShader,Ye=m.fragmentShader;let Ct=o.getVertexShaderStage(m),ct=o.getFragmentShaderStage(m);o.update(m,Ct,ct),j=Ct.id,ae=ct.id}let J=e.getRenderTarget(),we=e.state.buffers.depth.getReversed(),Fe=L.isInstancedMesh===!0,ge=L.isBatchedMesh===!0,$e=!!m.map,ie=!!m.matcap,$=!!de,ce=!!m.aoMap,Me=!!m.lightMap,Te=!!m.bumpMap&&m.wireframe===!1,De=!!m.normalMap,Ge=!!m.displacementMap,Oe=!!m.emissiveMap,je=!!m.metalnessMap,P=!!m.roughnessMap,At=m.anisotropy>0,tt=m.clearcoat>0,it=m.dispersion>0,y=m.retroreflectivity>0,g=m.iridescence>0,N=m.sheen>0,W=m.transmission>0,te=At&&!!m.anisotropyMap,Z=tt&&!!m.clearcoatMap,fe=tt&&!!m.clearcoatNormalMap,B=tt&&!!m.clearcoatRoughnessMap,pe=g&&!!m.iridescenceMap,me=g&&!!m.iridescenceThicknessMap,Ue=N&&!!m.sheenColorMap,he=N&&!!m.sheenRoughnessMap,be=!!m.specularMap,He=!!m.specularColorMap,ze=!!m.specularIntensityMap,at=W&&!!m.transmissionMap,U=W&&!!m.thicknessMap,ee=!!m.gradientMap,oe=!!m.alphaMap,Pe=m.alphaTest>0,Be=!!m.alphaHash,se=!!m.extensions,ye=gi;m.toneMapped&&(J===null||J.isXRRenderTarget===!0)&&(ye=e.toneMapping);let We={shaderID:K,shaderType:m.type,shaderName:m.name,vertexShader:mt,fragmentShader:Ye,defines:m.defines,customVertexShaderID:j,customFragmentShaderID:ae,isRawShaderMaterial:m.isRawShaderMaterial===!0,glslVersion:m.glslVersion,precision:c,batching:ge,batchingColor:ge&&L._colorsTexture!==null,instancing:Fe,instancingColor:Fe&&L.instanceColor!==null,instancingMorph:Fe&&L.morphTexture!==null,outputColorSpace:J===null?e.outputColorSpace:J.isXRRenderTarget===!0?J.texture.colorSpace:dt.workingColorSpace,alphaToCoverage:!!m.alphaToCoverage,map:$e,matcap:ie,envMap:$,envMapMode:$&&de.mapping,envMapCubeUVHeight:X,aoMap:ce,lightMap:Me,bumpMap:Te,normalMap:De,displacementMap:Ge,emissiveMap:Oe,normalMapObjectSpace:De&&m.normalMapType===yc,normalMapTangentSpace:De&&m.normalMapType===$s,packedNormalMap:De&&m.normalMapType===$s&&qm(m.normalMap.format),metalnessMap:je,roughnessMap:P,anisotropy:At,anisotropyMap:te,clearcoat:tt,clearcoatMap:Z,clearcoatNormalMap:fe,clearcoatRoughnessMap:B,dispersion:it,retroreflection:y,iridescence:g,iridescenceMap:pe,iridescenceThicknessMap:me,sheen:N,sheenColorMap:Ue,sheenRoughnessMap:he,specularMap:be,specularColorMap:He,specularIntensityMap:ze,transmission:W,transmissionMap:at,thicknessMap:U,gradientMap:ee,opaque:m.transparent===!1&&m.blending===ca&&m.alphaToCoverage===!1,alphaMap:oe,alphaTest:Pe,alphaHash:Be,combine:m.combine,mapUv:$e&&_(m.map.channel),aoMapUv:ce&&_(m.aoMap.channel),lightMapUv:Me&&_(m.lightMap.channel),bumpMapUv:Te&&_(m.bumpMap.channel),normalMapUv:De&&_(m.normalMap.channel),displacementMapUv:Ge&&_(m.displacementMap.channel),emissiveMapUv:Oe&&_(m.emissiveMap.channel),metalnessMapUv:je&&_(m.metalnessMap.channel),roughnessMapUv:P&&_(m.roughnessMap.channel),anisotropyMapUv:te&&_(m.anisotropyMap.channel),clearcoatMapUv:Z&&_(m.clearcoatMap.channel),clearcoatNormalMapUv:fe&&_(m.clearcoatNormalMap.channel),clearcoatRoughnessMapUv:B&&_(m.clearcoatRoughnessMap.channel),iridescenceMapUv:pe&&_(m.iridescenceMap.channel),iridescenceThicknessMapUv:me&&_(m.iridescenceThicknessMap.channel),sheenColorMapUv:Ue&&_(m.sheenColorMap.channel),sheenRoughnessMapUv:he&&_(m.sheenRoughnessMap.channel),specularMapUv:be&&_(m.specularMap.channel),specularColorMapUv:He&&_(m.specularColorMap.channel),specularIntensityMapUv:ze&&_(m.specularIntensityMap.channel),transmissionMapUv:at&&_(m.transmissionMap.channel),thicknessMapUv:U&&_(m.thicknessMap.channel),alphaMapUv:oe&&_(m.alphaMap.channel),vertexTangents:!!O.attributes.tangent&&(De||At),vertexNormals:!!O.attributes.normal,vertexColors:m.vertexColors,vertexAlphas:m.vertexColors===!0&&!!O.attributes.color&&O.attributes.color.itemSize===4,pointsUvs:L.isPoints===!0&&!!O.attributes.uv&&($e||oe),fog:!!D,useFog:m.fog===!0,fogExp2:!!D&&D.isFogExp2,flatShading:m.wireframe===!1&&(m.flatShading===!0||O.attributes.normal===void 0&&De===!1&&(m.isMeshLambertMaterial||m.isMeshPhongMaterial||m.isMeshStandardMaterial||m.isMeshPhysicalMaterial)),sizeAttenuation:m.sizeAttenuation===!0,logarithmicDepthBuffer:p,reversedDepthBuffer:we,skinning:L.isSkinnedMesh===!0,hasPositionAttribute:O.attributes.position!==void 0,morphTargets:O.morphAttributes.position!==void 0,morphNormals:O.morphAttributes.normal!==void 0,morphColors:O.morphAttributes.color!==void 0,morphTargetsCount:ke,morphTextureStride:Ne,numSunLights:S.sun.length,numDirLights:S.directional.length,numPointLights:S.point.length,numSpotLights:S.spot.length,numSpotLightMaps:S.spotLightMap.length,numRectAreaLights:S.rectArea.length,numHemiLights:S.hemi.length,numSunLightShadows:S.sunShadowMap.length,numDirLightShadows:S.directionalShadowMap.length,numPointLightShadows:S.pointShadowMap.length,numSpotLightShadows:S.spotShadowMap.length,numSpotLightShadowsWithMaps:S.numSpotLightShadowsWithMaps,numLightProbes:S.numLightProbes,numLightProbeGrids:Q.length,numClippingPlanes:n.numPlanes,numClipIntersection:n.numIntersection,dithering:m.dithering,shadowMapEnabled:e.shadowMap.enabled&&H.length>0,shadowMapType:e.shadowMap.type,toneMapping:ye,decodeVideoTexture:$e&&m.map.isVideoTexture===!0&&dt.getTransfer(m.map.colorSpace)===_t,decodeVideoTextureEmissive:Oe&&m.emissiveMap.isVideoTexture===!0&&dt.getTransfer(m.emissiveMap.colorSpace)===_t,premultipliedAlpha:m.premultipliedAlpha,doubleSided:m.side===Hi,flipSided:m.side===Xt,useDepthPacking:m.depthPacking>=0,depthPacking:m.depthPacking||0,index0AttributeName:m.index0AttributeName,extensionClipCullDistance:se&&m.extensions.clipCullDistance===!0&&i.has("WEBGL_clip_cull_distance"),extensionMultiDraw:(se&&m.extensions.multiDraw===!0||ge)&&i.has("WEBGL_multi_draw"),rendererExtensionParallelShaderCompile:i.has("KHR_parallel_shader_compile"),customProgramCacheKey:m.customProgramCacheKey()};return We.vertexUv1s=l.has(1),We.vertexUv2s=l.has(2),We.vertexUv3s=l.has(3),l.clear(),We}function f(m){let S=[];if(m.shaderID?S.push(m.shaderID):(S.push(m.customVertexShaderID),S.push(m.customFragmentShaderID)),m.defines!==void 0)for(let H in m.defines)S.push(H),S.push(m.defines[H]);return m.isRawShaderMaterial===!1&&(d(S,m),w(S,m),S.push(e.outputColorSpace)),S.push(m.customProgramCacheKey),S.join()}function d(m,S){m.push(S.precision),m.push(S.outputColorSpace),m.push(S.envMapMode),m.push(S.envMapCubeUVHeight),m.push(S.mapUv),m.push(S.alphaMapUv),m.push(S.lightMapUv),m.push(S.aoMapUv),m.push(S.bumpMapUv),m.push(S.normalMapUv),m.push(S.displacementMapUv),m.push(S.emissiveMapUv),m.push(S.metalnessMapUv),m.push(S.roughnessMapUv),m.push(S.anisotropyMapUv),m.push(S.clearcoatMapUv),m.push(S.clearcoatNormalMapUv),m.push(S.clearcoatRoughnessMapUv),m.push(S.iridescenceMapUv),m.push(S.iridescenceThicknessMapUv),m.push(S.sheenColorMapUv),m.push(S.sheenRoughnessMapUv),m.push(S.specularMapUv),m.push(S.specularColorMapUv),m.push(S.specularIntensityMapUv),m.push(S.transmissionMapUv),m.push(S.thicknessMapUv),m.push(S.combine),m.push(S.fogExp2),m.push(S.sizeAttenuation),m.push(S.morphTargetsCount),m.push(S.morphAttributeCount),m.push(S.numSunLights),m.push(S.numDirLights),m.push(S.numPointLights),m.push(S.numSpotLights),m.push(S.numSpotLightMaps),m.push(S.numHemiLights),m.push(S.numRectAreaLights),m.push(S.numSunLightShadows),m.push(S.numDirLightShadows),m.push(S.numPointLightShadows),m.push(S.numSpotLightShadows),m.push(S.numSpotLightShadowsWithMaps),m.push(S.numLightProbes),m.push(S.shadowMapType),m.push(S.toneMapping),m.push(S.numClippingPlanes),m.push(S.numClipIntersection),m.push(S.depthPacking)}function w(m,S){s.disableAll(),S.instancing&&s.enable(0),S.instancingColor&&s.enable(1),S.instancingMorph&&s.enable(2),S.matcap&&s.enable(3),S.envMap&&s.enable(4),S.normalMapObjectSpace&&s.enable(5),S.normalMapTangentSpace&&s.enable(6),S.clearcoat&&s.enable(7),S.iridescence&&s.enable(8),S.alphaTest&&s.enable(9),S.vertexColors&&s.enable(10),S.vertexAlphas&&s.enable(11),S.vertexUv1s&&s.enable(12),S.vertexUv2s&&s.enable(13),S.vertexUv3s&&s.enable(14),S.vertexTangents&&s.enable(15),S.anisotropy&&s.enable(16),S.alphaHash&&s.enable(17),S.batching&&s.enable(18),S.dispersion&&s.enable(19),S.retroreflection&&s.enable(24),S.batchingColor&&s.enable(20),S.gradientMap&&s.enable(21),S.packedNormalMap&&s.enable(22),S.vertexNormals&&s.enable(23),m.push(s.mask),s.disableAll(),S.fog&&s.enable(0),S.useFog&&s.enable(1),S.flatShading&&s.enable(2),S.logarithmicDepthBuffer&&s.enable(3),S.reversedDepthBuffer&&s.enable(4),S.skinning&&s.enable(5),S.morphTargets&&s.enable(6),S.morphNormals&&s.enable(7),S.morphColors&&s.enable(8),S.premultipliedAlpha&&s.enable(9),S.shadowMapEnabled&&s.enable(10),S.doubleSided&&s.enable(11),S.flipSided&&s.enable(12),S.useDepthPacking&&s.enable(13),S.dithering&&s.enable(14),S.transmission&&s.enable(15),S.sheen&&s.enable(16),S.opaque&&s.enable(17),S.pointsUvs&&s.enable(18),S.decodeVideoTexture&&s.enable(19),S.decodeVideoTextureEmissive&&s.enable(20),S.alphaToCoverage&&s.enable(21),S.numLightProbeGrids>0&&s.enable(22),S.hasPositionAttribute&&s.enable(23),m.push(s.mask)}function b(m){let S=A[m.type],H;if(S){let I=Ei[S];H=Qu.clone(I.uniforms)}else H=m.uniforms;return H}function x(m,S){let H=u.get(S);return H!==void 0?++H.usedTimes:(H=new jm(e,S,m,a),h.push(H),u.set(S,H)),H}function E(m){if(--m.usedTimes===0){let S=h.indexOf(m);h[S]=h[h.length-1],h.pop(),u.delete(m.cacheKey),m.destroy()}}function T(m){o.remove(m)}function C(){o.dispose()}return{getParameters:M,getProgramCacheKey:f,getUniforms:b,acquireProgram:x,releaseProgram:E,releaseShaderCache:T,programs:h,dispose:C}}function $m(){let e=new WeakMap;function t(s){return e.has(s)}function i(s){let o=e.get(s);return o===void 0&&(o={},e.set(s,o)),o}function r(s){e.delete(s)}function a(s,o,l){e.get(s)[o]=l}function n(){e=new WeakMap}return{has:t,get:i,remove:r,update:a,dispose:n}}function eg(e,t){return e.groupOrder!==t.groupOrder?e.groupOrder-t.groupOrder:e.renderOrder!==t.renderOrder?e.renderOrder-t.renderOrder:e.material.id!==t.material.id?e.material.id-t.material.id:e.materialVariant!==t.materialVariant?e.materialVariant-t.materialVariant:e.z!==t.z?e.z-t.z:e.id-t.id}function Nl(e,t){return e.groupOrder!==t.groupOrder?e.groupOrder-t.groupOrder:e.renderOrder!==t.renderOrder?e.renderOrder-t.renderOrder:e.z!==t.z?t.z-e.z:e.id-t.id}function Ul(){let e=[],t=0,i=[],r=[],a=[];function n(){t=0,i.length=0,r.length=0,a.length=0}function s(c){let A=0;return c.isInstancedMesh&&(A+=2),c.isSkinnedMesh&&(A+=1),A}function o(c,A,_,M,f,d){let w=e[t];return w===void 0?(w={id:c.id,object:c,geometry:A,material:_,materialVariant:s(c),groupOrder:M,renderOrder:c.renderOrder,z:f,group:d},e[t]=w):(w.id=c.id,w.object=c,w.geometry=A,w.material=_,w.materialVariant=s(c),w.groupOrder=M,w.renderOrder=c.renderOrder,w.z=f,w.group=d),t++,w}function l(c,A,_,M,f,d,w){w.reversedDepth===!0&&(f=-f);let b=o(c,A,_,M,f,d);_.transmission>0?r.push(b):_.transparent===!0?a.push(b):i.push(b)}function h(c,A,_,M,f,d){let w=o(c,A,_,M,f,d);_.transmission>0?r.unshift(w):_.transparent===!0?a.unshift(w):i.unshift(w)}function u(c,A){i.length>1&&i.sort(c||eg),r.length>1&&r.sort(A||Nl),a.length>1&&a.sort(A||Nl)}function p(){for(let c=t,A=e.length;c<A;c++){let _=e[c];if(_.id===null)break;_.id=null,_.object=null,_.geometry=null,_.material=null,_.group=null}}return{opaque:i,transmissive:r,transparent:a,init:n,push:l,unshift:h,finish:p,sort:u}}function tg(){let e=new WeakMap;function t(r,a){let n=e.get(r),s;return n===void 0?(s=new Ul,e.set(r,[s])):a>=n.length?(s=new Ul,n.push(s)):s=n[a],s}function i(){e=new WeakMap}return{get:t,dispose:i}}function ig(){let e={};return{get:function(t){if(e[t.id]!==void 0)return e[t.id];let i;switch(t.type){case"SunLight":case"DirectionalLight":i={direction:new F,color:new Ze};break;case"SpotLight":i={position:new F,direction:new F,color:new Ze,distance:0,coneCos:0,penumbraCos:0,decay:0};break;case"PointLight":i={position:new F,color:new Ze,distance:0,decay:0};break;case"HemisphereLight":i={direction:new F,skyColor:new Ze,groundColor:new Ze};break;case"RectAreaLight":i={color:new Ze,position:new F,halfWidth:new F,halfHeight:new F};break}return e[t.id]=i,i}}}function rg(){let e={};return{get:function(t){if(e[t.id]!==void 0)return e[t.id];let i;switch(t.type){case"SunLight":case"DirectionalLight":i={shadowIntensity:1,shadowBias:0,shadowNormalBias:0,shadowRadius:1,shadowMapSize:new _e};break;case"SpotLight":i={shadowIntensity:1,shadowBias:0,shadowNormalBias:0,shadowRadius:1,shadowMapSize:new _e};break;case"PointLight":i={shadowIntensity:1,shadowBias:0,shadowNormalBias:0,shadowRadius:1,shadowMapSize:new _e,shadowCameraNear:1,shadowCameraFar:1e3};break}return e[t.id]=i,i}}}var ag=0;function ng(e,t){return(t.castShadow?2:0)-(e.castShadow?2:0)+(t.map?1:0)-(e.map?1:0)}function sg(e){let t=new ig,i=rg(),r={version:0,hash:{sunLength:-1,directionalLength:-1,pointLength:-1,spotLength:-1,rectAreaLength:-1,hemiLength:-1,numSunShadows:-1,numDirectionalShadows:-1,numPointShadows:-1,numSpotShadows:-1,numSpotMaps:-1,numLightProbes:-1},ambient:[0,0,0],probe:[],sun:[],sunShadow:[],sunShadowMap:[],sunShadowMatrix:[],sunShadowCascade:[],directional:[],directionalShadow:[],directionalShadowMap:[],directionalShadowMatrix:[],spot:[],spotLightMap:[],spotShadow:[],spotShadowMap:[],spotLightMatrix:[],rectArea:[],rectAreaLTC1:null,rectAreaLTC2:null,point:[],pointShadow:[],pointShadowMap:[],pointShadowMatrix:[],hemi:[],numSpotLightShadowsWithMaps:0,numLightProbes:0};for(let h=0;h<9;h++)r.probe.push(new F);let a=new F,n=new xt,s=new xt;function o(h){let u=0,p=0,c=0;for(let L=0;L<9;L++)r.probe[L].set(0,0,0);let A=0,_=0,M=0,f=0,d=0,w=0,b=0,x=0,E=0,T=0,C=0,m=0,S=0,H=0;h.sort(ng);for(let L=0,Q=h.length;L<Q;L++){let D=h[L],O=D.color,q=D.intensity,k=D.distance,de=null;if(D.shadow&&D.shadow.map&&(D.shadow.map.texture.format===ur?de=D.shadow.map.texture:de=D.shadow.map.depthTexture||D.shadow.map.texture),D.isAmbientLight)u+=O.r*q,p+=O.g*q,c+=O.b*q;else if(D.isLightProbe){for(let X=0;X<9;X++)r.probe[X].addScaledVector(D.sh.coefficients[X],q);H++}else if(D.isSunLight){let X=t.get(D);if(X.color.copy(D.color).multiplyScalar(D.intensity),D.castShadow){let K=D.shadow,re=i.get(D);re.shadowIntensity=K.intensity,re.shadowBias=K.bias,re.shadowNormalBias=K.normalBias,re.shadowRadius=K.radius,re.shadowMapSize.copy(K.mapSize).multiply(K.getFrameExtents()),r.sunShadow[_]=re,r.sunShadowMap[_]=de;let ke=K.getViewportCount();for(let Ne=0;Ne<ke;Ne++)r.sunShadowMatrix[M+Ne]=K.getMatrix(Ne),r.sunShadowCascade[M+Ne]=K._cascadeData[Ne];M+=ke,_++}r.sun[A]=X,A++}else if(D.isDirectionalLight){let X=t.get(D);if(X.color.copy(D.color).multiplyScalar(D.intensity),D.castShadow){let K=D.shadow,re=i.get(D);re.shadowIntensity=K.intensity,re.shadowBias=K.bias,re.shadowNormalBias=K.normalBias,re.shadowRadius=K.radius,re.shadowMapSize=K.mapSize,r.directionalShadow[f]=re,r.directionalShadowMap[f]=de,r.directionalShadowMatrix[f]=D.shadow.matrix,E++}r.directional[f]=X,f++}else if(D.isSpotLight){let X=t.get(D);X.position.setFromMatrixPosition(D.matrixWorld),X.color.copy(O).multiplyScalar(q),X.distance=k,X.coneCos=Math.cos(D.angle),X.penumbraCos=Math.cos(D.angle*(1-D.penumbra)),X.decay=D.decay,r.spot[w]=X;let K=D.shadow;if(D.map&&(r.spotLightMap[m]=D.map,m++,K.updateMatrices(D),D.castShadow&&S++),r.spotLightMatrix[w]=K.matrix,D.castShadow){let re=i.get(D);re.shadowIntensity=K.intensity,re.shadowBias=K.bias,re.shadowNormalBias=K.normalBias,re.shadowRadius=K.radius,re.shadowMapSize=K.mapSize,r.spotShadow[w]=re,r.spotShadowMap[w]=de,C++}w++}else if(D.isRectAreaLight){let X=t.get(D);X.color.copy(O).multiplyScalar(q),X.halfWidth.set(D.width*.5,0,0),X.halfHeight.set(0,D.height*.5,0),r.rectArea[b]=X,b++}else if(D.isPointLight){let X=t.get(D);if(X.color.copy(D.color).multiplyScalar(D.intensity),X.distance=D.distance,X.decay=D.decay,D.castShadow){let K=D.shadow,re=i.get(D);re.shadowIntensity=K.intensity,re.shadowBias=K.bias,re.shadowNormalBias=K.normalBias,re.shadowRadius=K.radius,re.shadowMapSize=K.mapSize,re.shadowCameraNear=K.camera.near,re.shadowCameraFar=K.camera.far,r.pointShadow[d]=re,r.pointShadowMap[d]=de,r.pointShadowMatrix[d]=D.shadow.matrix,T++}r.point[d]=X,d++}else if(D.isHemisphereLight){let X=t.get(D);X.skyColor.copy(D.color).multiplyScalar(q),X.groundColor.copy(D.groundColor).multiplyScalar(q),r.hemi[x]=X,x++}}b>0&&(e.has("OES_texture_float_linear")===!0?(r.rectAreaLTC1=Re.LTC_FLOAT_1,r.rectAreaLTC2=Re.LTC_FLOAT_2):(r.rectAreaLTC1=Re.LTC_HALF_1,r.rectAreaLTC2=Re.LTC_HALF_2)),r.ambient[0]=u,r.ambient[1]=p,r.ambient[2]=c;let I=r.hash;(I.sunLength!==A||I.directionalLength!==f||I.pointLength!==d||I.spotLength!==w||I.rectAreaLength!==b||I.hemiLength!==x||I.numSunShadows!==_||I.numDirectionalShadows!==E||I.numPointShadows!==T||I.numSpotShadows!==C||I.numSpotMaps!==m||I.numLightProbes!==H)&&(r.sun.length=A,r.directional.length=f,r.spot.length=w,r.rectArea.length=b,r.point.length=d,r.hemi.length=x,r.sunShadow.length=_,r.sunShadowMap.length=_,r.sunShadowMatrix.length=M,r.sunShadowCascade.length=M,r.directionalShadow.length=E,r.directionalShadowMap.length=E,r.directionalShadowMatrix.length=E,r.pointShadow.length=T,r.pointShadowMap.length=T,r.pointShadowMatrix.length=T,r.spotShadow.length=C,r.spotShadowMap.length=C,r.spotLightMatrix.length=C+m-S,r.spotLightMap.length=m,r.numSpotLightShadowsWithMaps=S,r.numLightProbes=H,I.sunLength=A,I.directionalLength=f,I.pointLength=d,I.spotLength=w,I.rectAreaLength=b,I.hemiLength=x,I.numSunShadows=_,I.numDirectionalShadows=E,I.numPointShadows=T,I.numSpotShadows=C,I.numSpotMaps=m,I.numLightProbes=H,r.version=ag++)}function l(h,u){let p=0,c=0,A=0,_=0,M=0,f=0,d=u.matrixWorldInverse;for(let w=0,b=h.length;w<b;w++){let x=h[w];if(x.isSunLight){let E=r.sun[p];E.direction.setFromMatrixPosition(x.matrixWorld),E.direction.transformDirection(d),p++}else if(x.isDirectionalLight){let E=r.directional[c];E.direction.setFromMatrixPosition(x.matrixWorld),a.setFromMatrixPosition(x.target.matrixWorld),E.direction.sub(a),E.direction.transformDirection(d),c++}else if(x.isSpotLight){let E=r.spot[_];E.position.setFromMatrixPosition(x.matrixWorld),E.position.applyMatrix4(d),E.direction.setFromMatrixPosition(x.matrixWorld),a.setFromMatrixPosition(x.target.matrixWorld),E.direction.sub(a),E.direction.transformDirection(d),_++}else if(x.isRectAreaLight){let E=r.rectArea[M];E.position.setFromMatrixPosition(x.matrixWorld),E.position.applyMatrix4(d),s.identity(),n.copy(x.matrixWorld),n.premultiply(d),s.extractRotation(n),E.halfWidth.set(x.width*.5,0,0),E.halfHeight.set(0,x.height*.5,0),E.halfWidth.applyMatrix4(s),E.halfHeight.applyMatrix4(s),M++}else if(x.isPointLight){let E=r.point[A];E.position.setFromMatrixPosition(x.matrixWorld),E.position.applyMatrix4(d),A++}else if(x.isHemisphereLight){let E=r.hemi[f];E.direction.setFromMatrixPosition(x.matrixWorld),E.direction.transformDirection(d),f++}}}return{setup:o,setupView:l,state:r}}function Bl(e){let t=new sg(e),i=[],r=[],a=[];function n(c){p.camera=c,i.length=0,r.length=0,a.length=0}function s(c){i.push(c)}function o(c){r.push(c)}function l(c){a.push(c)}function h(){t.setup(i)}function u(c){t.setupView(i,c)}let p={lightsArray:i,shadowsArray:r,lightProbeGridArray:a,camera:null,lights:t,transmissionRenderTarget:{},textureUnits:0};return{init:n,state:p,setupLights:h,setupLightsView:u,pushLight:s,pushShadow:o,pushLightProbeGrid:l}}function og(e){let t=new WeakMap;function i(a,n=0){let s=t.get(a),o;return s===void 0?(o=new Bl(e),t.set(a,[o])):n>=s.length?(o=new Bl(e),s.push(o)):o=s[n],o}function r(){t=new WeakMap}return{get:i,dispose:r}}var lg=`void main() {
	gl_Position = vec4( position, 1.0 );
}`,hg=`uniform sampler2D shadow_pass;
uniform vec2 resolution;
uniform float radius;
void main() {
	const float samples = float( VSM_SAMPLES );
	float mean = 0.0;
	float squared_mean = 0.0;
	float uvStride = samples <= 1.0 ? 0.0 : 2.0 / ( samples - 1.0 );
	float uvStart = samples <= 1.0 ? 0.0 : - 1.0;
	for ( float i = 0.0; i < samples; i ++ ) {
		float uvOffset = uvStart + i * uvStride;
		#ifdef HORIZONTAL_PASS
			vec2 distribution = texture2D( shadow_pass, ( gl_FragCoord.xy + vec2( uvOffset, 0.0 ) * radius ) / resolution ).rg;
			mean += distribution.x;
			squared_mean += distribution.y * distribution.y + distribution.x * distribution.x;
		#else
			float depth = texture2D( shadow_pass, ( gl_FragCoord.xy + vec2( 0.0, uvOffset ) * radius ) / resolution ).r;
			mean += depth;
			squared_mean += depth * depth;
		#endif
	}
	mean = mean / samples;
	squared_mean = squared_mean / samples;
	float std_dev = sqrt( max( 0.0, squared_mean - mean * mean ) );
	gl_FragColor = vec4( mean, std_dev, 0.0, 1.0 );
}`,cg=[new F(1,0,0),new F(-1,0,0),new F(0,1,0),new F(0,-1,0),new F(0,0,1),new F(0,0,-1)],ug=[new F(0,-1,0),new F(0,-1,0),new F(0,0,1),new F(0,0,-1),new F(0,-1,0),new F(0,-1,0)],Fl=new xt,ia=new F,ds=new F;function dg(e,t,i){let r=new xo,a=new _e,n=new _e,s=new Dt,o=new Ju,l=new qu,h={},u=i.maxTextureSize,p={[hr]:Xt,[Xt]:hr,[Hi]:Hi},c=new Pi({defines:{VSM_SAMPLES:8},uniforms:{shadow_pass:{value:null},resolution:{value:new _e},radius:{value:4}},vertexShader:lg,fragmentShader:hg}),A=c.clone();A.defines.HORIZONTAL_PASS=1;let _=new Jt;_.setAttribute("position",new bi(new Float32Array([-1,-1,.5,3,-1,.5,-1,3,.5]),3));let M=new Lt(_,c),f=this;this.enabled=!1,this.autoUpdate=!0,this.needsUpdate=!1,this.type=ha;let d=this.type;this.render=function(T,C,m){if(f.enabled===!1||f.autoUpdate===!1&&f.needsUpdate===!1||T.length===0)return;this.type===ec&&(Qe("WebGLShadowMap: PCFSoftShadowMap has been removed. Using PCFShadowMap instead."),this.type=ha);let S=e.getRenderTarget(),H=e.getActiveCubeFace(),I=e.getActiveMipmapLevel(),L=e.state;L.setBlending(Gi),L.buffers.depth.getReversed()===!0?L.buffers.color.setClear(0,0,0,0):L.buffers.color.setClear(1,1,1,1),L.buffers.depth.setTest(!0),L.setScissorTest(!1);let Q=d!==this.type;Q&&C.traverse(function(D){D.material&&(Array.isArray(D.material)?D.material.forEach(O=>O.needsUpdate=!0):D.material.needsUpdate=!0)});for(let D=0,O=T.length;D<O;D++){let q=T[D],k=q.shadow;if(k===void 0){Qe("WebGLShadowMap:",q,"has no shadow.");continue}if(k.autoUpdate===!1&&k.needsUpdate===!1)continue;a.copy(k.mapSize);let de=k.getFrameExtents();a.multiply(de),n.copy(k.mapSize),(a.x>u||a.y>u)&&(a.x>u&&(n.x=Math.floor(u/de.x),a.x=n.x*de.x,k.mapSize.x=n.x),a.y>u&&(n.y=Math.floor(u/de.y),a.y=n.y*de.y,k.mapSize.y=n.y));let X=e.state.buffers.depth.getReversed();if(k.camera._reversedDepth=X,k.map===null||Q===!0){if(k.map!==null&&(k.map.depthTexture!==null&&(k.map.depthTexture.dispose(),k.map.depthTexture=null),k.map.dispose()),this.type===na){if(q.isPointLight){Qe("WebGLShadowMap: VSM shadow maps are not supported for PointLights. Use PCF or BasicShadowMap instead.");continue}k.map=new vi(a.x,a.y,{format:ur,type:Ri,minFilter:zt,magFilter:zt,generateMipmaps:!1}),k.map.texture.name=q.name+".shadowMap",k.map.depthTexture=new _a(a.x,a.y,fi),k.map.depthTexture.name=q.name+".shadowMapDepth",k.map.depthTexture.format=ki,k.map.depthTexture.compareFunction=null,k.map.depthTexture.minFilter=Ft,k.map.depthTexture.magFilter=Ft}else q.isPointLight?(k.map=new Wh(a.x),k.map.depthTexture=new su(a.x,Ci)):(k.map=new vi(a.x,a.y),k.map.depthTexture=new _a(a.x,a.y,Ci)),k.map.depthTexture.name=q.name+".shadowMap",k.map.depthTexture.format=ki,this.type===ha?(k.map.depthTexture.compareFunction=X?_o:vo,k.map.depthTexture.minFilter=zt,k.map.depthTexture.magFilter=zt):(k.map.depthTexture.compareFunction=null,k.map.depthTexture.minFilter=Ft,k.map.depthTexture.magFilter=Ft);k.camera.updateProjectionMatrix()}k.map.isWebGLCubeRenderTarget!==!0&&(k.map.width!==a.x||k.map.height!==a.y)&&k.map.setSize(a.x,a.y);let K=k.map.isWebGLCubeRenderTarget?6:k.getViewportCount();q.isPointLight!==!0&&k.updateMatrices(q,m);for(let re=0;re<K;re++){let ke=k.getCamera(re);if(q.isPointLight){let Ne=k.camera,mt=k.matrix,Ye=q.distance||Ne.far;Ye!==Ne.far&&(Ne.far=Ye,Ne.updateProjectionMatrix()),ia.setFromMatrixPosition(q.matrixWorld),Ne.position.copy(ia),ds.copy(Ne.position),ds.add(cg[re]),Ne.up.copy(ug[re]),Ne.lookAt(ds),Ne.updateMatrixWorld(),mt.makeTranslation(-ia.x,-ia.y,-ia.z),Fl.multiplyMatrices(Ne.projectionMatrix,Ne.matrixWorldInverse),k._frustum.setFromProjectionMatrix(Fl,Ne.coordinateSystem,Ne.reversedDepth)}if(k.map.isWebGLCubeRenderTarget)e.setRenderTarget(k.map,re),e.clear();else{re===0&&(e.setRenderTarget(k.map),e.clear());let Ne=k.getViewport(re);s.set(n.x*Ne.x,n.y*Ne.y,n.x*Ne.z,n.y*Ne.w),L.viewport(s)}r=k.getFrustum(re),x(C,m,ke,q,this.type)}k.isPointLightShadow!==!0&&this.type===na&&w(k,m),k.needsUpdate=!1}d=this.type,f.needsUpdate=!1,e.setRenderTarget(S,H,I)};function w(T,C){let m=t.update(M);c.defines.VSM_SAMPLES!==T.blurSamples&&(c.defines.VSM_SAMPLES=T.blurSamples,A.defines.VSM_SAMPLES=T.blurSamples,c.needsUpdate=!0,A.needsUpdate=!0),T.mapPass===null?T.mapPass=new vi(a.x,a.y,{format:ur,type:Ri}):(T.mapPass.width!==T.map.width||T.mapPass.height!==T.map.height)&&T.mapPass.setSize(T.map.width,T.map.height),c.uniforms.shadow_pass.value=T.map.depthTexture,c.uniforms.resolution.value.set(T.map.width,T.map.height),c.uniforms.radius.value=T.radius,e.setRenderTarget(T.mapPass),e.clear(),e.renderBufferDirect(C,null,m,c,M,null),A.uniforms.shadow_pass.value=T.mapPass.texture,A.uniforms.resolution.value.set(T.map.width,T.map.height),A.uniforms.radius.value=T.radius,e.setRenderTarget(T.map),e.clear(),e.renderBufferDirect(C,null,m,A,M,null)}function b(T,C,m,S){let H=null,I=m.isPointLight===!0?T.customDistanceMaterial:T.customDepthMaterial;if(I!==void 0)H=I;else if(H=m.isPointLight===!0?l:o,e.localClippingEnabled&&C.clipShadows===!0&&Array.isArray(C.clippingPlanes)&&C.clippingPlanes.length!==0||C.displacementMap&&C.displacementScale!==0||C.alphaMap&&C.alphaTest>0||C.map&&C.alphaTest>0||C.alphaToCoverage===!0){let L=H.uuid,Q=C.uuid,D=h[L];D===void 0&&(D={},h[L]=D);let O=D[Q];O===void 0&&(O=H.clone(),D[Q]=O,C.addEventListener("dispose",E)),H=O}if(H.visible=C.visible,H.wireframe=C.wireframe,S===na?H.side=C.shadowSide!==null?C.shadowSide:C.side:H.side=C.shadowSide!==null?C.shadowSide:p[C.side],H.alphaMap=C.alphaMap,H.alphaTest=C.alphaToCoverage===!0?.5:C.alphaTest,H.map=C.map,H.clipShadows=C.clipShadows,H.clippingPlanes=C.clippingPlanes,H.clipIntersection=C.clipIntersection,H.displacementMap=C.displacementMap,H.displacementScale=C.displacementScale,H.displacementBias=C.displacementBias,H.wireframeLinewidth=C.wireframeLinewidth,H.linewidth=C.linewidth,m.isPointLight===!0&&H.isMeshDistanceMaterial===!0){let L=e.properties.get(H);L.light=m}return H}function x(T,C,m,S,H){if(T.visible===!1)return;if(T.layers.test(C.layers)&&(T.isMesh||T.isLine||T.isPoints)&&(T.castShadow||T.receiveShadow&&H===na)&&(!T.frustumCulled||T.intersectsFrustum(r))){T.modelViewMatrix.multiplyMatrices(m.matrixWorldInverse,T.matrixWorld);let L=t.update(T),Q=T.material;if(Array.isArray(Q)){let D=L.groups;for(let O=0,q=D.length;O<q;O++){let k=D[O],de=Q[k.materialIndex];if(de&&de.visible){let X=b(T,de,S,H);T.onBeforeShadow(e,T,C,m,L,X,k),e.renderBufferDirect(m,null,L,X,T,k),T.onAfterShadow(e,T,C,m,L,X,k)}}}else if(Q.visible){let D=b(T,Q,S,H);T.onBeforeShadow(e,T,C,m,L,D,null),e.renderBufferDirect(m,null,L,D,T,null),T.onAfterShadow(e,T,C,m,L,D,null)}}let I=T.children;for(let L=0,Q=I.length;L<Q;L++)x(I[L],C,m,S,H)}function E(T){T.target.removeEventListener("dispose",E);for(let C in h){let m=h[C],S=T.target.uuid;S in m&&(m[S].dispose(),delete m[S])}}}function pg(e,t){function i(){let U=!1,ee=new Dt,oe=null,Pe=new Dt(0,0,0,0);return{setMask:function(Be){oe!==Be&&!U&&(e.colorMask(Be,Be,Be,Be),oe=Be)},setLocked:function(Be){U=Be},setClear:function(Be,se,ye,We,Ct){Ct===!0&&(Be*=We,se*=We,ye*=We),ee.set(Be,se,ye,We),Pe.equals(ee)===!1&&(e.clearColor(Be,se,ye,We),Pe.copy(ee))},reset:function(){U=!1,oe=null,Pe.set(-1,0,0,0)}}}function r(){let U=!1,ee=!1,oe=null,Pe=null,Be=null;return{setReversed:function(se){if(ee!==se){let ye=t.get("EXT_clip_control");se?ye.clipControlEXT(ye.LOWER_LEFT_EXT,ye.ZERO_TO_ONE_EXT):ye.clipControlEXT(ye.LOWER_LEFT_EXT,ye.NEGATIVE_ONE_TO_ONE_EXT),ee=se;let We=Be;Be=null,this.setClear(We)}},getReversed:function(){return ee},setTest:function(se){se?J(e.DEPTH_TEST):we(e.DEPTH_TEST)},setMask:function(se){oe!==se&&!U&&(e.depthMask(se),oe=se)},setFunc:function(se){if(ee&&(se=Bc[se]),Pe!==se){switch(se){case ps:e.depthFunc(e.NEVER);break;case As:e.depthFunc(e.ALWAYS);break;case fs:e.depthFunc(e.LESS);break;case Aa:e.depthFunc(e.LEQUAL);break;case ms:e.depthFunc(e.EQUAL);break;case gs:e.depthFunc(e.GEQUAL);break;case vs:e.depthFunc(e.GREATER);break;case _s:e.depthFunc(e.NOTEQUAL);break;default:e.depthFunc(e.LEQUAL)}Pe=se}},setLocked:function(se){U=se},setClear:function(se){Be!==se&&(Be=se,ee&&(se=1-se),e.clearDepth(se))},reset:function(){U=!1,oe=null,Pe=null,Be=null,ee=!1}}}function a(){let U=!1,ee=null,oe=null,Pe=null,Be=null,se=null,ye=null,We=null,Ct=null;return{setTest:function(ct){U||(ct?J(e.STENCIL_TEST):we(e.STENCIL_TEST))},setMask:function(ct){ee!==ct&&!U&&(e.stencilMask(ct),ee=ct)},setFunc:function(ct,Gt,jt){(oe!==ct||Pe!==Gt||Be!==jt)&&(e.stencilFunc(ct,Gt,jt),oe=ct,Pe=Gt,Be=jt)},setOp:function(ct,Gt,jt){(se!==ct||ye!==Gt||We!==jt)&&(e.stencilOp(ct,Gt,jt),se=ct,ye=Gt,We=jt)},setLocked:function(ct){U=ct},setClear:function(ct){Ct!==ct&&(e.clearStencil(ct),Ct=ct)},reset:function(){U=!1,ee=null,oe=null,Pe=null,Be=null,se=null,ye=null,We=null,Ct=null}}}let n=new i,s=new r,o=new a,l=new WeakMap,h=new WeakMap,u={},p={},c={},A=new WeakMap,_=[],M=null,f=!1,d=null,w=null,b=null,x=null,E=null,T=null,C=null,m=new Ze(0,0,0),S=0,H=!1,I=null,L=null,Q=null,D=null,O=null,q=e.getParameter(e.MAX_COMBINED_TEXTURE_IMAGE_UNITS),k=!1,de=0,X=e.getParameter(e.VERSION);X.indexOf("WebGL")!==-1?(de=parseFloat(/^WebGL (\d)/.exec(X)[1]),k=de>=1):X.indexOf("OpenGL ES")!==-1&&(de=parseFloat(/^OpenGL ES (\d)/.exec(X)[1]),k=de>=2);let K=null,re={},ke=e.getParameter(e.SCISSOR_BOX),Ne=e.getParameter(e.VIEWPORT),mt=new Dt().fromArray(ke),Ye=new Dt().fromArray(Ne);function j(U,ee,oe,Pe){let Be=new Uint8Array(4),se=e.createTexture();e.bindTexture(U,se),e.texParameteri(U,e.TEXTURE_MIN_FILTER,e.NEAREST),e.texParameteri(U,e.TEXTURE_MAG_FILTER,e.NEAREST);for(let ye=0;ye<oe;ye++)U===e.TEXTURE_3D||U===e.TEXTURE_2D_ARRAY?e.texImage3D(ee,0,e.RGBA,1,1,Pe,0,e.RGBA,e.UNSIGNED_BYTE,Be):e.texImage2D(ee+ye,0,e.RGBA,1,1,0,e.RGBA,e.UNSIGNED_BYTE,Be);return se}let ae={};ae[e.TEXTURE_2D]=j(e.TEXTURE_2D,e.TEXTURE_2D,1),ae[e.TEXTURE_CUBE_MAP]=j(e.TEXTURE_CUBE_MAP,e.TEXTURE_CUBE_MAP_POSITIVE_X,6),ae[e.TEXTURE_2D_ARRAY]=j(e.TEXTURE_2D_ARRAY,e.TEXTURE_2D_ARRAY,1,1),ae[e.TEXTURE_3D]=j(e.TEXTURE_3D,e.TEXTURE_3D,1,1),n.setClear(0,0,0,1),s.setClear(1),o.setClear(0),J(e.DEPTH_TEST),s.setFunc(Aa),Te(!1),De(Co),J(e.CULL_FACE),ce(Gi);function J(U){u[U]!==!0&&(e.enable(U),u[U]=!0)}function we(U){u[U]!==!1&&(e.disable(U),u[U]=!1)}function Fe(U,ee){return c[U]!==ee?(e.bindFramebuffer(U,ee),c[U]=ee,U===e.DRAW_FRAMEBUFFER&&(c[e.FRAMEBUFFER]=ee),U===e.FRAMEBUFFER&&(c[e.DRAW_FRAMEBUFFER]=ee),!0):!1}function ge(U,ee){let oe=_,Pe=!1;if(U){oe=A.get(ee),oe===void 0&&(oe=[],A.set(ee,oe));let Be=U.textures;if(oe.length!==Be.length||oe[0]!==e.COLOR_ATTACHMENT0){for(let se=0,ye=Be.length;se<ye;se++)oe[se]=e.COLOR_ATTACHMENT0+se;oe.length=Be.length,Pe=!0}}else oe[0]!==e.BACK&&(oe[0]=e.BACK,Pe=!0);Pe&&e.drawBuffers(oe)}function $e(U){return M!==U?(e.useProgram(U),M=U,!0):!1}let ie={[Ir]:e.FUNC_ADD,[ic]:e.FUNC_SUBTRACT,[rc]:e.FUNC_REVERSE_SUBTRACT};ie[ac]=e.MIN,ie[nc]=e.MAX;let $={[sc]:e.ZERO,[oc]:e.ONE,[lc]:e.SRC_COLOR,[zl]:e.SRC_ALPHA,[Ac]:e.SRC_ALPHA_SATURATE,[dc]:e.DST_COLOR,[cc]:e.DST_ALPHA,[hc]:e.ONE_MINUS_SRC_COLOR,[Gl]:e.ONE_MINUS_SRC_ALPHA,[pc]:e.ONE_MINUS_DST_COLOR,[uc]:e.ONE_MINUS_DST_ALPHA,[fc]:e.CONSTANT_COLOR,[mc]:e.ONE_MINUS_CONSTANT_COLOR,[gc]:e.CONSTANT_ALPHA,[vc]:e.ONE_MINUS_CONSTANT_ALPHA};function ce(U,ee,oe,Pe,Be,se,ye,We,Ct,ct){if(U===Gi){f===!0&&(we(e.BLEND),f=!1);return}if(f===!1&&(J(e.BLEND),f=!0),U!==tc){if(U!==d||ct!==H){if((w!==Ir||E!==Ir)&&(e.blendEquation(e.FUNC_ADD),w=Ir,E=Ir),ct)switch(U){case ca:e.blendFuncSeparate(e.ONE,e.ONE_MINUS_SRC_ALPHA,e.ONE,e.ONE_MINUS_SRC_ALPHA);break;case Ro:e.blendFunc(e.ONE,e.ONE);break;case Po:e.blendFuncSeparate(e.ZERO,e.ONE_MINUS_SRC_COLOR,e.ZERO,e.ONE);break;case Do:e.blendFuncSeparate(e.DST_COLOR,e.ONE_MINUS_SRC_ALPHA,e.ZERO,e.ONE);break;default:Xe("WebGLState: Invalid blending: ",U);break}else switch(U){case ca:e.blendFuncSeparate(e.SRC_ALPHA,e.ONE_MINUS_SRC_ALPHA,e.ONE,e.ONE_MINUS_SRC_ALPHA);break;case Ro:e.blendFuncSeparate(e.SRC_ALPHA,e.ONE,e.ONE,e.ONE);break;case Po:Xe("WebGLState: SubtractiveBlending requires material.premultipliedAlpha = true");break;case Do:Xe("WebGLState: MultiplyBlending requires material.premultipliedAlpha = true");break;default:Xe("WebGLState: Invalid blending: ",U);break}b=null,x=null,T=null,C=null,m.set(0,0,0),S=0,d=U,H=ct}return}Be=Be||ee,se=se||oe,ye=ye||Pe,(ee!==w||Be!==E)&&(e.blendEquationSeparate(ie[ee],ie[Be]),w=ee,E=Be),(oe!==b||Pe!==x||se!==T||ye!==C)&&(e.blendFuncSeparate($[oe],$[Pe],$[se],$[ye]),b=oe,x=Pe,T=se,C=ye),(We.equals(m)===!1||Ct!==S)&&(e.blendColor(We.r,We.g,We.b,Ct),m.copy(We),S=Ct),d=U,H=!1}function Me(U,ee){U.side===Hi?we(e.CULL_FACE):J(e.CULL_FACE);let oe=U.side===Xt;ee&&(oe=!oe),Te(oe),U.blending===ca&&U.transparent===!1?ce(Gi):ce(U.blending,U.blendEquation,U.blendSrc,U.blendDst,U.blendEquationAlpha,U.blendSrcAlpha,U.blendDstAlpha,U.blendColor,U.blendAlpha,U.premultipliedAlpha),s.setFunc(U.depthFunc),s.setTest(U.depthTest),s.setMask(U.depthWrite),n.setMask(U.colorWrite);let Pe=U.stencilWrite;o.setTest(Pe),Pe&&(o.setMask(U.stencilWriteMask),o.setFunc(U.stencilFunc,U.stencilRef,U.stencilFuncMask),o.setOp(U.stencilFail,U.stencilZFail,U.stencilZPass)),Oe(U.polygonOffset,U.polygonOffsetFactor,U.polygonOffsetUnits),U.alphaToCoverage===!0?J(e.SAMPLE_ALPHA_TO_COVERAGE):we(e.SAMPLE_ALPHA_TO_COVERAGE)}function Te(U){I!==U&&(U?e.frontFace(e.CW):e.frontFace(e.CCW),I=U)}function De(U){U!==Zh?(J(e.CULL_FACE),U!==L&&(U===Co?e.cullFace(e.BACK):U===$h?e.cullFace(e.FRONT):e.cullFace(e.FRONT_AND_BACK))):we(e.CULL_FACE),L=U}function Ge(U){U!==Q&&(k&&e.lineWidth(U),Q=U)}function Oe(U,ee,oe){U?(J(e.POLYGON_OFFSET_FILL),(D!==ee||O!==oe)&&(D=ee,O=oe,s.getReversed()&&(ee=-ee),e.polygonOffset(ee,oe))):we(e.POLYGON_OFFSET_FILL)}function je(U){U?J(e.SCISSOR_TEST):we(e.SCISSOR_TEST)}function P(U){U===void 0&&(U=e.TEXTURE0+q-1),K!==U&&(e.activeTexture(U),K=U)}function At(U,ee,oe){oe===void 0&&(K===null?oe=e.TEXTURE0+q-1:oe=K);let Pe=re[oe];Pe===void 0&&(Pe={type:void 0,texture:void 0},re[oe]=Pe),(Pe.type!==U||Pe.texture!==ee)&&(K!==oe&&(e.activeTexture(oe),K=oe),e.bindTexture(U,ee||ae[U]),Pe.type=U,Pe.texture=ee)}function tt(){let U=re[K];U!==void 0&&U.type!==void 0&&(e.bindTexture(U.type,null),U.type=void 0,U.texture=void 0)}function it(){try{e.compressedTexImage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function y(){try{e.compressedTexImage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function g(){try{e.texSubImage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function N(){try{e.texSubImage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function W(){try{e.compressedTexSubImage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function te(){try{e.compressedTexSubImage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function Z(){try{e.texStorage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function fe(){try{e.texStorage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function B(){try{e.texImage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function pe(){try{e.texImage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function me(U){return p[U]!==void 0?p[U]:e.getParameter(U)}function Ue(U,ee){p[U]!==ee&&(e.pixelStorei(U,ee),p[U]=ee)}function he(U){mt.equals(U)===!1&&(e.scissor(U.x,U.y,U.z,U.w),mt.copy(U))}function be(U){Ye.equals(U)===!1&&(e.viewport(U.x,U.y,U.z,U.w),Ye.copy(U))}function He(U,ee){let oe=h.get(ee);oe===void 0&&(oe=new WeakMap,h.set(ee,oe));let Pe=oe.get(U);Pe===void 0&&(Pe=e.getUniformBlockIndex(ee,U.name),oe.set(U,Pe))}function ze(U,ee){let oe=h.get(ee).get(U);l.get(ee)!==oe&&(e.uniformBlockBinding(ee,oe,U.__bindingPointIndex),l.set(ee,oe))}function at(){e.disable(e.BLEND),e.disable(e.CULL_FACE),e.disable(e.DEPTH_TEST),e.disable(e.POLYGON_OFFSET_FILL),e.disable(e.SCISSOR_TEST),e.disable(e.STENCIL_TEST),e.disable(e.SAMPLE_ALPHA_TO_COVERAGE),e.blendEquation(e.FUNC_ADD),e.blendFunc(e.ONE,e.ZERO),e.blendFuncSeparate(e.ONE,e.ZERO,e.ONE,e.ZERO),e.blendColor(0,0,0,0),e.colorMask(!0,!0,!0,!0),e.clearColor(0,0,0,0),e.depthMask(!0),e.depthFunc(e.LESS),s.setReversed(!1),e.clearDepth(1),e.stencilMask(4294967295),e.stencilFunc(e.ALWAYS,0,4294967295),e.stencilOp(e.KEEP,e.KEEP,e.KEEP),e.clearStencil(0),e.cullFace(e.BACK),e.frontFace(e.CCW),e.polygonOffset(0,0),e.activeTexture(e.TEXTURE0),e.bindFramebuffer(e.FRAMEBUFFER,null),e.bindFramebuffer(e.DRAW_FRAMEBUFFER,null),e.bindFramebuffer(e.READ_FRAMEBUFFER,null),e.useProgram(null),e.lineWidth(1),e.scissor(0,0,e.canvas.width,e.canvas.height),e.viewport(0,0,e.canvas.width,e.canvas.height),e.pixelStorei(e.PACK_ALIGNMENT,4),e.pixelStorei(e.UNPACK_ALIGNMENT,4),e.pixelStorei(e.UNPACK_FLIP_Y_WEBGL,!1),e.pixelStorei(e.UNPACK_PREMULTIPLY_ALPHA_WEBGL,!1),e.pixelStorei(e.UNPACK_COLORSPACE_CONVERSION_WEBGL,e.BROWSER_DEFAULT_WEBGL),e.pixelStorei(e.PACK_ROW_LENGTH,0),e.pixelStorei(e.PACK_SKIP_PIXELS,0),e.pixelStorei(e.PACK_SKIP_ROWS,0),e.pixelStorei(e.UNPACK_ROW_LENGTH,0),e.pixelStorei(e.UNPACK_IMAGE_HEIGHT,0),e.pixelStorei(e.UNPACK_SKIP_PIXELS,0),e.pixelStorei(e.UNPACK_SKIP_ROWS,0),e.pixelStorei(e.UNPACK_SKIP_IMAGES,0),u={},p={},K=null,re={},c={},A=new WeakMap,_=[],M=null,f=!1,d=null,w=null,b=null,x=null,E=null,T=null,C=null,m=new Ze(0,0,0),S=0,H=!1,I=null,L=null,Q=null,D=null,O=null,mt.set(0,0,e.canvas.width,e.canvas.height),Ye.set(0,0,e.canvas.width,e.canvas.height),n.reset(),s.reset(),o.reset()}return{buffers:{color:n,depth:s,stencil:o},enable:J,disable:we,bindFramebuffer:Fe,drawBuffers:ge,useProgram:$e,setBlending:ce,setMaterial:Me,setFlipSided:Te,setCullFace:De,setLineWidth:Ge,setPolygonOffset:Oe,setScissorTest:je,activeTexture:P,bindTexture:At,unbindTexture:tt,compressedTexImage2D:it,compressedTexImage3D:y,texImage2D:B,texImage3D:pe,pixelStorei:Ue,getParameter:me,updateUBOMapping:He,uniformBlockBinding:ze,texStorage2D:Z,texStorage3D:fe,texSubImage2D:g,texSubImage3D:N,compressedTexSubImage2D:W,compressedTexSubImage3D:te,scissor:he,viewport:be,reset:at}}function Ag(e,t,i,r,a,n,s){let o=t.has("WEBGL_multisampled_render_to_texture")?t.get("WEBGL_multisampled_render_to_texture"):null,l=typeof navigator>"u"?!1:/OculusBrowser/g.test(navigator.userAgent),h=new _e,u=new WeakMap,p=new Set,c,A=new WeakMap,_=!1;try{_=typeof OffscreenCanvas<"u"&&new OffscreenCanvas(1,1).getContext("2d")!==null}catch{}function M(y,g){return _?new OffscreenCanvas(y,g):Sn("canvas")}function f(y,g,N){let W=1,te=it(y);if((te.width>N||te.height>N)&&(W=N/Math.max(te.width,te.height)),W<1)if(typeof HTMLImageElement<"u"&&y instanceof HTMLImageElement||typeof HTMLCanvasElement<"u"&&y instanceof HTMLCanvasElement||typeof ImageBitmap<"u"&&y instanceof ImageBitmap||typeof VideoFrame<"u"&&y instanceof VideoFrame){let Z=Math.floor(W*te.width),fe=Math.floor(W*te.height);c===void 0&&(c=M(Z,fe));let B=g?M(Z,fe):c;return B.width=Z,B.height=fe,B.getContext("2d").drawImage(y,0,0,Z,fe),Qe("WebGLRenderer: Texture has been resized from ("+te.width+"x"+te.height+") to ("+Z+"x"+fe+")."),B}else return"data"in y&&Qe("WebGLRenderer: Image in DataTexture is too big ("+te.width+"x"+te.height+")."),y;return y}function d(y){return y.generateMipmaps}function w(y){e.generateMipmap(y)}function b(y){return y.isWebGLCubeRenderTarget?e.TEXTURE_CUBE_MAP:y.isWebGL3DRenderTarget?e.TEXTURE_3D:y.isWebGLArrayRenderTarget||y.isCompressedArrayTexture?e.TEXTURE_2D_ARRAY:e.TEXTURE_2D}function x(y,g,N,W,te,Z=!1){if(y!==null){if(e[y]!==void 0)return e[y];Qe("WebGLRenderer: Attempt to use non-existing WebGL internal format '"+y+"'")}let fe;W&&(fe=t.get("EXT_texture_norm16"),fe||Qe("WebGLRenderer: Unable to use normalized textures without EXT_texture_norm16 extension"));let B=g;if(g===e.RED&&(N===e.FLOAT&&(B=e.R32F),N===e.HALF_FLOAT&&(B=e.R16F),N===e.UNSIGNED_BYTE&&(B=e.R8),N===e.UNSIGNED_SHORT&&fe&&(B=fe.R16_EXT),N===e.SHORT&&fe&&(B=fe.R16_SNORM_EXT)),g===e.RED_INTEGER&&(N===e.UNSIGNED_BYTE&&(B=e.R8UI),N===e.UNSIGNED_SHORT&&(B=e.R16UI),N===e.UNSIGNED_INT&&(B=e.R32UI),N===e.BYTE&&(B=e.R8I),N===e.SHORT&&(B=e.R16I),N===e.INT&&(B=e.R32I)),g===e.RG&&(N===e.FLOAT&&(B=e.RG32F),N===e.HALF_FLOAT&&(B=e.RG16F),N===e.UNSIGNED_BYTE&&(B=e.RG8),N===e.UNSIGNED_SHORT&&fe&&(B=fe.RG16_EXT),N===e.SHORT&&fe&&(B=fe.RG16_SNORM_EXT)),g===e.RG_INTEGER&&(N===e.UNSIGNED_BYTE&&(B=e.RG8UI),N===e.UNSIGNED_SHORT&&(B=e.RG16UI),N===e.UNSIGNED_INT&&(B=e.RG32UI),N===e.BYTE&&(B=e.RG8I),N===e.SHORT&&(B=e.RG16I),N===e.INT&&(B=e.RG32I)),g===e.RGB_INTEGER&&(N===e.UNSIGNED_BYTE&&(B=e.RGB8UI),N===e.UNSIGNED_SHORT&&(B=e.RGB16UI),N===e.UNSIGNED_INT&&(B=e.RGB32UI),N===e.BYTE&&(B=e.RGB8I),N===e.SHORT&&(B=e.RGB16I),N===e.INT&&(B=e.RGB32I)),g===e.RGBA_INTEGER&&(N===e.UNSIGNED_BYTE&&(B=e.RGBA8UI),N===e.UNSIGNED_SHORT&&(B=e.RGBA16UI),N===e.UNSIGNED_INT&&(B=e.RGBA32UI),N===e.BYTE&&(B=e.RGBA8I),N===e.SHORT&&(B=e.RGBA16I),N===e.INT&&(B=e.RGBA32I)),g===e.RGB&&(N===e.UNSIGNED_SHORT&&fe&&(B=fe.RGB16_EXT),N===e.SHORT&&fe&&(B=fe.RGB16_SNORM_EXT),N===e.UNSIGNED_INT_5_9_9_9_REV&&(B=e.RGB9_E5),N===e.UNSIGNED_INT_10F_11F_11F_REV&&(B=e.R11F_G11F_B10F)),g===e.RGBA){let pe=Z?xn:dt.getTransfer(te);N===e.FLOAT&&(B=e.RGBA32F),N===e.HALF_FLOAT&&(B=e.RGBA16F),N===e.UNSIGNED_BYTE&&(B=pe===_t?e.SRGB8_ALPHA8:e.RGBA8),N===e.UNSIGNED_SHORT&&fe&&(B=fe.RGBA16_EXT),N===e.SHORT&&fe&&(B=fe.RGBA16_SNORM_EXT),N===e.UNSIGNED_SHORT_4_4_4_4&&(B=e.RGBA4),N===e.UNSIGNED_SHORT_5_5_5_1&&(B=e.RGB5_A1)}return(B===e.R16F||B===e.R32F||B===e.RG16F||B===e.RG32F||B===e.RGBA16F||B===e.RGBA32F)&&t.get("EXT_color_buffer_float"),B}function E(y,g){let N;return y?g===null||g===Ci||g===ma?N=e.DEPTH24_STENCIL8:g===fi?N=e.DEPTH32F_STENCIL8:g===fa&&(N=e.DEPTH24_STENCIL8,Qe("DepthTexture: 16 bit depth attachment is not supported with stencil. Using 24-bit attachment.")):g===null||g===Ci||g===ma?N=e.DEPTH_COMPONENT24:g===fi?N=e.DEPTH_COMPONENT32F:g===fa&&(N=e.DEPTH_COMPONENT16),N}function T(y,g){return d(y)===!0||y.isFramebufferTexture&&y.minFilter!==Ft&&y.minFilter!==zt?Math.log2(Math.max(g.width,g.height))+1:y.mipmaps!==void 0&&y.mipmaps.length>0?y.mipmaps.length:y.isCompressedTexture&&Array.isArray(y.image)?g.mipmaps.length:1}function C(y){let g=y.target;g.removeEventListener("dispose",C),S(g),g.isVideoTexture&&u.delete(g),g.isHTMLTexture&&p.delete(g)}function m(y){let g=y.target;g.removeEventListener("dispose",m),I(g)}function S(y){let g=r.get(y);if(g.__webglInit===void 0)return;let N=y.source,W=A.get(N);if(W){let te=W[g.__cacheKey];te.usedTimes--,te.usedTimes===0&&H(y),Object.keys(W).length===0&&A.delete(N)}r.remove(y)}function H(y){let g=r.get(y);e.deleteTexture(g.__webglTexture);let N=y.source,W=A.get(N);delete W[g.__cacheKey],s.memory.textures--}function I(y){let g=r.get(y);if(y.depthTexture&&(y.depthTexture.dispose(),r.remove(y.depthTexture)),y.isWebGLCubeRenderTarget)for(let W=0;W<6;W++){if(Array.isArray(g.__webglFramebuffer[W]))for(let te=0;te<g.__webglFramebuffer[W].length;te++)e.deleteFramebuffer(g.__webglFramebuffer[W][te]);else e.deleteFramebuffer(g.__webglFramebuffer[W]);g.__webglDepthbuffer&&e.deleteRenderbuffer(g.__webglDepthbuffer[W])}else{if(Array.isArray(g.__webglFramebuffer))for(let W=0;W<g.__webglFramebuffer.length;W++)e.deleteFramebuffer(g.__webglFramebuffer[W]);else e.deleteFramebuffer(g.__webglFramebuffer);if(g.__webglDepthbuffer&&e.deleteRenderbuffer(g.__webglDepthbuffer),g.__webglMultisampledFramebuffer&&e.deleteFramebuffer(g.__webglMultisampledFramebuffer),g.__webglColorRenderbuffer)for(let W=0;W<g.__webglColorRenderbuffer.length;W++)g.__webglColorRenderbuffer[W]&&e.deleteRenderbuffer(g.__webglColorRenderbuffer[W]);g.__webglDepthRenderbuffer&&e.deleteRenderbuffer(g.__webglDepthRenderbuffer)}let N=y.textures;for(let W=0,te=N.length;W<te;W++){let Z=r.get(N[W]);Z.__webglTexture&&(e.deleteTexture(Z.__webglTexture),s.memory.textures--),r.remove(N[W])}r.remove(y)}let L=0;function Q(){L=0}function D(){return L}function O(y){L=y}function q(){let y=L;return y>=a.maxTextures&&Qe("WebGLTextures: Trying to use "+(y+1)+" texture units while this GPU supports only "+a.maxTextures),L+=1,y}function k(y){let g=[];return g.push(y.wrapS),g.push(y.wrapT),g.push(y.wrapR||0),g.push(y.magFilter),g.push(y.minFilter),g.push(y.anisotropy),g.push(y.internalFormat),g.push(y.format),g.push(y.type),g.push(y.generateMipmaps),g.push(y.premultiplyAlpha),g.push(y.flipY),g.push(y.unpackAlignment),g.push(y.colorSpace),g.join()}function de(y,g){let N=r.get(y);if(y.isVideoTexture&&At(y),y.isRenderTargetTexture===!1&&y.isExternalTexture!==!0&&y.version>0&&N.__version!==y.version){let W=y.image;if(W===null)Qe("WebGLRenderer: Texture marked for update but no image data found.");else if(W.complete===!1)Qe("WebGLRenderer: Texture marked for update but image is incomplete");else{we(N,y,g);return}}else y.isExternalTexture&&(N.__webglTexture=y.sourceTexture?y.sourceTexture:null);i.bindTexture(e.TEXTURE_2D,N.__webglTexture,e.TEXTURE0+g)}function X(y,g){let N=r.get(y);if(y.isRenderTargetTexture===!1&&y.version>0&&N.__version!==y.version){we(N,y,g);return}else y.isExternalTexture&&(N.__webglTexture=y.sourceTexture?y.sourceTexture:null);i.bindTexture(e.TEXTURE_2D_ARRAY,N.__webglTexture,e.TEXTURE0+g)}function K(y,g){let N=r.get(y);if(y.isRenderTargetTexture===!1&&y.version>0&&N.__version!==y.version){we(N,y,g);return}i.bindTexture(e.TEXTURE_3D,N.__webglTexture,e.TEXTURE0+g)}function re(y,g){let N=r.get(y);if(y.isCubeDepthTexture!==!0&&y.version>0&&N.__version!==y.version){Fe(N,y,g);return}i.bindTexture(e.TEXTURE_CUBE_MAP,N.__webglTexture,e.TEXTURE0+g)}let ke={[Ms]:e.REPEAT,[zi]:e.CLAMP_TO_EDGE,[xs]:e.MIRRORED_REPEAT},Ne={[Ft]:e.NEAREST,[xc]:e.NEAREST_MIPMAP_NEAREST,[Da]:e.NEAREST_MIPMAP_LINEAR,[zt]:e.LINEAR,[Pn]:e.LINEAR_MIPMAP_NEAREST,[or]:e.LINEAR_MIPMAP_LINEAR},mt={[wc]:e.NEVER,[Pc]:e.ALWAYS,[Tc]:e.LESS,[vo]:e.LEQUAL,[bc]:e.EQUAL,[_o]:e.GEQUAL,[Cc]:e.GREATER,[Rc]:e.NOTEQUAL};function Ye(y,g){if(g.type===fi&&t.has("OES_texture_float_linear")===!1&&(g.magFilter===zt||g.magFilter===Pn||g.magFilter===Da||g.magFilter===or||g.minFilter===zt||g.minFilter===Pn||g.minFilter===Da||g.minFilter===or)&&Qe("WebGLRenderer: Unable to use linear filtering with floating point textures. OES_texture_float_linear not supported on this device."),e.texParameteri(y,e.TEXTURE_WRAP_S,ke[g.wrapS]),e.texParameteri(y,e.TEXTURE_WRAP_T,ke[g.wrapT]),(y===e.TEXTURE_3D||y===e.TEXTURE_2D_ARRAY)&&e.texParameteri(y,e.TEXTURE_WRAP_R,ke[g.wrapR]),e.texParameteri(y,e.TEXTURE_MAG_FILTER,Ne[g.magFilter]),e.texParameteri(y,e.TEXTURE_MIN_FILTER,Ne[g.minFilter]),g.compareFunction&&(e.texParameteri(y,e.TEXTURE_COMPARE_MODE,e.COMPARE_REF_TO_TEXTURE),e.texParameteri(y,e.TEXTURE_COMPARE_FUNC,mt[g.compareFunction])),t.has("EXT_texture_filter_anisotropic")===!0){if(g.magFilter===Ft||g.minFilter!==Da&&g.minFilter!==or||g.type===fi&&t.has("OES_texture_float_linear")===!1)return;if(g.anisotropy>1||r.get(g).__currentAnisotropy){let N=t.get("EXT_texture_filter_anisotropic");e.texParameterf(y,N.TEXTURE_MAX_ANISOTROPY_EXT,Math.min(g.anisotropy,a.getMaxAnisotropy())),r.get(g).__currentAnisotropy=g.anisotropy}}}function j(y,g){let N=!1;y.__webglInit===void 0&&(y.__webglInit=!0,g.addEventListener("dispose",C));let W=g.source,te=A.get(W);te===void 0&&(te={},A.set(W,te));let Z=k(g);if(Z!==y.__cacheKey){te[Z]===void 0&&(te[Z]={texture:e.createTexture(),usedTimes:0},s.memory.textures++,N=!0),te[Z].usedTimes++;let fe=te[y.__cacheKey];fe!==void 0&&(te[y.__cacheKey].usedTimes--,fe.usedTimes===0&&H(g)),y.__cacheKey=Z,y.__webglTexture=te[Z].texture}return N}function ae(y,g,N){return Math.floor(Math.floor(y/N)/g)}function J(y,g,N,W){let te=y.updateRanges;if(te.length===0)i.texSubImage2D(e.TEXTURE_2D,0,0,0,g.width,g.height,N,W,g.data);else{te.sort((me,Ue)=>me.start-Ue.start);let Z=0;for(let me=1;me<te.length;me++){let Ue=te[Z],he=te[me],be=Ue.start+Ue.count,He=ae(he.start,g.width,4),ze=ae(Ue.start,g.width,4);he.start<=be+1&&He===ze&&ae(he.start+he.count-1,g.width,4)===He?Ue.count=Math.max(Ue.count,he.start+he.count-Ue.start):(++Z,te[Z]=he)}te.length=Z+1;let fe=i.getParameter(e.UNPACK_ROW_LENGTH),B=i.getParameter(e.UNPACK_SKIP_PIXELS),pe=i.getParameter(e.UNPACK_SKIP_ROWS);i.pixelStorei(e.UNPACK_ROW_LENGTH,g.width);for(let me=0,Ue=te.length;me<Ue;me++){let he=te[me],be=Math.floor(he.start/4),He=Math.ceil(he.count/4),ze=be%g.width,at=Math.floor(be/g.width),U=He;i.pixelStorei(e.UNPACK_SKIP_PIXELS,ze),i.pixelStorei(e.UNPACK_SKIP_ROWS,at),i.texSubImage2D(e.TEXTURE_2D,0,ze,at,U,1,N,W,g.data)}y.clearUpdateRanges(),i.pixelStorei(e.UNPACK_ROW_LENGTH,fe),i.pixelStorei(e.UNPACK_SKIP_PIXELS,B),i.pixelStorei(e.UNPACK_SKIP_ROWS,pe)}}function we(y,g,N){let W=e.TEXTURE_2D;(g.isDataArrayTexture||g.isCompressedArrayTexture)&&(W=e.TEXTURE_2D_ARRAY),g.isData3DTexture&&(W=e.TEXTURE_3D);let te=j(y,g),Z=g.source;i.bindTexture(W,y.__webglTexture,e.TEXTURE0+N);let fe=r.get(Z);if(Z.version!==fe.__version||te===!0){if(i.activeTexture(e.TEXTURE0+N),!(typeof ImageBitmap<"u"&&g.image instanceof ImageBitmap)){let ee=dt.getPrimaries(dt.workingColorSpace),oe=g.colorSpace===qi?null:dt.getPrimaries(g.colorSpace),Pe=g.colorSpace===qi||ee===oe?e.NONE:e.BROWSER_DEFAULT_WEBGL;i.pixelStorei(e.UNPACK_FLIP_Y_WEBGL,g.flipY),i.pixelStorei(e.UNPACK_PREMULTIPLY_ALPHA_WEBGL,g.premultiplyAlpha),i.pixelStorei(e.UNPACK_COLORSPACE_CONVERSION_WEBGL,Pe)}i.pixelStorei(e.UNPACK_ALIGNMENT,g.unpackAlignment);let B=f(g.image,!1,a.maxTextureSize);B=tt(g,B);let pe=n.convert(g.format,g.colorSpace),me=n.convert(g.type),Ue=x(g.internalFormat,pe,me,g.normalized,g.colorSpace,g.isVideoTexture);Ye(W,g);let he,be=g.mipmaps,He=g.isVideoTexture!==!0,ze=fe.__version===void 0||te===!0,at=Z.dataReady,U=T(g,B);if(g.isDepthTexture)Ue=E(g.format===lr,g.type),ze&&(He?i.texStorage2D(e.TEXTURE_2D,1,Ue,B.width,B.height):i.texImage2D(e.TEXTURE_2D,0,Ue,B.width,B.height,0,pe,me,null));else if(g.isDataTexture)if(be.length>0){He&&ze&&i.texStorage2D(e.TEXTURE_2D,U,Ue,be[0].width,be[0].height);for(let ee=0,oe=be.length;ee<oe;ee++)he=be[ee],He?at&&i.texSubImage2D(e.TEXTURE_2D,ee,0,0,he.width,he.height,pe,me,he.data):i.texImage2D(e.TEXTURE_2D,ee,Ue,he.width,he.height,0,pe,me,he.data);g.generateMipmaps=!1}else He?(ze&&i.texStorage2D(e.TEXTURE_2D,U,Ue,B.width,B.height),at&&J(g,B,pe,me)):i.texImage2D(e.TEXTURE_2D,0,Ue,B.width,B.height,0,pe,me,B.data);else if(g.isCompressedTexture)if(g.isCompressedArrayTexture){He&&ze&&i.texStorage3D(e.TEXTURE_2D_ARRAY,U,Ue,be[0].width,be[0].height,B.depth);for(let ee=0,oe=be.length;ee<oe;ee++)if(he=be[ee],g.format!==mi)if(pe!==null)if(He){if(at)if(g.layerUpdates.size>0){let Pe=ml(he.width,he.height,g.format,g.type);for(let Be of g.layerUpdates){let se=he.data.subarray(Be*Pe/he.data.BYTES_PER_ELEMENT,(Be+1)*Pe/he.data.BYTES_PER_ELEMENT);i.compressedTexSubImage3D(e.TEXTURE_2D_ARRAY,ee,0,0,Be,he.width,he.height,1,pe,se)}}else i.compressedTexSubImage3D(e.TEXTURE_2D_ARRAY,ee,0,0,0,he.width,he.height,B.depth,pe,he.data)}else i.compressedTexImage3D(e.TEXTURE_2D_ARRAY,ee,Ue,he.width,he.height,B.depth,0,he.data,0,0);else Qe("WebGLRenderer: Attempt to load unsupported compressed texture format in .uploadTexture()");else He?at&&i.texSubImage3D(e.TEXTURE_2D_ARRAY,ee,0,0,0,he.width,he.height,B.depth,pe,me,he.data):i.texImage3D(e.TEXTURE_2D_ARRAY,ee,Ue,he.width,he.height,B.depth,0,pe,me,he.data);g.layerUpdates.size>0&&g.clearLayerUpdates()}else{He&&ze&&i.texStorage2D(e.TEXTURE_2D,U,Ue,be[0].width,be[0].height);for(let ee=0,oe=be.length;ee<oe;ee++)he=be[ee],g.format!==mi?pe!==null?He?at&&i.compressedTexSubImage2D(e.TEXTURE_2D,ee,0,0,he.width,he.height,pe,he.data):i.compressedTexImage2D(e.TEXTURE_2D,ee,Ue,he.width,he.height,0,he.data):Qe("WebGLRenderer: Attempt to load unsupported compressed texture format in .uploadTexture()"):He?at&&i.texSubImage2D(e.TEXTURE_2D,ee,0,0,he.width,he.height,pe,me,he.data):i.texImage2D(e.TEXTURE_2D,ee,Ue,he.width,he.height,0,pe,me,he.data)}else if(g.isDataArrayTexture)if(He){if(ze&&i.texStorage3D(e.TEXTURE_2D_ARRAY,U,Ue,B.width,B.height,B.depth),at)if(g.layerUpdates.size>0){let ee=ml(B.width,B.height,g.format,g.type);for(let oe of g.layerUpdates){let Pe=B.data.subarray(oe*ee/B.data.BYTES_PER_ELEMENT,(oe+1)*ee/B.data.BYTES_PER_ELEMENT);i.texSubImage3D(e.TEXTURE_2D_ARRAY,0,0,0,oe,B.width,B.height,1,pe,me,Pe)}g.clearLayerUpdates()}else i.texSubImage3D(e.TEXTURE_2D_ARRAY,0,0,0,0,B.width,B.height,B.depth,pe,me,B.data)}else i.texImage3D(e.TEXTURE_2D_ARRAY,0,Ue,B.width,B.height,B.depth,0,pe,me,B.data);else if(g.isData3DTexture)He?(ze&&i.texStorage3D(e.TEXTURE_3D,U,Ue,B.width,B.height,B.depth),at&&i.texSubImage3D(e.TEXTURE_3D,0,0,0,0,B.width,B.height,B.depth,pe,me,B.data)):i.texImage3D(e.TEXTURE_3D,0,Ue,B.width,B.height,B.depth,0,pe,me,B.data);else if(g.isFramebufferTexture){if(ze)if(He)i.texStorage2D(e.TEXTURE_2D,U,Ue,B.width,B.height);else{let ee=B.width,oe=B.height;for(let Pe=0;Pe<U;Pe++)i.texImage2D(e.TEXTURE_2D,Pe,Ue,ee,oe,0,pe,me,null),ee>>=1,oe>>=1}}else if(g.isHTMLTexture){if("texElementImage2D"in e){let ee=e.canvas;if(ee.hasAttribute("layoutsubtree")||ee.setAttribute("layoutsubtree","true"),B.parentNode!==ee){ee.appendChild(B),p.add(g),ee.onpaint=oe=>{let Pe=oe.changedElements;for(let Be of p)Pe.includes(Be.image)&&(Be.needsUpdate=!0)},ee.requestPaint();return}if(e.texElementImage2D.length===3)e.texElementImage2D(e.TEXTURE_2D,e.RGBA8,B);else{let oe=e.RGBA,Pe=e.RGBA,Be=e.UNSIGNED_BYTE;e.texElementImage2D(e.TEXTURE_2D,0,oe,Pe,Be,B)}e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MIN_FILTER,e.LINEAR),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_S,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_T,e.CLAMP_TO_EDGE)}}else if(be.length>0){if(He&&ze){let ee=it(be[0]);i.texStorage2D(e.TEXTURE_2D,U,Ue,ee.width,ee.height)}for(let ee=0,oe=be.length;ee<oe;ee++)he=be[ee],He?at&&i.texSubImage2D(e.TEXTURE_2D,ee,0,0,pe,me,he):i.texImage2D(e.TEXTURE_2D,ee,Ue,pe,me,he);g.generateMipmaps=!1}else if(He){if(ze){let ee=it(B);i.texStorage2D(e.TEXTURE_2D,U,Ue,ee.width,ee.height)}at&&i.texSubImage2D(e.TEXTURE_2D,0,0,0,pe,me,B)}else i.texImage2D(e.TEXTURE_2D,0,Ue,pe,me,B);d(g)&&w(W),fe.__version=Z.version,g.onUpdate&&g.onUpdate(g)}y.__version=g.version}function Fe(y,g,N){if(g.image.length!==6)return;let W=j(y,g),te=g.source;i.bindTexture(e.TEXTURE_CUBE_MAP,y.__webglTexture,e.TEXTURE0+N);let Z=r.get(te);if(te.version!==Z.__version||W===!0){i.activeTexture(e.TEXTURE0+N);let fe=dt.getPrimaries(dt.workingColorSpace),B=g.colorSpace===qi?null:dt.getPrimaries(g.colorSpace),pe=g.colorSpace===qi||fe===B?e.NONE:e.BROWSER_DEFAULT_WEBGL;i.pixelStorei(e.UNPACK_FLIP_Y_WEBGL,g.flipY),i.pixelStorei(e.UNPACK_PREMULTIPLY_ALPHA_WEBGL,g.premultiplyAlpha),i.pixelStorei(e.UNPACK_ALIGNMENT,g.unpackAlignment),i.pixelStorei(e.UNPACK_COLORSPACE_CONVERSION_WEBGL,pe);let me=g.isCompressedTexture||g.image[0].isCompressedTexture,Ue=g.image[0]&&g.image[0].isDataTexture,he=[];for(let se=0;se<6;se++)!me&&!Ue?he[se]=f(g.image[se],!0,a.maxCubemapSize):he[se]=Ue?g.image[se].image:g.image[se],he[se]=tt(g,he[se]);let be=he[0],He=n.convert(g.format,g.colorSpace),ze=n.convert(g.type),at=x(g.internalFormat,He,ze,g.normalized,g.colorSpace),U=g.isVideoTexture!==!0,ee=Z.__version===void 0||W===!0,oe=te.dataReady,Pe=T(g,be);Ye(e.TEXTURE_CUBE_MAP,g);let Be;if(me){U&&ee&&i.texStorage2D(e.TEXTURE_CUBE_MAP,Pe,at,be.width,be.height);for(let se=0;se<6;se++){Be=he[se].mipmaps;for(let ye=0;ye<Be.length;ye++){let We=Be[ye];g.format!==mi?He!==null?U?oe&&i.compressedTexSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye,0,0,We.width,We.height,He,We.data):i.compressedTexImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye,at,We.width,We.height,0,We.data):Qe("WebGLRenderer: Attempt to load unsupported compressed texture format in .setTextureCube()"):U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye,0,0,We.width,We.height,He,ze,We.data):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye,at,We.width,We.height,0,He,ze,We.data)}}}else{if(Be=g.mipmaps,U&&ee){Be.length>0&&Pe++;let se=it(he[0]);i.texStorage2D(e.TEXTURE_CUBE_MAP,Pe,at,se.width,se.height)}for(let se=0;se<6;se++)if(Ue){U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,0,0,0,he[se].width,he[se].height,He,ze,he[se].data):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,0,at,he[se].width,he[se].height,0,He,ze,he[se].data);for(let ye=0;ye<Be.length;ye++){let We=Be[ye].image[se].image;U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye+1,0,0,We.width,We.height,He,ze,We.data):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye+1,at,We.width,We.height,0,He,ze,We.data)}}else{U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,0,0,0,He,ze,he[se]):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,0,at,He,ze,he[se]);for(let ye=0;ye<Be.length;ye++){let We=Be[ye];U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye+1,0,0,He,ze,We.image[se]):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye+1,at,He,ze,We.image[se])}}}d(g)&&w(e.TEXTURE_CUBE_MAP),Z.__version=te.version,g.onUpdate&&g.onUpdate(g)}y.__version=g.version}function ge(y,g,N,W,te,Z){let fe=n.convert(N.format,N.colorSpace),B=n.convert(N.type),pe=x(N.internalFormat,fe,B,N.normalized,N.colorSpace),me=r.get(g),Ue=r.get(N);if(Ue.__renderTarget=g,!me.__hasExternalTextures){let he=Math.max(1,g.width>>Z),be=Math.max(1,g.height>>Z);te===e.TEXTURE_3D||te===e.TEXTURE_2D_ARRAY?i.texImage3D(te,Z,pe,he,be,g.depth,0,fe,B,null):i.texImage2D(te,Z,pe,he,be,0,fe,B,null)}i.bindFramebuffer(e.FRAMEBUFFER,y),P(g)?o.framebufferTexture2DMultisampleEXT(e.FRAMEBUFFER,W,te,Ue.__webglTexture,0,je(g)):(te===e.TEXTURE_2D||te>=e.TEXTURE_CUBE_MAP_POSITIVE_X&&te<=e.TEXTURE_CUBE_MAP_NEGATIVE_Z)&&e.framebufferTexture2D(e.FRAMEBUFFER,W,te,Ue.__webglTexture,Z),i.bindFramebuffer(e.FRAMEBUFFER,null)}function $e(y,g,N){if(e.bindRenderbuffer(e.RENDERBUFFER,y),g.depthBuffer){let W=g.depthTexture,te=W&&W.isDepthTexture?W.type:null,Z=E(g.stencilBuffer,te),fe=g.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT;P(g)?o.renderbufferStorageMultisampleEXT(e.RENDERBUFFER,je(g),Z,g.width,g.height):N?e.renderbufferStorageMultisample(e.RENDERBUFFER,je(g),Z,g.width,g.height):e.renderbufferStorage(e.RENDERBUFFER,Z,g.width,g.height),e.framebufferRenderbuffer(e.FRAMEBUFFER,fe,e.RENDERBUFFER,y)}else{let W=g.textures;for(let te=0;te<W.length;te++){let Z=W[te],fe=n.convert(Z.format,Z.colorSpace),B=n.convert(Z.type),pe=x(Z.internalFormat,fe,B,Z.normalized,Z.colorSpace);P(g)?o.renderbufferStorageMultisampleEXT(e.RENDERBUFFER,je(g),pe,g.width,g.height):N?e.renderbufferStorageMultisample(e.RENDERBUFFER,je(g),pe,g.width,g.height):e.renderbufferStorage(e.RENDERBUFFER,pe,g.width,g.height)}}e.bindRenderbuffer(e.RENDERBUFFER,null)}function ie(y,g,N){let W=g.isWebGLCubeRenderTarget===!0;if(i.bindFramebuffer(e.FRAMEBUFFER,y),!(g.depthTexture&&g.depthTexture.isDepthTexture))throw new Error("THREE.WebGLTextures: renderTarget.depthTexture must be an instance of THREE.DepthTexture.");let te=r.get(g.depthTexture);if(te.__renderTarget=g,(!te.__webglTexture||g.depthTexture.image.width!==g.width||g.depthTexture.image.height!==g.height)&&(g.depthTexture.image.width=g.width,g.depthTexture.image.height=g.height,g.depthTexture.needsUpdate=!0),W){if(te.__webglInit===void 0&&(te.__webglInit=!0,g.depthTexture.addEventListener("dispose",C)),te.__webglTexture===void 0){te.__webglTexture=e.createTexture(),i.bindTexture(e.TEXTURE_CUBE_MAP,te.__webglTexture),Ye(e.TEXTURE_CUBE_MAP,g.depthTexture);let me=n.convert(g.depthTexture.format),Ue=n.convert(g.depthTexture.type),he;g.depthTexture.format===ki?he=e.DEPTH_COMPONENT24:g.depthTexture.format===lr&&(he=e.DEPTH24_STENCIL8);for(let be=0;be<6;be++)e.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+be,0,he,g.width,g.height,0,me,Ue,null)}}else de(g.depthTexture,0);let Z=te.__webglTexture,fe=je(g),B=W?e.TEXTURE_CUBE_MAP_POSITIVE_X+N:e.TEXTURE_2D,pe=g.depthTexture.format===lr?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT;if(g.depthTexture.format===ki)P(g)?o.framebufferTexture2DMultisampleEXT(e.FRAMEBUFFER,pe,B,Z,0,fe):e.framebufferTexture2D(e.FRAMEBUFFER,pe,B,Z,0);else if(g.depthTexture.format===lr)P(g)?o.framebufferTexture2DMultisampleEXT(e.FRAMEBUFFER,pe,B,Z,0,fe):e.framebufferTexture2D(e.FRAMEBUFFER,pe,B,Z,0);else throw new Error("THREE.WebGLTextures: Unknown depthTexture format.")}function $(y){let g=r.get(y),N=y.isWebGLCubeRenderTarget===!0;if(g.__boundDepthTexture!==y.depthTexture){let W=y.depthTexture;if(g.__depthDisposeCallback&&g.__depthDisposeCallback(),W){let te=()=>{delete g.__boundDepthTexture,delete g.__depthDisposeCallback,W.removeEventListener("dispose",te)};W.addEventListener("dispose",te),g.__depthDisposeCallback=te}g.__boundDepthTexture=W}if(y.depthTexture&&!g.__autoAllocateDepthBuffer)if(N)for(let W=0;W<6;W++)ie(g.__webglFramebuffer[W],y,W);else{let W=y.texture.mipmaps;W&&W.length>0?ie(g.__webglFramebuffer[0],y,0):ie(g.__webglFramebuffer,y,0)}else if(N){g.__webglDepthbuffer=[];for(let W=0;W<6;W++)if(i.bindFramebuffer(e.FRAMEBUFFER,g.__webglFramebuffer[W]),g.__webglDepthbuffer[W]===void 0)g.__webglDepthbuffer[W]=e.createRenderbuffer(),$e(g.__webglDepthbuffer[W],y,!1);else{let te=y.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT,Z=g.__webglDepthbuffer[W];e.bindRenderbuffer(e.RENDERBUFFER,Z),e.framebufferRenderbuffer(e.FRAMEBUFFER,te,e.RENDERBUFFER,Z)}}else{let W=y.texture.mipmaps;if(W&&W.length>0?i.bindFramebuffer(e.FRAMEBUFFER,g.__webglFramebuffer[0]):i.bindFramebuffer(e.FRAMEBUFFER,g.__webglFramebuffer),g.__webglDepthbuffer===void 0)g.__webglDepthbuffer=e.createRenderbuffer(),$e(g.__webglDepthbuffer,y,!1);else{let te=y.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT,Z=g.__webglDepthbuffer;e.bindRenderbuffer(e.RENDERBUFFER,Z),e.framebufferRenderbuffer(e.FRAMEBUFFER,te,e.RENDERBUFFER,Z)}}i.bindFramebuffer(e.FRAMEBUFFER,null)}function ce(y,g,N){let W=r.get(y);g!==void 0&&ge(W.__webglFramebuffer,y,y.texture,e.COLOR_ATTACHMENT0,e.TEXTURE_2D,0),N!==void 0&&$(y)}function Me(y){let g=y.texture,N=r.get(y),W=r.get(g);y.addEventListener("dispose",m);let te=y.textures,Z=y.isWebGLCubeRenderTarget===!0,fe=te.length>1;if(fe||(W.__webglTexture===void 0&&(W.__webglTexture=e.createTexture()),W.__version=g.version,s.memory.textures++),Z){N.__webglFramebuffer=[];for(let B=0;B<6;B++)if(g.mipmaps&&g.mipmaps.length>0){N.__webglFramebuffer[B]=[];for(let pe=0;pe<g.mipmaps.length;pe++)N.__webglFramebuffer[B][pe]=e.createFramebuffer()}else N.__webglFramebuffer[B]=e.createFramebuffer()}else{if(g.mipmaps&&g.mipmaps.length>0){N.__webglFramebuffer=[];for(let B=0;B<g.mipmaps.length;B++)N.__webglFramebuffer[B]=e.createFramebuffer()}else N.__webglFramebuffer=e.createFramebuffer();if(fe)for(let B=0,pe=te.length;B<pe;B++){let me=r.get(te[B]);me.__webglTexture===void 0&&(me.__webglTexture=e.createTexture(),s.memory.textures++)}if(y.samples>0&&P(y)===!1){N.__webglMultisampledFramebuffer=e.createFramebuffer(),N.__webglColorRenderbuffer=[],i.bindFramebuffer(e.FRAMEBUFFER,N.__webglMultisampledFramebuffer);for(let B=0;B<te.length;B++){let pe=te[B];N.__webglColorRenderbuffer[B]=e.createRenderbuffer(),e.bindRenderbuffer(e.RENDERBUFFER,N.__webglColorRenderbuffer[B]);let me=n.convert(pe.format,pe.colorSpace),Ue=n.convert(pe.type),he=x(pe.internalFormat,me,Ue,pe.normalized,pe.colorSpace,y.isXRRenderTarget===!0),be=je(y);e.renderbufferStorageMultisample(e.RENDERBUFFER,be,he,y.width,y.height),e.framebufferRenderbuffer(e.FRAMEBUFFER,e.COLOR_ATTACHMENT0+B,e.RENDERBUFFER,N.__webglColorRenderbuffer[B])}e.bindRenderbuffer(e.RENDERBUFFER,null),y.depthBuffer&&(N.__webglDepthRenderbuffer=e.createRenderbuffer(),$e(N.__webglDepthRenderbuffer,y,!0)),i.bindFramebuffer(e.FRAMEBUFFER,null)}}if(Z){i.bindTexture(e.TEXTURE_CUBE_MAP,W.__webglTexture),Ye(e.TEXTURE_CUBE_MAP,g);for(let B=0;B<6;B++)if(g.mipmaps&&g.mipmaps.length>0)for(let pe=0;pe<g.mipmaps.length;pe++)ge(N.__webglFramebuffer[B][pe],y,g,e.COLOR_ATTACHMENT0,e.TEXTURE_CUBE_MAP_POSITIVE_X+B,pe);else ge(N.__webglFramebuffer[B],y,g,e.COLOR_ATTACHMENT0,e.TEXTURE_CUBE_MAP_POSITIVE_X+B,0);d(g)&&w(e.TEXTURE_CUBE_MAP),i.unbindTexture()}else if(fe){for(let B=0,pe=te.length;B<pe;B++){let me=te[B],Ue=r.get(me),he=e.TEXTURE_2D;(y.isWebGL3DRenderTarget||y.isWebGLArrayRenderTarget)&&(he=y.isWebGL3DRenderTarget?e.TEXTURE_3D:e.TEXTURE_2D_ARRAY),i.bindTexture(he,Ue.__webglTexture),Ye(he,me),ge(N.__webglFramebuffer,y,me,e.COLOR_ATTACHMENT0+B,he,0),d(me)&&w(he)}i.unbindTexture()}else{let B=e.TEXTURE_2D;if((y.isWebGL3DRenderTarget||y.isWebGLArrayRenderTarget)&&(B=y.isWebGL3DRenderTarget?e.TEXTURE_3D:e.TEXTURE_2D_ARRAY),i.bindTexture(B,W.__webglTexture),Ye(B,g),g.mipmaps&&g.mipmaps.length>0)for(let pe=0;pe<g.mipmaps.length;pe++)ge(N.__webglFramebuffer[pe],y,g,e.COLOR_ATTACHMENT0,B,pe);else ge(N.__webglFramebuffer,y,g,e.COLOR_ATTACHMENT0,B,0);d(g)&&w(B),i.unbindTexture()}y.depthBuffer&&$(y)}function Te(y){let g=y.textures;for(let N=0,W=g.length;N<W;N++){let te=g[N];if(d(te)){let Z=b(y),fe=r.get(te).__webglTexture;i.bindTexture(Z,fe),w(Z),i.unbindTexture()}}}let De=[],Ge=[];function Oe(y){if(y.samples>0){if(P(y)===!1){let g=y.textures,N=y.width,W=y.height,te=e.COLOR_BUFFER_BIT,Z=y.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT,fe=r.get(y),B=g.length>1;if(B)for(let me=0;me<g.length;me++)i.bindFramebuffer(e.FRAMEBUFFER,fe.__webglMultisampledFramebuffer),e.framebufferRenderbuffer(e.FRAMEBUFFER,e.COLOR_ATTACHMENT0+me,e.RENDERBUFFER,null),i.bindFramebuffer(e.FRAMEBUFFER,fe.__webglFramebuffer),e.framebufferTexture2D(e.DRAW_FRAMEBUFFER,e.COLOR_ATTACHMENT0+me,e.TEXTURE_2D,null,0);i.bindFramebuffer(e.READ_FRAMEBUFFER,fe.__webglMultisampledFramebuffer);let pe=y.texture.mipmaps;pe&&pe.length>0?i.bindFramebuffer(e.DRAW_FRAMEBUFFER,fe.__webglFramebuffer[0]):i.bindFramebuffer(e.DRAW_FRAMEBUFFER,fe.__webglFramebuffer);for(let me=0;me<g.length;me++){if(y.resolveDepthBuffer&&(y.depthBuffer&&(te|=e.DEPTH_BUFFER_BIT),y.stencilBuffer&&y.resolveStencilBuffer&&(te|=e.STENCIL_BUFFER_BIT)),B){e.framebufferRenderbuffer(e.READ_FRAMEBUFFER,e.COLOR_ATTACHMENT0,e.RENDERBUFFER,fe.__webglColorRenderbuffer[me]);let Ue=r.get(g[me]).__webglTexture;e.framebufferTexture2D(e.DRAW_FRAMEBUFFER,e.COLOR_ATTACHMENT0,e.TEXTURE_2D,Ue,0)}e.blitFramebuffer(0,0,N,W,0,0,N,W,te,e.NEAREST),l===!0&&(De.length=0,Ge.length=0,De.push(e.COLOR_ATTACHMENT0+me),y.depthBuffer&&y.storeMultisampledDepthBuffer===!1&&(De.push(Z),Ge.push(Z),e.invalidateFramebuffer(e.DRAW_FRAMEBUFFER,Ge)),e.invalidateFramebuffer(e.READ_FRAMEBUFFER,De))}if(i.bindFramebuffer(e.READ_FRAMEBUFFER,null),i.bindFramebuffer(e.DRAW_FRAMEBUFFER,null),B)for(let me=0;me<g.length;me++){i.bindFramebuffer(e.FRAMEBUFFER,fe.__webglMultisampledFramebuffer),e.framebufferRenderbuffer(e.FRAMEBUFFER,e.COLOR_ATTACHMENT0+me,e.RENDERBUFFER,fe.__webglColorRenderbuffer[me]);let Ue=r.get(g[me]).__webglTexture;i.bindFramebuffer(e.FRAMEBUFFER,fe.__webglFramebuffer),e.framebufferTexture2D(e.DRAW_FRAMEBUFFER,e.COLOR_ATTACHMENT0+me,e.TEXTURE_2D,Ue,0)}i.bindFramebuffer(e.DRAW_FRAMEBUFFER,fe.__webglMultisampledFramebuffer)}else if(y.depthBuffer&&y.storeMultisampledDepthBuffer===!1&&l){let g=y.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT;e.invalidateFramebuffer(e.DRAW_FRAMEBUFFER,[g])}}}function je(y){return Math.min(a.maxSamples,y.samples)}function P(y){let g=r.get(y);return y.samples>0&&t.has("WEBGL_multisampled_render_to_texture")===!0&&g.__useRenderToTexture!==!1}function At(y){let g=s.render.frame;u.get(y)!==g&&(u.set(y,g),y.update())}function tt(y,g){let N=y.colorSpace,W=y.format,te=y.type;return y.isCompressedTexture===!0||y.isVideoTexture===!0||N!==Mn&&N!==qi&&(dt.getTransfer(N)===_t?(W!==mi||te!==ri)&&Qe("WebGLTextures: sRGB encoded textures have to use RGBAFormat and UnsignedByteType."):Xe("WebGLTextures: Unsupported texture color space:",N)),g}function it(y){return typeof HTMLImageElement<"u"&&y instanceof HTMLImageElement?(h.width=y.naturalWidth||y.width,h.height=y.naturalHeight||y.height):typeof VideoFrame<"u"&&y instanceof VideoFrame?(h.width=y.displayWidth,h.height=y.displayHeight):(h.width=y.width,h.height=y.height),h}this.allocateTextureUnit=q,this.resetTextureUnits=Q,this.getTextureUnits=D,this.setTextureUnits=O,this.setTexture2D=de,this.setTexture2DArray=X,this.setTexture3D=K,this.setTextureCube=re,this.rebindTextures=ce,this.setupRenderTarget=Me,this.updateRenderTargetMipmap=Te,this.updateMultisampleRenderTarget=Oe,this.setupDepthRenderbuffer=$,this.setupFrameBufferTexture=ge,this.useMultisampledRTT=P,this.isReversedDepthBuffer=function(){return i.buffers.depth.getReversed()}}function fg(e,t){function i(r,a=qi){let n,s=dt.getTransfer(a);if(r===ri)return e.UNSIGNED_BYTE;if(r===uo)return e.UNSIGNED_SHORT_4_4_4_4;if(r===po)return e.UNSIGNED_SHORT_5_5_5_1;if(r===Zl)return e.UNSIGNED_INT_5_9_9_9_REV;if(r===$l)return e.UNSIGNED_INT_10F_11F_11F_REV;if(r===Jl)return e.BYTE;if(r===ql)return e.SHORT;if(r===fa)return e.UNSIGNED_SHORT;if(r===co)return e.INT;if(r===Ci)return e.UNSIGNED_INT;if(r===fi)return e.FLOAT;if(r===Ri)return e.HALF_FLOAT;if(r===eh)return e.ALPHA;if(r===th)return e.RGB;if(r===mi)return e.RGBA;if(r===ki)return e.DEPTH_COMPONENT;if(r===lr)return e.DEPTH_STENCIL;if(r===Ao)return e.RED;if(r===fo)return e.RED_INTEGER;if(r===ur)return e.RG;if(r===mo)return e.RG_INTEGER;if(r===go)return e.RGBA_INTEGER;if(r===hn||r===cn||r===un||r===dn)if(s===_t)if(n=t.get("WEBGL_compressed_texture_s3tc_srgb"),n!==null){if(r===hn)return n.COMPRESSED_SRGB_S3TC_DXT1_EXT;if(r===cn)return n.COMPRESSED_SRGB_ALPHA_S3TC_DXT1_EXT;if(r===un)return n.COMPRESSED_SRGB_ALPHA_S3TC_DXT3_EXT;if(r===dn)return n.COMPRESSED_SRGB_ALPHA_S3TC_DXT5_EXT}else return null;else if(n=t.get("WEBGL_compressed_texture_s3tc"),n!==null){if(r===hn)return n.COMPRESSED_RGB_S3TC_DXT1_EXT;if(r===cn)return n.COMPRESSED_RGBA_S3TC_DXT1_EXT;if(r===un)return n.COMPRESSED_RGBA_S3TC_DXT3_EXT;if(r===dn)return n.COMPRESSED_RGBA_S3TC_DXT5_EXT}else return null;if(r===Ss||r===ys||r===Es||r===ws)if(n=t.get("WEBGL_compressed_texture_pvrtc"),n!==null){if(r===Ss)return n.COMPRESSED_RGB_PVRTC_4BPPV1_IMG;if(r===ys)return n.COMPRESSED_RGB_PVRTC_2BPPV1_IMG;if(r===Es)return n.COMPRESSED_RGBA_PVRTC_4BPPV1_IMG;if(r===ws)return n.COMPRESSED_RGBA_PVRTC_2BPPV1_IMG}else return null;if(r===Ts||r===bs||r===Cs||r===Rs||r===Ps||r===gn||r===Ds)if(n=t.get("WEBGL_compressed_texture_etc"),n!==null){if(r===Ts||r===bs)return s===_t?n.COMPRESSED_SRGB8_ETC2:n.COMPRESSED_RGB8_ETC2;if(r===Cs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ETC2_EAC:n.COMPRESSED_RGBA8_ETC2_EAC;if(r===Rs)return n.COMPRESSED_R11_EAC;if(r===Ps)return n.COMPRESSED_SIGNED_R11_EAC;if(r===gn)return n.COMPRESSED_RG11_EAC;if(r===Ds)return n.COMPRESSED_SIGNED_RG11_EAC}else return null;if(r===Is||r===Ls||r===Ns||r===Us||r===Bs||r===Fs||r===Os||r===Hs||r===zs||r===Gs||r===Vs||r===ks||r===Ws||r===Qs)if(n=t.get("WEBGL_compressed_texture_astc"),n!==null){if(r===Is)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_4x4_KHR:n.COMPRESSED_RGBA_ASTC_4x4_KHR;if(r===Ls)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_5x4_KHR:n.COMPRESSED_RGBA_ASTC_5x4_KHR;if(r===Ns)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_5x5_KHR:n.COMPRESSED_RGBA_ASTC_5x5_KHR;if(r===Us)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_6x5_KHR:n.COMPRESSED_RGBA_ASTC_6x5_KHR;if(r===Bs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_6x6_KHR:n.COMPRESSED_RGBA_ASTC_6x6_KHR;if(r===Fs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_8x5_KHR:n.COMPRESSED_RGBA_ASTC_8x5_KHR;if(r===Os)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_8x6_KHR:n.COMPRESSED_RGBA_ASTC_8x6_KHR;if(r===Hs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_8x8_KHR:n.COMPRESSED_RGBA_ASTC_8x8_KHR;if(r===zs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_10x5_KHR:n.COMPRESSED_RGBA_ASTC_10x5_KHR;if(r===Gs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_10x6_KHR:n.COMPRESSED_RGBA_ASTC_10x6_KHR;if(r===Vs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_10x8_KHR:n.COMPRESSED_RGBA_ASTC_10x8_KHR;if(r===ks)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_10x10_KHR:n.COMPRESSED_RGBA_ASTC_10x10_KHR;if(r===Ws)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_12x10_KHR:n.COMPRESSED_RGBA_ASTC_12x10_KHR;if(r===Qs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_12x12_KHR:n.COMPRESSED_RGBA_ASTC_12x12_KHR}else return null;if(r===Xs||r===js||r===Ys)if(n=t.get("EXT_texture_compression_bptc"),n!==null){if(r===Xs)return s===_t?n.COMPRESSED_SRGB_ALPHA_BPTC_UNORM_EXT:n.COMPRESSED_RGBA_BPTC_UNORM_EXT;if(r===js)return n.COMPRESSED_RGB_BPTC_SIGNED_FLOAT_EXT;if(r===Ys)return n.COMPRESSED_RGB_BPTC_UNSIGNED_FLOAT_EXT}else return null;if(r===Ks||r===Js||r===vn||r===qs)if(n=t.get("EXT_texture_compression_rgtc"),n!==null){if(r===Ks)return n.COMPRESSED_RED_RGTC1_EXT;if(r===Js)return n.COMPRESSED_SIGNED_RED_RGTC1_EXT;if(r===vn)return n.COMPRESSED_RED_GREEN_RGTC2_EXT;if(r===qs)return n.COMPRESSED_SIGNED_RED_GREEN_RGTC2_EXT}else return null;return r===ma?e.UNSIGNED_INT_24_8:e[r]!==void 0?e[r]:null}return{convert:i}}var mg=`
void main() {

	gl_Position = vec4( position, 1.0 );

}`,gg=`
uniform sampler2DArray depthColor;
uniform float depthWidth;
uniform float depthHeight;

void main() {

	vec2 coord = vec2( gl_FragCoord.x / depthWidth, gl_FragCoord.y / depthHeight );

	if ( coord.x >= 1.0 ) {

		gl_FragDepth = texture( depthColor, vec3( coord.x - 1.0, coord.y, 1 ) ).r;

	} else {

		gl_FragDepth = texture( depthColor, vec3( coord.x, coord.y, 0 ) ).r;

	}

}`,vg=class{constructor(){this.texture=null,this.mesh=null,this.depthNear=0,this.depthFar=0}init(e,t){if(this.texture===null){let i=new _h(e.texture);(e.depthNear!==t.depthNear||e.depthFar!==t.depthFar)&&(this.depthNear=e.depthNear,this.depthFar=e.depthFar),this.texture=i}}getMesh(e){if(this.texture!==null&&this.mesh===null){let t=e.cameras[0].viewport,i=new Pi({vertexShader:mg,fragmentShader:gg,uniforms:{depthColor:{value:this.texture},depthWidth:{value:t.z},depthHeight:{value:t.w}}});this.mesh=new Lt(new En(20,20),i)}return this.mesh}reset(){this.texture=null,this.mesh=null}getDepthTexture(){return this.texture}},_g=class extends pr{constructor(e,t){super();let i=this,r=null,a=1,n=null,s="local-floor",o=1,l=null,h=null,u=null,p=null,c=null,A=null,_=typeof XRWebGLBinding<"u",M=new vg,f={},d=t.getContextAttributes(),w=null,b=null,x=[],E=[],T=new _e,C=null,m=null,S=new ii;S.viewport=new Dt;let H=new ii;H.viewport=new Dt;let I=[S,H],L=new md,Q=null,D=null;this.cameraAutoUpdate=!0,this.enabled=!1,this.isPresenting=!1,this.getController=function(j){let ae=x[j];return ae===void 0&&(ae=new Gn,x[j]=ae),ae.getTargetRaySpace()},this.getControllerGrip=function(j){let ae=x[j];return ae===void 0&&(ae=new Gn,x[j]=ae),ae.getGripSpace()},this.getHand=function(j){let ae=x[j];return ae===void 0&&(ae=new Gn,x[j]=ae),ae.getHandSpace()};function O(j){let ae=E.indexOf(j.inputSource);if(ae===-1)return;let J=x[ae];J!==void 0&&(J.update(j.inputSource,j.frame,l||n),J.dispatchEvent({type:j.type,data:j.inputSource}))}function q(){r.removeEventListener("select",O),r.removeEventListener("selectstart",O),r.removeEventListener("selectend",O),r.removeEventListener("squeeze",O),r.removeEventListener("squeezestart",O),r.removeEventListener("squeezeend",O),r.removeEventListener("end",q),r.removeEventListener("inputsourceschange",k);for(let j=0;j<x.length;j++){let ae=E[j];ae!==null&&(E[j]=null,x[j].disconnect(ae))}Q=null,D=null,M.reset();for(let j in f)delete f[j];if(e.setRenderTarget(w),c=null,p=null,u=null,r=null,b=null,Ye.stop(),i.isPresenting=!1,e.setPixelRatio(C),e.setSize(T.width,T.height,!1),m!==null){let j=m.camera;j.fov=m.fov,j.zoom=m.zoom,j.updateProjectionMatrix(),m=null}i.dispatchEvent({type:"sessionend"})}this.setFramebufferScaleFactor=function(j){a=j,i.isPresenting===!0&&Qe("WebXRManager: Cannot change framebuffer scale while presenting.")},this.setReferenceSpaceType=function(j){s=j,i.isPresenting===!0&&Qe("WebXRManager: Cannot change reference space type while presenting.")},this.getReferenceSpace=function(){return l||n},this.setReferenceSpace=function(j){l=j},this.getBaseLayer=function(){return p!==null?p:c},this.getBinding=function(){return u===null&&_&&(u=new XRWebGLBinding(r,t)),u},this.getFrame=function(){return A},this.getSession=function(){return r},this.setSession=async function(j){if(r=j,r!==null){if(w=e.getRenderTarget(),r.addEventListener("select",O),r.addEventListener("selectstart",O),r.addEventListener("selectend",O),r.addEventListener("squeeze",O),r.addEventListener("squeezestart",O),r.addEventListener("squeezeend",O),r.addEventListener("end",q),r.addEventListener("inputsourceschange",k),d.xrCompatible!==!0&&await t.makeXRCompatible(),C=e.getPixelRatio(),e.getSize(T),_&&"createProjectionLayer"in XRWebGLBinding.prototype){let ae=null,J=null,we=null;d.depth&&(we=d.stencil?t.DEPTH24_STENCIL8:t.DEPTH_COMPONENT24,ae=d.stencil?lr:ki,J=d.stencil?ma:Ci);let Fe={colorFormat:t.RGBA8,depthFormat:we,scaleFactor:a};u=this.getBinding(),p=u.createProjectionLayer(Fe),r.updateRenderState({layers:[p]}),e.setPixelRatio(1),e.setSize(p.textureWidth,p.textureHeight,!1),b=new vi(p.textureWidth,p.textureHeight,{format:mi,type:ri,depthTexture:new _a(p.textureWidth,p.textureHeight,J,void 0,void 0,void 0,void 0,void 0,void 0,ae),stencilBuffer:d.stencil,colorSpace:e.outputColorSpace,samples:d.antialias?4:0,resolveDepthBuffer:p.ignoreDepthValues===!1,resolveStencilBuffer:p.ignoreDepthValues===!1,storeMultisampledDepthBuffer:p.ignoreDepthValues===!1,storeMultisampledStencilBuffer:p.ignoreDepthValues===!1})}else{let ae={antialias:d.antialias,alpha:!0,depth:d.depth,stencil:d.stencil,framebufferScaleFactor:a};c=new XRWebGLLayer(r,t,ae),r.updateRenderState({baseLayer:c}),e.setPixelRatio(1),e.setSize(c.framebufferWidth,c.framebufferHeight,!1),b=new vi(c.framebufferWidth,c.framebufferHeight,{format:mi,type:ri,colorSpace:e.outputColorSpace,stencilBuffer:d.stencil,resolveDepthBuffer:c.ignoreDepthValues===!1,resolveStencilBuffer:c.ignoreDepthValues===!1,storeMultisampledDepthBuffer:c.ignoreDepthValues===!1,storeMultisampledStencilBuffer:c.ignoreDepthValues===!1})}b.isXRRenderTarget=!0,this.setFoveation(o),l=null,n=await r.requestReferenceSpace(s),Ye.setContext(r),Ye.start(),i.isPresenting=!0,i.dispatchEvent({type:"sessionstart"})}},this.getEnvironmentBlendMode=function(){if(r!==null)return r.environmentBlendMode},this.getDepthTexture=function(){return M.getDepthTexture()};function k(j){for(let ae=0;ae<j.removed.length;ae++){let J=j.removed[ae],we=E.indexOf(J);we>=0&&(E[we]=null,x[we].disconnect(J))}for(let ae=0;ae<j.added.length;ae++){let J=j.added[ae],we=E.indexOf(J);if(we===-1){for(let ge=0;ge<x.length;ge++)if(ge>=E.length){E.push(J),we=ge;break}else if(E[ge]===null){E[ge]=J,we=ge;break}if(we===-1)break}let Fe=x[we];Fe&&Fe.connect(J)}}let de=new F,X=new F;function K(j,ae,J){de.setFromMatrixPosition(ae.matrixWorld),X.setFromMatrixPosition(J.matrixWorld);let we=de.distanceTo(X),Fe=ae.projectionMatrix.elements,ge=J.projectionMatrix.elements,$e=Fe[14]/(Fe[10]-1),ie=Fe[14]/(Fe[10]+1),$=(Fe[9]+1)/Fe[5],ce=(Fe[9]-1)/Fe[5],Me=(Fe[8]-1)/Fe[0],Te=(ge[8]+1)/ge[0],De=$e*Me,Ge=$e*Te,Oe=we/(-Me+Te),je=Oe*-Me;if(ae.matrixWorld.decompose(j.position,j.quaternion,j.scale),j.translateX(je),j.translateZ(Oe),j.matrixWorld.compose(j.position,j.quaternion,j.scale),j.matrixWorldInverse.copy(j.matrixWorld).invert(),Fe[10]===-1)j.projectionMatrix.copy(ae.projectionMatrix),j.projectionMatrixInverse.copy(ae.projectionMatrixInverse);else{let P=$e+Oe,At=ie+Oe,tt=De-je,it=Ge+(we-je),y=$*ie/At*P,g=ce*ie/At*P;j.projectionMatrix.makePerspective(tt,it,y,g,P,At),j.projectionMatrixInverse.copy(j.projectionMatrix).invert()}}function re(j,ae){ae===null?j.matrixWorld.copy(j.matrix):j.matrixWorld.multiplyMatrices(ae.matrixWorld,j.matrix),j.matrixWorldInverse.copy(j.matrixWorld).invert()}this.updateCamera=function(j){if(r===null)return;let ae=j.near,J=j.far;M.texture!==null&&(M.depthNear>0&&(ae=M.depthNear),M.depthFar>0&&(J=M.depthFar)),L.near=H.near=S.near=ae,L.far=H.far=S.far=J,(Q!==L.near||D!==L.far)&&(r.updateRenderState({depthNear:L.near,depthFar:L.far}),Q=L.near,D=L.far),L.layers.mask=j.layers.mask|6,S.layers.mask=L.layers.mask&-5,H.layers.mask=L.layers.mask&-3;let we=j.parent,Fe=L.cameras;re(L,we);for(let ge=0;ge<Fe.length;ge++)re(Fe[ge],we);Fe.length===2?K(L,S,H):L.projectionMatrix.copy(S.projectionMatrix),m===null&&j.isPerspectiveCamera&&(m={camera:j,fov:j.fov,zoom:j.zoom}),ke(j,L,we)};function ke(j,ae,J){J===null?j.matrix.copy(ae.matrixWorld):(j.matrix.copy(J.matrixWorld),j.matrix.invert(),j.matrix.multiply(ae.matrixWorld)),j.matrix.decompose(j.position,j.quaternion,j.scale),j.updateMatrixWorld(!0),j.projectionMatrix.copy(ae.projectionMatrix),j.projectionMatrixInverse.copy(ae.projectionMatrixInverse),j.isPerspectiveCamera&&(j.fov=eo*2*Math.atan(1/j.projectionMatrix.elements[5]),j.zoom=1)}this.getCamera=function(){return L},this.getFoveation=function(){if(!(p===null&&c===null))return o},this.setFoveation=function(j){o=j,p!==null&&(p.fixedFoveation=j),c!==null&&c.fixedFoveation!==void 0&&(c.fixedFoveation=j)},this.hasDepthSensing=function(){return M.texture!==null},this.getDepthSensingMesh=function(){return M.getMesh(L)},this.getCameraTexture=function(j){return f[j]};let Ne=null;function mt(j,ae){if(h=ae.getViewerPose(l||n),A=ae,h!==null){let J=h.views;c!==null&&(e.setRenderTargetFramebuffer(b,c.framebuffer),e.setRenderTarget(b));let we=!1;J.length!==L.cameras.length&&(L.cameras.length=0,we=!0);for(let ge=0;ge<J.length;ge++){let $e=J[ge],ie=null;if(c!==null)ie=c.getViewport($e);else{let ce=u.getViewSubImage(p,$e);ie=ce.viewport,ge===0&&(e.setRenderTargetTextures(b,ce.colorTexture,ce.depthStencilTexture),e.setRenderTarget(b))}let $=I[ge];$===void 0&&($=new ii,$.layers.enable(ge),$.viewport=new Dt,I[ge]=$),$.matrix.fromArray($e.transform.matrix),$.matrix.decompose($.position,$.quaternion,$.scale),$.projectionMatrix.fromArray($e.projectionMatrix),$.projectionMatrixInverse.copy($.projectionMatrix).invert(),$.viewport.set(ie.x,ie.y,ie.width,ie.height),ge===0&&(L.matrix.copy($.matrix),L.matrix.decompose(L.position,L.quaternion,L.scale)),we===!0&&L.cameras.push($)}let Fe=r.enabledFeatures;if(Fe&&Fe.includes("depth-sensing")&&r.depthUsage=="gpu-optimized"&&_){u=i.getBinding();let ge=u.getDepthInformation(J[0]);ge&&ge.isValid&&ge.texture&&M.init(ge,r.renderState)}if(Fe&&Fe.includes("camera-access")&&_){e.state.unbindTexture(),u=i.getBinding();for(let ge=0;ge<J.length;ge++){let $e=J[ge].camera;if($e){let ie=f[$e];ie||(ie=new _h,f[$e]=ie);let $=u.getCameraImage($e);ie.sourceTexture=$}}}}for(let J=0;J<x.length;J++){let we=E[J],Fe=x[J];we!==null&&Fe!==void 0&&Fe.update(we,ae,l||n)}Ne&&Ne(j,ae),ae.detectedPlanes&&i.dispatchEvent({type:"planesdetected",data:ae}),A=null}let Ye=new Vh;Ye.setAnimationLoop(mt),this.setAnimationLoop=function(j){Ne=j},this.dispose=function(){}}},Mg=new xt,Kh=new et;Kh.set(-1,0,0,0,1,0,0,0,1);function xg(e,t){function i(f,d){f.matrixAutoUpdate===!0&&f.updateMatrix(),d.value.copy(f.matrix)}function r(f,d){d.color.getRGB(f.fogColor.value,Fh(e)),d.isFog?(f.fogNear.value=d.near,f.fogFar.value=d.far):d.isFogExp2&&(f.fogDensity.value=d.density)}function a(f,d,w,b,x){d.isNodeMaterial?d.uniformsNeedUpdate=!1:d.isMeshBasicMaterial?n(f,d):d.isMeshLambertMaterial?(n(f,d),d.envMap&&(f.envMapIntensity.value=d.envMapIntensity)):d.isMeshToonMaterial?(n(f,d),p(f,d)):d.isMeshPhongMaterial?(n(f,d),u(f,d),d.envMap&&(f.envMapIntensity.value=d.envMapIntensity)):d.isMeshStandardMaterial?(n(f,d),c(f,d),d.isMeshPhysicalMaterial&&A(f,d,x)):d.isMeshMatcapMaterial?(n(f,d),_(f,d)):d.isMeshDepthMaterial?n(f,d):d.isMeshDistanceMaterial?(n(f,d),M(f,d)):d.isMeshNormalMaterial?n(f,d):d.isLineBasicMaterial?(s(f,d),d.isLineDashedMaterial&&o(f,d)):d.isPointsMaterial?l(f,d,w,b):d.isSpriteMaterial?h(f,d):d.isShadowMaterial?(f.color.value.copy(d.color),f.opacity.value=d.opacity):d.isShaderMaterial&&(d.uniformsNeedUpdate=!1)}function n(f,d){f.opacity.value=d.opacity,d.color&&f.diffuse.value.copy(d.color),d.emissive&&f.emissive.value.copy(d.emissive).multiplyScalar(d.emissiveIntensity),d.map&&(f.map.value=d.map,i(d.map,f.mapTransform)),d.alphaMap&&(f.alphaMap.value=d.alphaMap,i(d.alphaMap,f.alphaMapTransform)),d.bumpMap&&(f.bumpMap.value=d.bumpMap,i(d.bumpMap,f.bumpMapTransform),f.bumpScale.value=d.bumpScale,d.side===Xt&&(f.bumpScale.value*=-1)),d.normalMap&&(f.normalMap.value=d.normalMap,i(d.normalMap,f.normalMapTransform),f.normalScale.value.copy(d.normalScale),d.side===Xt&&f.normalScale.value.negate()),d.displacementMap&&(f.displacementMap.value=d.displacementMap,i(d.displacementMap,f.displacementMapTransform),f.displacementScale.value=d.displacementScale,f.displacementBias.value=d.displacementBias),d.emissiveMap&&(f.emissiveMap.value=d.emissiveMap,i(d.emissiveMap,f.emissiveMapTransform)),d.specularMap&&(f.specularMap.value=d.specularMap,i(d.specularMap,f.specularMapTransform)),d.alphaTest>0&&(f.alphaTest.value=d.alphaTest);let w=t.get(d),b=w.envMap,x=w.envMapRotation;b&&(f.envMap.value=b,f.envMapRotation.value.setFromMatrix4(Mg.makeRotationFromEuler(x)).transpose(),b.isCubeTexture&&b.isRenderTargetTexture===!1&&f.envMapRotation.value.premultiply(Kh),f.reflectivity.value=d.reflectivity,f.ior.value=d.ior,f.refractionRatio.value=d.refractionRatio),d.lightMap&&(f.lightMap.value=d.lightMap,f.lightMapIntensity.value=d.lightMapIntensity,i(d.lightMap,f.lightMapTransform)),d.aoMap&&(f.aoMap.value=d.aoMap,f.aoMapIntensity.value=d.aoMapIntensity,i(d.aoMap,f.aoMapTransform))}function s(f,d){f.diffuse.value.copy(d.color),f.opacity.value=d.opacity,d.map&&(f.map.value=d.map,i(d.map,f.mapTransform))}function o(f,d){f.dashSize.value=d.dashSize,f.totalSize.value=d.dashSize+d.gapSize,f.scale.value=d.scale}function l(f,d,w,b){f.diffuse.value.copy(d.color),f.opacity.value=d.opacity,f.size.value=d.size*w,f.scale.value=b*.5,d.map&&(f.map.value=d.map,i(d.map,f.uvTransform)),d.alphaMap&&(f.alphaMap.value=d.alphaMap,i(d.alphaMap,f.alphaMapTransform)),d.alphaTest>0&&(f.alphaTest.value=d.alphaTest)}function h(f,d){f.diffuse.value.copy(d.color),f.opacity.value=d.opacity,f.rotation.value=d.rotation,d.map&&(f.map.value=d.map,i(d.map,f.mapTransform)),d.alphaMap&&(f.alphaMap.value=d.alphaMap,i(d.alphaMap,f.alphaMapTransform)),d.alphaTest>0&&(f.alphaTest.value=d.alphaTest)}function u(f,d){f.specular.value.copy(d.specular),f.shininess.value=Math.max(d.shininess,1e-4)}function p(f,d){d.gradientMap&&(f.gradientMap.value=d.gradientMap)}function c(f,d){f.metalness.value=d.metalness,d.metalnessMap&&(f.metalnessMap.value=d.metalnessMap,i(d.metalnessMap,f.metalnessMapTransform)),f.roughness.value=d.roughness,d.roughnessMap&&(f.roughnessMap.value=d.roughnessMap,i(d.roughnessMap,f.roughnessMapTransform)),d.envMap&&(f.envMapIntensity.value=d.envMapIntensity)}function A(f,d,w){f.ior.value=d.ior,d.sheen>0&&(f.sheenColor.value.copy(d.sheenColor).multiplyScalar(d.sheen),f.sheenRoughness.value=d.sheenRoughness,d.sheenColorMap&&(f.sheenColorMap.value=d.sheenColorMap,i(d.sheenColorMap,f.sheenColorMapTransform)),d.sheenRoughnessMap&&(f.sheenRoughnessMap.value=d.sheenRoughnessMap,i(d.sheenRoughnessMap,f.sheenRoughnessMapTransform))),d.clearcoat>0&&(f.clearcoat.value=d.clearcoat,f.clearcoatRoughness.value=d.clearcoatRoughness,d.clearcoatMap&&(f.clearcoatMap.value=d.clearcoatMap,i(d.clearcoatMap,f.clearcoatMapTransform)),d.clearcoatRoughnessMap&&(f.clearcoatRoughnessMap.value=d.clearcoatRoughnessMap,i(d.clearcoatRoughnessMap,f.clearcoatRoughnessMapTransform)),d.clearcoatNormalMap&&(f.clearcoatNormalMap.value=d.clearcoatNormalMap,i(d.clearcoatNormalMap,f.clearcoatNormalMapTransform),f.clearcoatNormalScale.value.copy(d.clearcoatNormalScale),d.side===Xt&&f.clearcoatNormalScale.value.negate())),d.dispersion>0&&(f.dispersion.value=d.dispersion),d.retroreflectivity>0&&(f.retroreflectivity.value=d.retroreflectivity),d.iridescence>0&&(f.iridescence.value=d.iridescence,f.iridescenceIOR.value=d.iridescenceIOR,f.iridescenceThicknessMinimum.value=d.iridescenceThicknessRange[0],f.iridescenceThicknessMaximum.value=d.iridescenceThicknessRange[1],d.iridescenceMap&&(f.iridescenceMap.value=d.iridescenceMap,i(d.iridescenceMap,f.iridescenceMapTransform)),d.iridescenceThicknessMap&&(f.iridescenceThicknessMap.value=d.iridescenceThicknessMap,i(d.iridescenceThicknessMap,f.iridescenceThicknessMapTransform))),d.transmission>0&&(f.transmission.value=d.transmission,f.transmissionSamplerMap.value=w.texture,f.transmissionSamplerSize.value.set(w.width,w.height),d.transmissionMap&&(f.transmissionMap.value=d.transmissionMap,i(d.transmissionMap,f.transmissionMapTransform)),f.thickness.value=d.thickness,d.thicknessMap&&(f.thicknessMap.value=d.thicknessMap,i(d.thicknessMap,f.thicknessMapTransform)),f.attenuationDistance.value=d.attenuationDistance,f.attenuationColor.value.copy(d.attenuationColor)),d.anisotropy>0&&(f.anisotropyVector.value.set(d.anisotropy*Math.cos(d.anisotropyRotation),d.anisotropy*Math.sin(d.anisotropyRotation)),d.anisotropyMap&&(f.anisotropyMap.value=d.anisotropyMap,i(d.anisotropyMap,f.anisotropyMapTransform))),f.specularIntensity.value=d.specularIntensity,f.specularColor.value.copy(d.specularColor),d.specularColorMap&&(f.specularColorMap.value=d.specularColorMap,i(d.specularColorMap,f.specularColorMapTransform)),d.specularIntensityMap&&(f.specularIntensityMap.value=d.specularIntensityMap,i(d.specularIntensityMap,f.specularIntensityMapTransform))}function _(f,d){d.matcap&&(f.matcap.value=d.matcap)}function M(f,d){let w=t.get(d).light;f.referencePosition.value.setFromMatrixPosition(w.matrixWorld),f.nearDistance.value=w.shadow.camera.near,f.farDistance.value=w.shadow.camera.far}return{refreshFogUniforms:r,refreshMaterialUniforms:a}}function Sg(e,t,i,r){let a={},n={},s=[],o=e.getParameter(e.MAX_UNIFORM_BUFFER_BINDINGS);function l(x,E){let T=E.program;r.uniformBlockBinding(x,T)}function h(x,E){let T=a[x.id];T===void 0&&(f(x),T=u(x),a[x.id]=T,x.addEventListener("dispose",w));let C=E.program;r.updateUBOMapping(x,C);let m=t.render.frame;n[x.id]!==m&&(c(x),n[x.id]=m)}function u(x){let E=p();x.__bindingPointIndex=E;let T=e.createBuffer(),C=x.__size,m=x.usage;return e.bindBuffer(e.UNIFORM_BUFFER,T),e.bufferData(e.UNIFORM_BUFFER,C,m),e.bindBuffer(e.UNIFORM_BUFFER,null),e.bindBufferBase(e.UNIFORM_BUFFER,E,T),T}function p(){for(let x=0;x<o;x++)if(s.indexOf(x)===-1)return s.push(x),x;return Xe("WebGLRenderer: Maximum number of simultaneously usable uniforms groups reached."),0}function c(x){let E=a[x.id],T=x.uniforms,C=x.__cache;e.bindBuffer(e.UNIFORM_BUFFER,E);for(let m=0,S=T.length;m<S;m++){let H=T[m];if(Array.isArray(H))for(let I=0,L=H.length;I<L;I++)A(H[I],m,I,C);else A(H,m,0,C)}e.bindBuffer(e.UNIFORM_BUFFER,null)}function A(x,E,T,C){if(M(x,E,T,C)===!0){let m=x.__offset,S=x.value;if(Array.isArray(S)){let H=0;for(let I=0;I<S.length;I++){let L=S[I],Q=d(L);_(L,x.__data,H),typeof L!="number"&&typeof L!="boolean"&&!L.isMatrix3&&!ArrayBuffer.isView(L)&&(H+=Q.storage/Float32Array.BYTES_PER_ELEMENT)}}else _(S,x.__data,0);e.bufferSubData(e.UNIFORM_BUFFER,m,x.__data)}}function _(x,E,T){typeof x=="number"||typeof x=="boolean"?E[0]=x:x.isMatrix3?(E[0]=x.elements[0],E[1]=x.elements[1],E[2]=x.elements[2],E[3]=0,E[4]=x.elements[3],E[5]=x.elements[4],E[6]=x.elements[5],E[7]=0,E[8]=x.elements[6],E[9]=x.elements[7],E[10]=x.elements[8],E[11]=0):ArrayBuffer.isView(x)?E.set(new x.constructor(x.buffer,x.byteOffset,E.length)):x.toArray(E,T)}function M(x,E,T,C){let m=x.value,S=E+"_"+T;if(C[S]===void 0)return typeof m=="number"||typeof m=="boolean"?C[S]=m:ArrayBuffer.isView(m)?C[S]=m.slice():C[S]=m.clone(),!0;{let H=C[S];if(typeof m=="number"||typeof m=="boolean"){if(H!==m)return C[S]=m,!0}else{if(ArrayBuffer.isView(m))return!0;if(H.equals(m)===!1)return H.copy(m),!0}}return!1}function f(x){let E=x.uniforms,T=0,C=16;for(let S=0,H=E.length;S<H;S++){let I=Array.isArray(E[S])?E[S]:[E[S]];for(let L=0,Q=I.length;L<Q;L++){let D=I[L],O=Array.isArray(D.value)?D.value:[D.value];for(let q=0,k=O.length;q<k;q++){let de=O[q],X=d(de),K=T%C,re=K%X.boundary,ke=K+re;T+=re,ke!==0&&C-ke<X.storage&&(T+=C-ke),D.__data=new Float32Array(X.storage/Float32Array.BYTES_PER_ELEMENT),D.__offset=T,T+=X.storage}}}let m=T%C;return m>0&&(T+=C-m),x.__size=T,x.__cache={},this}function d(x){let E={boundary:0,storage:0};return typeof x=="number"||typeof x=="boolean"?(E.boundary=4,E.storage=4):x.isVector2?(E.boundary=8,E.storage=8):x.isVector3||x.isColor?(E.boundary=16,E.storage=12):x.isVector4?(E.boundary=16,E.storage=16):x.isMatrix3?(E.boundary=48,E.storage=48):x.isMatrix4?(E.boundary=64,E.storage=64):x.isTexture?Qe("WebGLRenderer: Texture samplers can not be part of an uniforms group."):ArrayBuffer.isView(x)?(E.boundary=16,E.storage=x.byteLength):Qe("WebGLRenderer: Unsupported uniform value type.",x),E}function w(x){let E=x.target;E.removeEventListener("dispose",w);let T=s.indexOf(E.__bindingPointIndex);s.splice(T,1),e.deleteBuffer(a[E.id]),delete a[E.id],delete n[E.id]}function b(){for(let x in a)e.deleteBuffer(a[x]);s=[],a={},n={}}return{bind:l,update:h,dispose:b}}var yg=new Uint16Array([12469,15057,12620,14925,13266,14620,13807,14376,14323,13990,14545,13625,14713,13328,14840,12882,14931,12528,14996,12233,15039,11829,15066,11525,15080,11295,15085,10976,15082,10705,15073,10495,13880,14564,13898,14542,13977,14430,14158,14124,14393,13732,14556,13410,14702,12996,14814,12596,14891,12291,14937,11834,14957,11489,14958,11194,14943,10803,14921,10506,14893,10278,14858,9960,14484,14039,14487,14025,14499,13941,14524,13740,14574,13468,14654,13106,14743,12678,14818,12344,14867,11893,14889,11509,14893,11180,14881,10751,14852,10428,14812,10128,14765,9754,14712,9466,14764,13480,14764,13475,14766,13440,14766,13347,14769,13070,14786,12713,14816,12387,14844,11957,14860,11549,14868,11215,14855,10751,14825,10403,14782,10044,14729,9651,14666,9352,14599,9029,14967,12835,14966,12831,14963,12804,14954,12723,14936,12564,14917,12347,14900,11958,14886,11569,14878,11247,14859,10765,14828,10401,14784,10011,14727,9600,14660,9289,14586,8893,14508,8533,15111,12234,15110,12234,15104,12216,15092,12156,15067,12010,15028,11776,14981,11500,14942,11205,14902,10752,14861,10393,14812,9991,14752,9570,14682,9252,14603,8808,14519,8445,14431,8145,15209,11449,15208,11451,15202,11451,15190,11438,15163,11384,15117,11274,15055,10979,14994,10648,14932,10343,14871,9936,14803,9532,14729,9218,14645,8742,14556,8381,14461,8020,14365,7603,15273,10603,15272,10607,15267,10619,15256,10631,15231,10614,15182,10535,15118,10389,15042,10167,14963,9787,14883,9447,14800,9115,14710,8665,14615,8318,14514,7911,14411,7507,14279,7198,15314,9675,15313,9683,15309,9712,15298,9759,15277,9797,15229,9773,15166,9668,15084,9487,14995,9274,14898,8910,14800,8539,14697,8234,14590,7790,14479,7409,14367,7067,14178,6621,15337,8619,15337,8631,15333,8677,15325,8769,15305,8871,15264,8940,15202,8909,15119,8775,15022,8565,14916,8328,14804,8009,14688,7614,14569,7287,14448,6888,14321,6483,14088,6171,15350,7402,15350,7419,15347,7480,15340,7613,15322,7804,15287,7973,15229,8057,15148,8012,15046,7846,14933,7611,14810,7357,14682,7069,14552,6656,14421,6316,14251,5948,14007,5528,15356,5942,15356,5977,15353,6119,15348,6294,15332,6551,15302,6824,15249,7044,15171,7122,15070,7050,14949,6861,14818,6611,14679,6349,14538,6067,14398,5651,14189,5311,13935,4958,15359,4123,15359,4153,15356,4296,15353,4646,15338,5160,15311,5508,15263,5829,15188,6042,15088,6094,14966,6001,14826,5796,14678,5543,14527,5287,14377,4985,14133,4586,13869,4257,15360,1563,15360,1642,15358,2076,15354,2636,15341,3350,15317,4019,15273,4429,15203,4732,15105,4911,14981,4932,14836,4818,14679,4621,14517,4386,14359,4156,14083,3795,13808,3437,15360,122,15360,137,15358,285,15355,636,15344,1274,15322,2177,15281,2765,15215,3223,15120,3451,14995,3569,14846,3567,14681,3466,14511,3305,14344,3121,14037,2800,13753,2467,15360,0,15360,1,15359,21,15355,89,15346,253,15325,479,15287,796,15225,1148,15133,1492,15008,1749,14856,1882,14685,1886,14506,1783,14324,1608,13996,1398,13702,1183]),xi=null;function Eg(){return xi===null&&(xi=new gh(yg,16,16,ur,Ri),xi.name="DFG_LUT",xi.minFilter=zt,xi.magFilter=zt,xi.wrapS=zi,xi.wrapT=zi,xi.generateMipmaps=!1,xi.needsUpdate=!0),xi}var wg=class{constructor(e={}){let{canvas:t=Nc(),context:i=null,depth:r=!0,stencil:a=!1,alpha:n=!1,antialias:s=!1,premultipliedAlpha:o=!0,preserveDrawingBuffer:l=!1,powerPreference:h="default",failIfMajorPerformanceCaveat:u=!1,reversedDepthBuffer:p=!1,outputBufferType:c=ri}=e;this.isWebGLRenderer=!0;let A;if(i!==null){if(typeof WebGLRenderingContext<"u"&&i instanceof WebGLRenderingContext)throw new Error("THREE.WebGLRenderer: WebGL 1 is not supported since r163.");A=i.getContextAttributes().alpha}else A=n;let _=c,M=new Set([go,mo,fo]),f=new Set([ri,Ci,fa,ma,uo,po]),d=new Uint32Array(4),w=new Int32Array(4),b=new F,x=null,E=null,T=[],C=[],m=null;this.domElement=t,this.debug={checkShaderErrors:!0,diagnostics:{keywords:!1},onShaderError:null},this.autoClear=!0,this.autoClearColor=!0,this.autoClearDepth=!0,this.autoClearStencil=!0,this.sortObjects=!0,this.clippingPlanes=[],this.localClippingEnabled=!1,this.toneMapping=gi,this.toneMappingExposure=1,this.transmissionResolutionScale=1;let S=this,H=!1,I=null,L=null,Q=null,D=null;this._outputColorSpace=ti;let O=0,q=0,k=null,de=-1,X=null,K=new Dt,re=new Dt,ke=null,Ne=new Ze(0),mt=0,Ye=t.width,j=t.height,ae=1,J=null,we=null,Fe=new Dt(0,0,Ye,j),ge=new Dt(0,0,Ye,j),$e=!1,ie=new xo,$=!1,ce=!1,Me=new xt,Te=new F,De=new Dt,Ge={background:null,fog:null,environment:null,overrideMaterial:null,isScene:!0},Oe=!1;function je(){return k===null?ae:1}let P=i;function At(v,R){return t.getContext(v,R)}let tt,it,y,g,N,W,te,Z,fe,B,pe,me,Ue,he,be,He,ze,at,U,ee,oe,Pe,Be;try{let v={alpha:!0,depth:r,stencil:a,antialias:s,premultipliedAlpha:o,preserveDrawingBuffer:l,powerPreference:h,failIfMajorPerformanceCaveat:u};if("setAttribute"in t&&t.setAttribute("data-engine","three.js r186"),t.addEventListener("webglcontextlost",We,!1),t.addEventListener("webglcontextrestored",Ct,!1),t.addEventListener("webglcontextcreationerror",ct,!1),P===null){let R="webgl2";if(P=At(R,v),P===null)throw At(R)?new Error("THREE.WebGLRenderer: Error creating WebGL context with your selected attributes."):new Error("THREE.WebGLRenderer: Error creating WebGL context.")}se()}catch(v){throw t.removeEventListener("webglcontextlost",We,!1),t.removeEventListener("webglcontextrestored",Ct,!1),t.removeEventListener("webglcontextcreationerror",ct,!1),Xe("WebGLRenderer: "+v.message),v}function se(){tt=new Ef(P),tt.init(),oe=new fg(P,tt),it=new Af(P,tt,e,oe),y=new pg(P,tt),it.reversedDepthBuffer&&p&&y.buffers.depth.setReversed(!0),L=P.createFramebuffer(),Q=P.createFramebuffer(),D=P.createFramebuffer(),g=new bf(P),N=new $m,W=new Ag(P,tt,y,N,it,oe,g),te=new yf(S),Z=new Cd(P),Pe=new df(P,Z),fe=new wf(P,Z,g,Pe),B=new Rf(P,fe,Z,Pe,g),at=new Cf(P,it,W),be=new ff(N),pe=new Zm(S,te,tt,it,Pe,be),me=new xg(S,N),Ue=new tg,he=new og(tt),ze=new uf(S,te,y,B,A,o),He=new dg(S,B,it),Be=new Sg(P,g,it,y),U=new pf(P,tt,g),ee=new Tf(P,tt,g),g.programs=pe.programs,S.capabilities=it,S.extensions=tt,S.properties=N,S.renderLists=Ue,S.shadowMap=He,S.state=y,S.info=g}_!==ri&&(m=new Df(_,t.width,t.height,s,r,a));let ye=new _g(S,P);this.xr=ye,this.getContext=function(){return P},this.getContextAttributes=function(){return P.getContextAttributes()},this.forceContextLoss=function(){let v=tt.get("WEBGL_lose_context");v&&v.loseContext()},this.forceContextRestore=function(){let v=tt.get("WEBGL_lose_context");v&&v.restoreContext()},this.getPixelRatio=function(){return ae},this.setPixelRatio=function(v){v!==void 0&&(ae=v,this.setSize(Ye,j,!1))},this.getSize=function(v){return v.set(Ye,j)},this.setSize=function(v,R,G=!0){if(ye.isPresenting){Qe("WebGLRenderer: Can't change size while VR device is presenting.");return}Ye=v,j=R,t.width=Math.floor(v*ae),t.height=Math.floor(R*ae),G===!0&&(t.style.width=v+"px",t.style.height=R+"px"),m!==null&&m.setSize(t.width,t.height),this.setViewport(0,0,v,R)},this.getDrawingBufferSize=function(v){return v.set(Ye*ae,j*ae).floor()},this.setDrawingBufferSize=function(v,R,G){Ye=v,j=R,ae=G,t.width=Math.floor(v*G),t.height=Math.floor(R*G),this.setViewport(0,0,v,R)},this.setEffects=function(v){if(_===ri){Xe("WebGLRenderer: setEffects() requires outputBufferType set to HalfFloatType or FloatType.");return}if(v){for(let R=0;R<v.length;R++)if(v[R].isOutputPass===!0){Qe("WebGLRenderer: OutputPass is not needed in setEffects(). Tone mapping and color space conversion are applied automatically.");break}}m.setEffects(v||[])},this.getCurrentViewport=function(v){return v.copy(K)},this.getViewport=function(v){return v.copy(Fe)},this.setViewport=function(v,R,G,V){v.isVector4?Fe.set(v.x,v.y,v.z,v.w):Fe.set(v,R,G,V),y.viewport(K.copy(Fe).multiplyScalar(ae).round())},this.getScissor=function(v){return v.copy(ge)},this.setScissor=function(v,R,G,V){v.isVector4?ge.set(v.x,v.y,v.z,v.w):ge.set(v,R,G,V),y.scissor(re.copy(ge).multiplyScalar(ae).round())},this.getScissorTest=function(){return $e},this.setScissorTest=function(v){y.setScissorTest($e=v)},this.setOpaqueSort=function(v){J=v},this.setTransparentSort=function(v){we=v},this.getClearColor=function(v){return v.copy(ze.getClearColor())},this.setClearColor=function(){ze.setClearColor(...arguments)},this.getClearAlpha=function(){return ze.getClearAlpha()},this.setClearAlpha=function(){ze.setClearAlpha(...arguments)},this.clear=function(v=!0,R=!0,G=!0){let V=0;if(v){let z=!1;if(k!==null){let le=k.texture.format;z=M.has(le)}if(z){let le=k.texture.type,Ae=f.has(le),Se=ze.getClearColor(),Ee=ze.getClearAlpha(),Ve=Se.r,Ke=Se.g,ve=Se.b;Ae?(d[0]=Ve,d[1]=Ke,d[2]=ve,d[3]=Ee,P.clearBufferuiv(P.COLOR,0,d)):(w[0]=Ve,w[1]=Ke,w[2]=ve,w[3]=Ee,P.clearBufferiv(P.COLOR,0,w))}else V|=P.COLOR_BUFFER_BIT}R&&(V|=P.DEPTH_BUFFER_BIT,this.state.buffers.depth.setMask(!0)),G&&(V|=P.STENCIL_BUFFER_BIT,this.state.buffers.stencil.setMask(4294967295)),V!==0&&P.clear(V)},this.clearColor=function(){this.clear(!0,!1,!1)},this.clearDepth=function(){this.clear(!1,!0,!1)},this.clearStencil=function(){this.clear(!1,!1,!0)},this.setNodesHandler=function(v){v.setRenderer(this),I=v},this.dispose=function(){t.removeEventListener("webglcontextlost",We,!1),t.removeEventListener("webglcontextrestored",Ct,!1),t.removeEventListener("webglcontextcreationerror",ct,!1),ze.dispose(),Ue.dispose(),he.dispose(),N.dispose(),te.dispose(),B.dispose(),Pe.dispose(),Be.dispose(),pe.dispose(),ye.dispose(),ye.removeEventListener("sessionstart",Pa),ye.removeEventListener("sessionend",Xr),Li.stop()};function We(v){v.preventDefault(),Oo("WebGLRenderer: Context Lost."),H=!0}function Ct(){Oo("WebGLRenderer: Context Restored."),H=!1;let v=g.autoReset,R=He.enabled,G=He.autoUpdate,V=He.needsUpdate,z=He.type;se(),g.autoReset=v,He.enabled=R,He.autoUpdate=G,He.needsUpdate=V,He.type=z}function ct(v){Xe("WebGLRenderer: A WebGL context could not be created. Reason: ",v.statusMessage)}function Gt(v){let R=v.target;R.removeEventListener("dispose",Gt),jt(R)}function jt(v){Ra(v),N.remove(v)}function Ra(v){let R=N.get(v).programs;R!==void 0&&(R.forEach(function(G){pe.releaseProgram(G)}),v.isShaderMaterial&&pe.releaseShaderCache(v))}this.renderBufferDirect=function(v,R,G,V,z,le){R===null&&(R=Ge);let Ae=z.isMesh&&z.matrixWorld.determinantAffine()<0,Se=Tt(v,R,G,V,z);y.setMaterial(V,Ae);let Ee=G.index,Ve=1;if(V.wireframe===!0){if(Ee=fe.getWireframeAttribute(G),Ee===void 0)return;Ve=2}let Ke=G.drawRange,ve=G.attributes.position,xe=Ke.start*Ve,qe=(Ke.start+Ke.count)*Ve;le!==null&&(xe=Math.max(xe,le.start*Ve),qe=Math.min(qe,(le.start+le.count)*Ve)),Ee!==null?(xe=Math.max(xe,0),qe=Math.min(qe,Ee.count)):ve!=null&&(xe=Math.max(xe,0),qe=Math.min(qe,ve.count));let ft=qe-xe;if(ft<0||ft===1/0)return;Pe.setup(z,V,Se,G,Ee);let pt,ut=U;if(Ee!==null&&(pt=Z.get(Ee),ut=ee,ut.setIndex(pt)),z.isMesh)V.wireframe===!0?(y.setLineWidth(V.wireframeLinewidth*je()),ut.setMode(P.LINES)):ut.setMode(P.TRIANGLES);else if(z.isLine){let Mt=V.linewidth;Mt===void 0&&(Mt=1),y.setLineWidth(Mt*je()),z.isLineSegments?ut.setMode(P.LINES):z.isLineLoop?ut.setMode(P.LINE_LOOP):ut.setMode(P.LINE_STRIP)}else z.isPoints?ut.setMode(P.POINTS):z.isSprite&&ut.setMode(P.TRIANGLES);if(z.isBatchedMesh)if(tt.get("WEBGL_multi_draw"))ut.renderMultiDraw(z._multiDrawStarts,z._multiDrawCounts,z._multiDrawCount);else{let Mt=z._multiDrawStarts,Le=z._multiDrawCounts,Pt=z._multiDrawCount,_i=Ee?Z.get(Ee).bytesPerElement:1,kt=N.get(V).currentProgram.getUniforms();for(let qt=0;qt<Pt;qt++)kt.setValue(P,"_gl_DrawID",qt),ut.render(Mt[qt]/_i,Le[qt])}else if(z.isInstancedMesh)ut.renderInstances(xe,ft,z.count);else if(G.isInstancedBufferGeometry){let Mt=G._maxInstanceCount!==void 0?G._maxInstanceCount:1/0,Le=Math.min(G.instanceCount,Mt);ut.renderInstances(xe,ft,Le)}else ut.render(xe,ft)};function fr(v,R,G,V){I!==null&&v.isNodeMaterial&&I.setObject(V,v),$===!0&&be.setState(v,G,!1),v.transparent===!0&&v.side===Hi&&v.forceSinglePass===!1?(v.side=Xt,v.needsUpdate=!0,lt(v,R,V),v.side=hr,v.needsUpdate=!0,lt(v,R,V),v.side=Hi):lt(v,R,V)}this.compile=function(v,R,G=null){G===null&&(G=v),I!==null&&I.renderStart(v,R,G),E=he.get(G),E.init(R),C.push(E),G.traverseVisible(function(z){z.isLight&&z.layers.test(R.layers)&&(E.pushLight(z),z.castShadow&&E.pushShadow(z))}),v!==G&&v.traverseVisible(function(z){z.isLight&&z.layers.test(R.layers)&&(E.pushLight(z),z.castShadow&&E.pushShadow(z))}),E.setupLights(),I!==null&&I.updateLights(E.state.lightsArray),ce=this.localClippingEnabled,$=be.init(this.clippingPlanes,ce),$===!0&&be.setGlobalState(this.clippingPlanes,R),I!==null&&He.render(E.state.shadowsArray,G,R);let V=new Set;return v.traverse(function(z){if(!(z.isMesh||z.isPoints||z.isLine||z.isSprite))return;let le=z.material;if(le)if(Array.isArray(le))for(let Ae=0;Ae<le.length;Ae++){let Se=le[Ae];fr(Se,G,R,z),V.add(Se)}else fr(le,G,R,z),V.add(le)}),E=C.pop(),I!==null&&I.renderEnd(),V},this.compileAsync=function(v,R,G=null){let V=this.compile(v,R,G);return new Promise(z=>{function le(){if(V.forEach(function(Ae){let Se=N.get(Ae).currentProgram;(Se===void 0||Se.isReady())&&V.delete(Ae)}),V.size===0){z(v);return}setTimeout(le,10)}tt.get("KHR_parallel_shader_compile")!==null?le():setTimeout(le,10)})};let Qr=null;function mr(v){Qr&&Qr(v)}function Pa(){Li.stop()}function Xr(){Li.start()}let Li=new Vh;Li.setAnimationLoop(mr),typeof self<"u"&&Li.setContext(self),this.setAnimationLoop=function(v){Qr=v,ye.setAnimationLoop(v),v===null?Li.stop():Li.start()},ye.addEventListener("sessionstart",Pa),ye.addEventListener("sessionend",Xr),this.render=function(v,R){if(R!==void 0&&R.isCamera!==!0){Xe("WebGLRenderer.render: camera is not an instance of THREE.Camera.");return}if(H===!0)return;I!==null&&I.renderStart(v,R);let G=ye.enabled===!0&&ye.isPresenting===!0,V=m!==null&&(k===null||G)&&m.begin(S,k);if(v.matrixWorldAutoUpdate===!0&&v.updateMatrixWorld(),R.parent===null&&R.matrixWorldAutoUpdate===!0&&R.updateMatrixWorld(),ye.enabled===!0&&ye.isPresenting===!0&&(m===null||m.isCompositing()===!1)&&(ye.cameraAutoUpdate===!0&&ye.updateCamera(R),R=ye.getCamera()),v.isScene===!0&&v.onBeforeRender(S,v,R,k),E=he.get(v,C.length),E.init(R),E.state.textureUnits=W.getTextureUnits(),C.push(E),Me.multiplyMatrices(R.projectionMatrix,R.matrixWorldInverse),ie.setFromProjectionMatrix(Me,wi,R.reversedDepth),ce=this.localClippingEnabled,$=be.init(this.clippingPlanes,ce),x=Ue.get(v,T.length),x.init(),T.push(x),ye.enabled===!0&&ye.isPresenting===!0){let le=S.xr.getDepthSensingMesh();le!==null&&Y(le,R,-1/0,S.sortObjects)}Y(v,R,0,S.sortObjects),x.finish(),I!==null&&I.updateLights(E.state.lightsArray),S.sortObjects===!0&&x.sort(J,we),Oe=ye.enabled===!1||ye.isPresenting===!1||ye.hasDepthSensing()===!1,Oe&&ze.addToRenderList(x,v),this.info.render.frame++,this.info.autoReset===!0&&this.info.reset(),$===!0&&be.beginShadows();let z=E.state.shadowsArray;if(He.render(z,v,R),$===!0&&be.endShadows(),(V&&m.hasRenderPass())===!1){let le=x.opaque,Ae=x.transmissive;if(E.setupLights(),R.isArrayCamera){let Se=R.cameras;if(Ae.length>0)for(let Ee=0,Ve=Se.length;Ee<Ve;Ee++){let Ke=Se[Ee];ue(le,Ae,v,Ke)}Oe&&ze.render(v);for(let Ee=0,Ve=Se.length;Ee<Ve;Ee++){let Ke=Se[Ee];ne(x,v,Ke,Ke.viewport)}}else Ae.length>0&&ue(le,Ae,v,R),Oe&&ze.render(v),ne(x,v,R)}k!==null&&q===0&&(W.updateMultisampleRenderTarget(k),W.updateRenderTargetMipmap(k)),V&&m.end(S),v.isScene===!0&&v.onAfterRender(S,v,R),Pe.resetDefaultState(),de=-1,X=null,C.pop(),C.length>0?(E=C[C.length-1],W.setTextureUnits(E.state.textureUnits),$===!0&&be.setGlobalState(S.clippingPlanes,E.state.camera)):E=null,T.pop(),T.length>0?x=T[T.length-1]:x=null,I!==null&&I.renderEnd()};function Y(v,R,G,V){if(v.visible===!1)return;if(v.layers.test(R.layers)){if(v.isGroup)G=v.renderOrder;else if(v.isLOD)v.autoUpdate===!0&&v.update(R);else if(v.isLightProbeGrid)E.pushLightProbeGrid(v);else if(v.isLight)E.pushLight(v),v.castShadow&&E.pushShadow(v);else if(v.isSprite){if(!v.frustumCulled||v.intersectsFrustum(ie)){V&&De.setFromMatrixPosition(v.matrixWorld).applyMatrix4(Me);let le=B.update(v),Ae=v.material;Ae.visible&&x.push(v,le,Ae,G,De.z,null,R)}}else if((v.isMesh||v.isLine||v.isPoints)&&(!v.frustumCulled||v.intersectsFrustum(ie))){let le=B.update(v),Ae=v.material;if(V&&(v.boundingSphere!==void 0?(v.boundingSphere===null&&v.computeBoundingSphere(),De.copy(v.boundingSphere.center)):(le.boundingSphere===null&&le.computeBoundingSphere(),De.copy(le.boundingSphere.center)),De.applyMatrix4(v.matrixWorld).applyMatrix4(Me)),Array.isArray(Ae)){let Se=le.groups;for(let Ee=0,Ve=Se.length;Ee<Ve;Ee++){let Ke=Se[Ee],ve=Ae[Ke.materialIndex];ve&&ve.visible&&x.push(v,le,ve,G,De.z,Ke,R)}}else Ae.visible&&x.push(v,le,Ae,G,De.z,null,R)}}let z=v.children;for(let le=0,Ae=z.length;le<Ae;le++)Y(z[le],R,G,V)}function ne(v,R,G,V){let{opaque:z,transmissive:le,transparent:Ae}=v;E.setupLightsView(G),$===!0&&be.setGlobalState(S.clippingPlanes,G),V&&y.viewport(K.copy(V)),z.length>0&&Ce(z,R,G),le.length>0&&Ce(le,R,G),Ae.length>0&&Ce(Ae,R,G),y.buffers.depth.setTest(!0),y.buffers.depth.setMask(!0),y.buffers.color.setMask(!0),y.setPolygonOffset(!1)}function ue(v,R,G,V){if((G.isScene===!0?G.overrideMaterial:null)!==null)return;if(E.state.transmissionRenderTarget[V.id]===void 0){let ve=tt.has("EXT_color_buffer_half_float")||tt.has("EXT_color_buffer_float");E.state.transmissionRenderTarget[V.id]=new vi(1,1,{generateMipmaps:!0,type:ve?Ri:ri,minFilter:or,samples:Math.max(4,it.samples),stencilBuffer:a,resolveDepthBuffer:!1,resolveStencilBuffer:!1,storeMultisampledDepthBuffer:!1,storeMultisampledStencilBuffer:!1,colorSpace:dt.workingColorSpace})}let z=E.state.transmissionRenderTarget[V.id],le=V.viewport||K;z.setSize(le.z*S.transmissionResolutionScale,le.w*S.transmissionResolutionScale);let Ae=S.getRenderTarget(),Se=S.getActiveCubeFace(),Ee=S.getActiveMipmapLevel();S.setRenderTarget(z),S.getClearColor(Ne),mt=S.getClearAlpha(),mt<1&&S.setClearColor(16777215,.5),S.clear(),Oe&&ze.render(G);let Ve=S.toneMapping;S.toneMapping=gi;let Ke=V.viewport;if(V.viewport!==void 0&&(V.viewport=void 0),E.setupLightsView(V),$===!0&&be.setGlobalState(S.clippingPlanes,V),Ce(v,G,V),W.updateMultisampleRenderTarget(z),W.updateRenderTargetMipmap(z),tt.has("WEBGL_multisampled_render_to_texture")===!1){let ve=!1;for(let xe=0,qe=R.length;xe<qe;xe++){let ft=R[xe],{object:pt,geometry:ut,material:Mt,group:Le}=ft;if(Mt.side===Hi&&pt.layers.test(V.layers)){let Pt=Mt.side;Mt.side=Xt,Mt.needsUpdate=!0,Ie(pt,G,V,ut,Mt,Le),Mt.side=Pt,Mt.needsUpdate=!0,ve=!0}}ve===!0&&(W.updateMultisampleRenderTarget(z),W.updateRenderTargetMipmap(z))}S.setRenderTarget(Ae,Se,Ee),S.setClearColor(Ne,mt),Ke!==void 0&&(V.viewport=Ke),S.toneMapping=Ve}function Ce(v,R,G){let V=R.isScene===!0?R.overrideMaterial:null;for(let z=0,le=v.length;z<le;z++){let Ae=v[z],{object:Se,geometry:Ee,group:Ve}=Ae,Ke=Ae.material;Ke.allowOverride===!0&&V!==null&&(Ke=V),Se.layers.test(G.layers)&&Ie(Se,R,G,Ee,Ke,Ve)}}function Ie(v,R,G,V,z,le){I!==null&&z.isNodeMaterial&&I.setObject(v,z),v.onBeforeRender(S,R,G,V,z,le),v.modelViewMatrix.multiplyMatrices(G.matrixWorldInverse,v.matrixWorld),v.normalMatrix.getNormalMatrix(v.modelViewMatrix),z.onBeforeRender(S,R,G,V,v,le),z.transparent===!0&&z.side===Hi&&z.forceSinglePass===!1?(z.side=Xt,z.needsUpdate=!0,S.renderBufferDirect(G,R,V,z,v,le),z.side=hr,z.needsUpdate=!0,S.renderBufferDirect(G,R,V,z,v,le),z.side=Hi):S.renderBufferDirect(G,R,V,z,v,le),v.onAfterRender(S,R,G,V,z,le)}function lt(v,R,G){R.isScene!==!0&&(R=Ge);let V=N.get(v),z=E.state.lights,le=E.state.shadowsArray,Ae=z.state.version,Se=pe.getParameters(v,z.state,le,R,G,E.state.lightProbeGridArray),Ee=pe.getProgramCacheKey(Se),Ve=V.programs;V.environment=v.isMeshStandardMaterial||v.isMeshLambertMaterial||v.isMeshPhongMaterial?R.environment:null,V.fog=R.fog;let Ke=v.isMeshStandardMaterial||v.isMeshLambertMaterial&&!v.envMap||v.isMeshPhongMaterial&&!v.envMap;V.envMap=te.get(v.envMap||V.environment,Ke),V.envMapRotation=V.environment!==null&&v.envMap===null?R.environmentRotation:v.envMapRotation,Ve===void 0&&(v.addEventListener("dispose",Gt),Ve=new Map,V.programs=Ve);let ve=Ve.get(Ee);if(ve!==void 0){if(V.currentProgram===ve&&V.lightsStateVersion===Ae)return st(v,Se),ve}else Se.uniforms=pe.getUniforms(v),I!==null&&v.isNodeMaterial&&I.build(v,G,Se),v.onBeforeCompile(Se,S),ve=pe.acquireProgram(Se,Ee),Ve.set(Ee,ve),V.uniforms=Se.uniforms;let xe=V.uniforms;return(!v.isShaderMaterial&&!v.isRawShaderMaterial||v.clipping===!0)&&(xe.clippingPlanes=be.uniform),st(v,Se),V.needsLights=Vt(v),V.lightsStateVersion=Ae,V.needsLights&&(xe.ambientLightColor.value=z.state.ambient,xe.lightProbe.value=z.state.probe,xe.sunLights.value=z.state.sun,xe.sunLightShadows.value=z.state.sunShadow,xe.directionalLights.value=z.state.directional,xe.directionalLightShadows.value=z.state.directionalShadow,xe.spotLights.value=z.state.spot,xe.spotLightShadows.value=z.state.spotShadow,xe.rectAreaLights.value=z.state.rectArea,xe.ltc_1.value=z.state.rectAreaLTC1,xe.ltc_2.value=z.state.rectAreaLTC2,xe.pointLights.value=z.state.point,xe.pointLightShadows.value=z.state.pointShadow,xe.hemisphereLights.value=z.state.hemi,xe.sunShadowMatrix.value=z.state.sunShadowMatrix,xe.sunShadowCascade.value=z.state.sunShadowCascade,xe.directionalShadowMatrix.value=z.state.directionalShadowMatrix,xe.spotLightMatrix.value=z.state.spotLightMatrix,xe.spotLightMap.value=z.state.spotLightMap,xe.pointShadowMatrix.value=z.state.pointShadowMatrix),V.lightProbeGrid=E.state.lightProbeGridArray.length>0,V.currentProgram=ve,V.uniformsList=null,ve}function Rt(v){if(v.uniformsList===null){let R=v.currentProgram.getUniforms();v.uniformsList=mn.seqWithValue(R.seq,v.uniforms)}return v.uniformsList}function st(v,R){let G=N.get(v);G.outputColorSpace=R.outputColorSpace,G.batching=R.batching,G.batchingColor=R.batchingColor,G.instancing=R.instancing,G.instancingColor=R.instancingColor,G.instancingMorph=R.instancingMorph,G.skinning=R.skinning,G.morphTargets=R.morphTargets,G.morphNormals=R.morphNormals,G.morphColors=R.morphColors,G.morphTargetsCount=R.morphTargetsCount,G.numClippingPlanes=R.numClippingPlanes,G.numIntersection=R.numClipIntersection,G.vertexAlphas=R.vertexAlphas,G.vertexTangents=R.vertexTangents,G.toneMapping=R.toneMapping}function Et(v,R){if(v.length===0)return null;if(v.length===1)return v[0].texture!==null?v[0]:null;b.setFromMatrixPosition(R.matrixWorld);for(let G=0,V=v.length;G<V;G++){let z=v[G];if(z.texture!==null&&z.boundingBox.containsPoint(b))return z}return null}function Tt(v,R,G,V,z){R.isScene!==!0&&(R=Ge),W.resetTextureUnits();let le=R.fog,Ae=V.isMeshStandardMaterial||V.isMeshLambertMaterial||V.isMeshPhongMaterial?R.environment:null,Se=k===null?S.outputColorSpace:k.isXRRenderTarget===!0?k.texture.colorSpace:dt.workingColorSpace,Ee=V.isMeshStandardMaterial||V.isMeshLambertMaterial&&!V.envMap||V.isMeshPhongMaterial&&!V.envMap,Ve=te.get(V.envMap||Ae,Ee),Ke=V.vertexColors===!0&&!!G.attributes.color&&G.attributes.color.itemSize===4,ve=!!G.attributes.tangent&&(!!V.normalMap||V.anisotropy>0),xe=!!G.morphAttributes.position,qe=!!G.morphAttributes.normal,ft=!!G.morphAttributes.color,pt=gi;V.toneMapped&&(k===null||k.isXRRenderTarget===!0)&&(pt=S.toneMapping);let ut=G.morphAttributes.position||G.morphAttributes.normal||G.morphAttributes.color,Mt=ut!==void 0?ut.length:0,Le=N.get(V),Pt=E.state.lights;if($===!0&&(ce===!0||v!==X)){let ht=v===X&&V.id===de;be.setState(V,v,ht)}let _i=!1;V.version===Le.__version?(Le.needsLights&&Le.lightsStateVersion!==Pt.state.version||Le.outputColorSpace!==Se||z.isBatchedMesh&&Le.batching===!1||!z.isBatchedMesh&&Le.batching===!0||z.isBatchedMesh&&Le.batchingColor===!0&&z._colorsTexture===null||z.isBatchedMesh&&Le.batchingColor===!1&&z._colorsTexture!==null||z.isInstancedMesh&&Le.instancing===!1||!z.isInstancedMesh&&Le.instancing===!0||z.isSkinnedMesh&&Le.skinning===!1||!z.isSkinnedMesh&&Le.skinning===!0||z.isInstancedMesh&&Le.instancingColor===!0&&z.instanceColor===null||z.isInstancedMesh&&Le.instancingColor===!1&&z.instanceColor!==null||z.isInstancedMesh&&Le.instancingMorph===!0&&z.morphTexture===null||z.isInstancedMesh&&Le.instancingMorph===!1&&z.morphTexture!==null||Le.envMap!==Ve||V.fog===!0&&Le.fog!==le||Le.numClippingPlanes!==void 0&&(Le.numClippingPlanes!==be.numPlanes||Le.numIntersection!==be.numIntersection)||Le.vertexAlphas!==Ke||Le.vertexTangents!==ve||Le.morphTargets!==xe||Le.morphNormals!==qe||Le.morphColors!==ft||Le.toneMapping!==pt||Le.morphTargetsCount!==Mt||!!Le.lightProbeGrid!=E.state.lightProbeGridArray.length>0)&&(_i=!0):(_i=!0,Le.__version=V.version);let kt=Le.currentProgram;_i===!0&&(kt=lt(V,R,z),I&&V.isNodeMaterial&&I.onUpdateProgram(V,kt,Le));let qt=!1,ci=!1,Wi=!1,Je=kt.getUniforms(),vt=Le.uniforms;if(y.useProgram(kt.program)&&(qt=!0,ci=!0,Wi=!0),V.id!==de&&(de=V.id,ci=!0),Le.needsLights){let ht=Et(E.state.lightProbeGridArray,z);Le.lightProbeGrid!==ht&&(Le.lightProbeGrid=ht,ci=!0)}if(qt||X!==v){y.buffers.depth.getReversed()&&v.reversedDepth!==!0&&(v._reversedDepth=!0,v.updateProjectionMatrix()),Je.setValue(P,"projectionMatrix",v.projectionMatrix),Je.setValue(P,"viewMatrix",v.matrixWorldInverse);let ht=Je.map.cameraPosition;ht!==void 0&&ht.setValue(P,Te.setFromMatrixPosition(v.matrixWorld)),it.logarithmicDepthBuffer&&Je.setValue(P,"logDepthBufFC",2/(Math.log(v.far+1)/Math.LN2)),(V.isMeshPhongMaterial||V.isMeshToonMaterial||V.isMeshLambertMaterial||V.isMeshBasicMaterial||V.isMeshStandardMaterial||V.isShaderMaterial)&&Je.setValue(P,"isOrthographic",v.isOrthographicCamera===!0),X!==v&&(X=v,ci=!0,Wi=!0)}if(Le.needsLights&&(Pt.state.sunShadowMap.length>0&&Je.setValue(P,"sunShadowMap",Pt.state.sunShadowMap,W),Pt.state.directionalShadowMap.length>0&&Je.setValue(P,"directionalShadowMap",Pt.state.directionalShadowMap,W),Pt.state.spotShadowMap.length>0&&Je.setValue(P,"spotShadowMap",Pt.state.spotShadowMap,W),Pt.state.pointShadowMap.length>0&&Je.setValue(P,"pointShadowMap",Pt.state.pointShadowMap,W)),z.isSkinnedMesh){Je.setOptional(P,z,"bindMatrix"),Je.setOptional(P,z,"bindMatrixInverse");let ht=z.skeleton;ht&&(ht.boneTexture===null&&ht.computeBoneTexture(),Je.setValue(P,"boneTexture",ht.boneTexture,W))}z.isBatchedMesh&&(Je.setOptional(P,z,"batchingTexture"),Je.setValue(P,"batchingTexture",z._matricesTexture,W),Je.setOptional(P,z,"batchingIdTexture"),Je.setValue(P,"batchingIdTexture",z._indirectTexture,W),Je.setOptional(P,z,"batchingColorTexture"),z._colorsTexture!==null&&Je.setValue(P,"batchingColorTexture",z._colorsTexture,W));let Wt=G.morphAttributes;if((Wt.position!==void 0||Wt.normal!==void 0||Wt.color!==void 0)&&at.update(z,G,kt),(ci||Le.receiveShadow!==z.receiveShadow)&&(Le.receiveShadow=z.receiveShadow,Je.setValue(P,"receiveShadow",z.receiveShadow)),(V.isMeshStandardMaterial||V.isMeshLambertMaterial||V.isMeshPhongMaterial)&&V.envMap===null&&R.environment!==null&&(vt.envMapIntensity.value=R.environmentIntensity),vt.dfgLUT!==void 0&&(vt.dfgLUT.value=Eg()),ci){if(Je.setValue(P,"toneMappingExposure",S.toneMappingExposure),Le.needsLights&&Yt(vt,Wi),le&&V.fog===!0&&me.refreshFogUniforms(vt,le),me.refreshMaterialUniforms(vt,V,ae,j,E.state.transmissionRenderTarget[v.id]),Le.needsLights&&Le.lightProbeGrid){let ht=Le.lightProbeGrid;vt.probesSH.value=ht.texture,vt.probesMin.value.copy(ht.boundingBox.min),vt.probesMax.value.copy(ht.boundingBox.max),vt.probesResolution.value.copy(ht.resolution)}mn.upload(P,Rt(Le),vt,W)}if(V.isShaderMaterial&&V.uniformsNeedUpdate===!0&&(mn.upload(P,Rt(Le),vt,W),V.uniformsNeedUpdate=!1),V.isSpriteMaterial&&Je.setValue(P,"center",z.center),Je.setValue(P,"modelViewMatrix",z.modelViewMatrix),Je.setValue(P,"normalMatrix",z.normalMatrix),Je.setValue(P,"modelMatrix",z.matrixWorld),V.uniformsGroups!==void 0){let ht=V.uniformsGroups;for(let ai=0,Zt=ht.length;ai<Zt;ai++){let bo=ht[ai];Be.update(bo,kt),Be.bind(bo,kt)}}return kt}function Yt(v,R){v.ambientLightColor.needsUpdate=R,v.lightProbe.needsUpdate=R,v.sunLights.needsUpdate=R,v.sunLightShadows.needsUpdate=R,v.directionalLights.needsUpdate=R,v.directionalLightShadows.needsUpdate=R,v.pointLights.needsUpdate=R,v.pointLightShadows.needsUpdate=R,v.spotLights.needsUpdate=R,v.spotLightShadows.needsUpdate=R,v.rectAreaLights.needsUpdate=R,v.hemisphereLights.needsUpdate=R}function Vt(v){return v.isMeshLambertMaterial||v.isMeshToonMaterial||v.isMeshPhongMaterial||v.isMeshStandardMaterial||v.isShadowMaterial||v.isShaderMaterial&&v.lights===!0}this.getActiveCubeFace=function(){return O},this.getActiveMipmapLevel=function(){return q},this.getRenderTarget=function(){return k},this.setRenderTargetTextures=function(v,R,G){let V=N.get(v);V.__autoAllocateDepthBuffer=v.resolveDepthBuffer===!1,V.__autoAllocateDepthBuffer===!1&&(V.__useRenderToTexture=!1),N.get(v.texture).__webglTexture=R,N.get(v.depthTexture).__webglTexture=V.__autoAllocateDepthBuffer?void 0:G,V.__hasExternalTextures=!0},this.setRenderTargetFramebuffer=function(v,R){let G=N.get(v);G.__webglFramebuffer=R,G.__useDefaultFramebuffer=R===void 0},this.setRenderTarget=function(v,R=0,G=0){k=v,O=R,q=G;let V=null,z=!1,le=!1;if(v){let Ae=N.get(v);if(Ae.__useDefaultFramebuffer!==void 0){y.bindFramebuffer(P.FRAMEBUFFER,Ae.__webglFramebuffer),K.copy(v.viewport),re.copy(v.scissor),ke=v.scissorTest,y.viewport(K),y.scissor(re),y.setScissorTest(ke),de=-1;return}else if(Ae.__webglFramebuffer===void 0)W.setupRenderTarget(v);else if(Ae.__hasExternalTextures)W.rebindTextures(v,N.get(v.texture).__webglTexture,N.get(v.depthTexture).__webglTexture);else if(v.depthBuffer){let Ve=v.depthTexture;if(Ae.__boundDepthTexture!==Ve){if(Ve!==null&&N.has(Ve)&&(v.width!==Ve.image.width||v.height!==Ve.image.height))throw new Error("THREE.WebGLRenderer: Attached DepthTexture is initialized to the incorrect size.");W.setupDepthRenderbuffer(v)}}let Se=v.texture;(Se.isData3DTexture||Se.isDataArrayTexture||Se.isCompressedArrayTexture)&&(le=!0);let Ee=N.get(v).__webglFramebuffer;v.isWebGLCubeRenderTarget?(Array.isArray(Ee[R])?V=Ee[R][G]:V=Ee[R],z=!0):v.samples>0&&W.useMultisampledRTT(v)===!1?V=N.get(v).__webglMultisampledFramebuffer:Array.isArray(Ee)?V=Ee[G]:V=Ee,K.copy(v.viewport),re.copy(v.scissor),ke=v.scissorTest}else K.copy(Fe).multiplyScalar(ae).floor(),re.copy(ge).multiplyScalar(ae).floor(),ke=$e;if(G!==0&&(V=L),y.bindFramebuffer(P.FRAMEBUFFER,V)&&y.drawBuffers(v,V),y.viewport(K),y.scissor(re),y.setScissorTest(ke),z){let Ae=N.get(v.texture);P.framebufferTexture2D(P.FRAMEBUFFER,P.COLOR_ATTACHMENT0,P.TEXTURE_CUBE_MAP_POSITIVE_X+R,Ae.__webglTexture,G)}else if(le){let Ae=R;for(let Se=0;Se<v.textures.length;Se++){let Ee=N.get(v.textures[Se]);P.framebufferTextureLayer(P.FRAMEBUFFER,P.COLOR_ATTACHMENT0+Se,Ee.__webglTexture,G,Ae)}}else if(v!==null&&G!==0){let Ae=N.get(v.texture);P.framebufferTexture2D(P.FRAMEBUFFER,P.COLOR_ATTACHMENT0,P.TEXTURE_2D,Ae.__webglTexture,G)}de=-1};function hi(v){let R=N.get(v);return(R.__readFormat!==v.format||R.__readType!==v.type)&&(R.__readFormat=v.format,R.__readType=v.type,R.__formatReadable=it.textureFormatReadable(v.format),R.__typeReadable=it.textureTypeReadable(v.type)),R}this.readRenderTargetPixels=function(v,R,G,V,z,le,Ae,Se=0){if(!(v&&v.isWebGLRenderTarget)){Xe("WebGLRenderer.readRenderTargetPixels: renderTarget is not THREE.WebGLRenderTarget.");return}let Ee=N.get(v).__webglFramebuffer;if(v.isWebGLCubeRenderTarget&&Ae!==void 0&&(Ee=Ee[Ae]),Ee){y.bindFramebuffer(P.FRAMEBUFFER,Ee);try{let Ve=v.textures[Se],Ke=Ve.format,ve=Ve.type;v.textures.length>1&&P.readBuffer(P.COLOR_ATTACHMENT0+Se);let xe=hi(Ve);if(xe.__formatReadable===!1){Xe("WebGLRenderer.readRenderTargetPixels: renderTarget is not in RGBA or implementation defined format.");return}if(xe.__typeReadable===!1){Xe("WebGLRenderer.readRenderTargetPixels: renderTarget is not in UnsignedByteType or implementation defined type.");return}R>=0&&R<=v.width-V&&G>=0&&G<=v.height-z&&P.readPixels(R,G,V,z,oe.convert(Ke),oe.convert(ve),le)}finally{let Ve=k!==null?N.get(k).__webglFramebuffer:null;y.bindFramebuffer(P.FRAMEBUFFER,Ve)}}},this.readRenderTargetPixelsAsync=async function(v,R,G,V,z,le,Ae,Se=0){if(!(v&&v.isWebGLRenderTarget))throw new Error("THREE.WebGLRenderer.readRenderTargetPixels: renderTarget is not THREE.WebGLRenderTarget.");let Ee=N.get(v).__webglFramebuffer;if(v.isWebGLCubeRenderTarget&&Ae!==void 0&&(Ee=Ee[Ae]),Ee)if(R>=0&&R<=v.width-V&&G>=0&&G<=v.height-z){y.bindFramebuffer(P.FRAMEBUFFER,Ee);let Ve=v.textures[Se],Ke=Ve.format,ve=Ve.type;v.textures.length>1&&P.readBuffer(P.COLOR_ATTACHMENT0+Se);let xe=hi(Ve);if(xe.__formatReadable===!1)throw new Error("THREE.WebGLRenderer.readRenderTargetPixelsAsync: renderTarget is not in RGBA or implementation defined format.");if(xe.__typeReadable===!1)throw new Error("THREE.WebGLRenderer.readRenderTargetPixelsAsync: renderTarget is not in UnsignedByteType or implementation defined type.");let qe=P.createBuffer();P.bindBuffer(P.PIXEL_PACK_BUFFER,qe),P.bufferData(P.PIXEL_PACK_BUFFER,le.byteLength,P.STREAM_READ),P.readPixels(R,G,V,z,oe.convert(Ke),oe.convert(ve),0),P.bindBuffer(P.PIXEL_PACK_BUFFER,null);let ft=k!==null?N.get(k).__webglFramebuffer:null;y.bindFramebuffer(P.FRAMEBUFFER,ft);let pt=P.fenceSync(P.SYNC_GPU_COMMANDS_COMPLETE,0);return P.flush(),await Uc(P,pt,4),P.bindBuffer(P.PIXEL_PACK_BUFFER,qe),P.getBufferSubData(P.PIXEL_PACK_BUFFER,0,le),P.bindBuffer(P.PIXEL_PACK_BUFFER,null),P.deleteBuffer(qe),P.deleteSync(pt),le}else throw new Error("THREE.WebGLRenderer.readRenderTargetPixelsAsync: requested read bounds are out of range.")},this.copyFramebufferToTexture=function(v,R=null,G=0){let V=Math.pow(2,-G),z=Math.floor(v.image.width*V),le=Math.floor(v.image.height*V),Ae=R!==null?R.x:0,Se=R!==null?R.y:0;W.setTexture2D(v,0),P.copyTexSubImage2D(P.TEXTURE_2D,G,0,0,Ae,Se,z,le),y.unbindTexture()},this.copyTextureToTexture=function(v,R,G=null,V=null,z=0,le=0){let Ae,Se,Ee,Ve,Ke,ve,xe,qe,ft,pt=v.isCompressedTexture?v.mipmaps[le]:v.image;if(G!==null)Ae=G.max.x-G.min.x,Se=G.max.y-G.min.y,Ee=G.isBox3?G.max.z-G.min.z:1,Ve=G.min.x,Ke=G.min.y,ve=G.isBox3?G.min.z:0;else{let vt=Math.pow(2,-z);Ae=Math.floor(pt.width*vt),Se=Math.floor(pt.height*vt),v.isDataArrayTexture?Ee=pt.depth:v.isData3DTexture?Ee=Math.floor(pt.depth*vt):Ee=1,Ve=0,Ke=0,ve=0}V!==null?(xe=V.x,qe=V.y,ft=V.z):(xe=0,qe=0,ft=0);let ut=oe.convert(R.format),Mt=oe.convert(R.type),Le;R.isData3DTexture?(W.setTexture3D(R,0),Le=P.TEXTURE_3D):R.isDataArrayTexture||R.isCompressedArrayTexture?(W.setTexture2DArray(R,0),Le=P.TEXTURE_2D_ARRAY):(W.setTexture2D(R,0),Le=P.TEXTURE_2D),y.activeTexture(P.TEXTURE0),y.pixelStorei(P.UNPACK_FLIP_Y_WEBGL,R.flipY),y.pixelStorei(P.UNPACK_PREMULTIPLY_ALPHA_WEBGL,R.premultiplyAlpha),y.pixelStorei(P.UNPACK_ALIGNMENT,R.unpackAlignment);let Pt=y.getParameter(P.UNPACK_ROW_LENGTH),_i=y.getParameter(P.UNPACK_IMAGE_HEIGHT),kt=y.getParameter(P.UNPACK_SKIP_PIXELS),qt=y.getParameter(P.UNPACK_SKIP_ROWS),ci=y.getParameter(P.UNPACK_SKIP_IMAGES);y.pixelStorei(P.UNPACK_ROW_LENGTH,pt.width),y.pixelStorei(P.UNPACK_IMAGE_HEIGHT,pt.height),y.pixelStorei(P.UNPACK_SKIP_PIXELS,Ve),y.pixelStorei(P.UNPACK_SKIP_ROWS,Ke),y.pixelStorei(P.UNPACK_SKIP_IMAGES,ve);let Wi=v.isDataArrayTexture||v.isData3DTexture,Je=R.isDataArrayTexture||R.isData3DTexture;if(v.isDepthTexture){let vt=N.get(v),Wt=N.get(R),ht=N.get(vt.__renderTarget),ai=N.get(Wt.__renderTarget);y.bindFramebuffer(P.READ_FRAMEBUFFER,ht.__webglFramebuffer),y.bindFramebuffer(P.DRAW_FRAMEBUFFER,ai.__webglFramebuffer);for(let Zt=0;Zt<Ee;Zt++)Wi&&(P.framebufferTextureLayer(P.READ_FRAMEBUFFER,P.COLOR_ATTACHMENT0,N.get(v).__webglTexture,z,ve+Zt),P.framebufferTextureLayer(P.DRAW_FRAMEBUFFER,P.COLOR_ATTACHMENT0,N.get(R).__webglTexture,le,ft+Zt)),P.blitFramebuffer(Ve,Ke,Ae,Se,xe,qe,Ae,Se,P.DEPTH_BUFFER_BIT,P.NEAREST);y.bindFramebuffer(P.READ_FRAMEBUFFER,null),y.bindFramebuffer(P.DRAW_FRAMEBUFFER,null)}else if(z!==0||v.isRenderTargetTexture||N.has(v)){let vt=N.get(v),Wt=N.get(R);y.bindFramebuffer(P.READ_FRAMEBUFFER,Q),y.bindFramebuffer(P.DRAW_FRAMEBUFFER,D);for(let ht=0;ht<Ee;ht++)Wi?P.framebufferTextureLayer(P.READ_FRAMEBUFFER,P.COLOR_ATTACHMENT0,vt.__webglTexture,z,ve+ht):P.framebufferTexture2D(P.READ_FRAMEBUFFER,P.COLOR_ATTACHMENT0,P.TEXTURE_2D,vt.__webglTexture,z),Je?P.framebufferTextureLayer(P.DRAW_FRAMEBUFFER,P.COLOR_ATTACHMENT0,Wt.__webglTexture,le,ft+ht):P.framebufferTexture2D(P.DRAW_FRAMEBUFFER,P.COLOR_ATTACHMENT0,P.TEXTURE_2D,Wt.__webglTexture,le),z!==0?P.blitFramebuffer(Ve,Ke,Ae,Se,xe,qe,Ae,Se,P.COLOR_BUFFER_BIT,P.NEAREST):Je?P.copyTexSubImage3D(Le,le,xe,qe,ft+ht,Ve,Ke,Ae,Se):P.copyTexSubImage2D(Le,le,xe,qe,Ve,Ke,Ae,Se);y.bindFramebuffer(P.READ_FRAMEBUFFER,null),y.bindFramebuffer(P.DRAW_FRAMEBUFFER,null)}else Je?v.isDataTexture||v.isData3DTexture?P.texSubImage3D(Le,le,xe,qe,ft,Ae,Se,Ee,ut,Mt,pt.data):R.isCompressedArrayTexture?P.compressedTexSubImage3D(Le,le,xe,qe,ft,Ae,Se,Ee,ut,pt.data):P.texSubImage3D(Le,le,xe,qe,ft,Ae,Se,Ee,ut,Mt,pt):v.isDataTexture?P.texSubImage2D(P.TEXTURE_2D,le,xe,qe,Ae,Se,ut,Mt,pt.data):v.isCompressedTexture?P.compressedTexSubImage2D(P.TEXTURE_2D,le,xe,qe,pt.width,pt.height,ut,pt.data):P.texSubImage2D(P.TEXTURE_2D,le,xe,qe,Ae,Se,ut,Mt,pt);y.pixelStorei(P.UNPACK_ROW_LENGTH,Pt),y.pixelStorei(P.UNPACK_IMAGE_HEIGHT,_i),y.pixelStorei(P.UNPACK_SKIP_PIXELS,kt),y.pixelStorei(P.UNPACK_SKIP_ROWS,qt),y.pixelStorei(P.UNPACK_SKIP_IMAGES,ci),le===0&&R.generateMipmaps&&P.generateMipmap(Le),y.unbindTexture()},this.initRenderTarget=function(v){N.get(v).__webglFramebuffer===void 0&&W.setupRenderTarget(v)},this.initTexture=function(v){v.isCubeTexture?W.setTextureCube(v,0):v.isData3DTexture?W.setTexture3D(v,0):v.isDataArrayTexture||v.isCompressedArrayTexture?W.setTexture2DArray(v,0):W.setTexture2D(v,0),y.unbindTexture()},this.resetState=function(){O=0,q=0,k=null,y.reset(),Pe.reset()},typeof __THREE_DEVTOOLS__<"u"&&__THREE_DEVTOOLS__.dispatchEvent(new CustomEvent("observe",{detail:this}))}get coordinateSystem(){return wi}get outputColorSpace(){return this._outputColorSpace}set outputColorSpace(e){this._outputColorSpace=e;let t=this.getContext();t.drawingBufferColorSpace=dt._getDrawingBufferColorSpace(e),t.unpackColorSpace=dt._getUnpackColorSpace()}},nn=qh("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"),yt=442,sn=24,Ol=20,si=Math.PI*2,gt=(e=0,t=0,i=0)=>new F(e,t,i),Ai=(e,t=0,i=1)=>Math.min(i,Math.max(t,e)),ot=(e,t,i)=>e+(t-e)*i,ra=e=>e*e*(3-2*e),Hl=11,ar=()=>((Hl=Hl*16807%2147483647)-1)/2147483646,on=new Int16Array(nn.buffer.slice(nn.byteOffset,nn.byteOffset+nn.byteLength)),la={};["x","bust","car","cross","clock"].forEach((e,t)=>{let i=t*(1+yt*8),r={scale:on[i]/4096,p:new Float32Array(yt*3),q:new Float32Array(yt*4),g:new Uint8Array(yt)};for(let a=0;a<yt;a++){let n=i+1+a*8;for(let s=0;s<3;s++)r.p[a*3+s]=on[n+s]/8192;for(let s=0;s<4;s++)r.q[a*4+s]=on[n+3+s]/32767;r.g[a]=on[n+7]}la[e]=r});var Jh="#2b2742",sr="#f2effa",Si="#6442e0",lo="#b3a6f7",nr="#cfc9ee*",Tg={x:[Si,nr],bust:[sr,Jh,Si],car:[Si,sr,"#d23f4c"],cross:[sr,nr],clock:[sr],tornado:[nr,Si,lo],hole:[nr,lo,Si],float:[Si,nr],meteors:[sr,nr,Si]},bg={x:[.04,-.42],bust:[.02,-.5],car:[.22,-.62],cross:[.06,-.3],clock:[.04,-.34],tornado:[.12,0],hole:[.1,.25],float:[.04,-.42],meteors:[0,0]},aa=e=>{let t=new Ze(e.replace("*",""));return t.metal=e.endsWith("*")?1:0,t},Cg=["tornado","hole","float","meteors"];async function Rg(e){let t=new to,i=new wa,r=(s,o,l,h,u,p,c,A)=>{let _=new Lt(i,new va({color:new Ze(c).multiplyScalar(A)}));_.position.set(s,o,l),_.scale.set(h,u,p),t.add(_)};t.background=new Ze("#a39dcb").multiplyScalar(.6),r(0,7,1,8,.2,5,"#ffffff",9),r(-7,1.5,3,.2,7,1.6,"#ffffff",13),r(7,.5,4,.2,6,1,"#f2edff",9),r(5,3,-6,4,5,.2,"#8f83ff",5),r(-4,-1,-7,5,3,.2,"#ffffff",2.4),r(0,-7,0,12,.2,12,"#57518c",.7),r(1.5,3.2,9,3.4,1.1,.2,"#ffffff",4);let a=new no(e);if(a._allocateTargets){a._setSize(256);let s=a._allocateTargets(),o=new to,l=e.toneMapping;o.add(...t.children.map(u=>u.clone()),new Lt(i,new va({side:Xt})),new Lt(a._lodMeshes[0].geometry,a._blurMaterial),new Lt(a._lodMeshes[0].geometry,a._ggxMaterial)),e.setRenderTarget(s),e.toneMapping=gi;let h=e.compileAsync(o,new ii);e.toneMapping=l,e.setRenderTarget(null),await h,s.dispose()}let n=a.fromScene(t,.012).texture;return a.dispose(),n}function Pg(e,t,i){let r=t/2-.03,a=e/2-t/2,n=new pa;n.absarc(a,0,r,-Math.PI/2,Math.PI/2),n.absarc(-a,0,r,Math.PI/2,Math.PI*1.5);let s=new fn(n,{depth:.07,bevelThickness:.04,bevelSize:.03,bevelSegments:i?2:3,curveSegments:i?6:10});return s.translate(0,0,-.035),s.deleteAttribute("uv"),s}var ln=()=>new Promise(e=>setTimeout(e));async function Fg(e,{calm:t=!1,phone:i=!1}={}){let r=new wg({canvas:e,antialias:!0,alpha:!0,powerPreference:"high-performance"});r.debug.checkShaderErrors=!1,r.toneMapping=ho,r.toneMappingExposure=1.02,r.shadowMap.enabled=!0,r.shadowMap.type=ha;let a=new to,n=new ii(sn,1,4,44);n.position.z=Ol,await ln(),a.environment=await Rg(r),await ln();let s=new pd("#fff8f0",2.1),o=new Ad("#b9b2ff",.12);s.castShadow=!0,s.shadow.mapSize.setScalar(i?1024:2048),s.shadow.bias=-6e-4,s.shadow.normalBias=.02,s.shadow.radius=3,s.shadow.intensity=.85,a.add(s,s.target,o);let l=new ir({roughness:.38,clearcoat:1,clearcoatRoughness:.05}),h=new ir({roughness:.3,clearcoat:.6,clearcoatRoughness:.15}),u=(Y,ne)=>{Y.onBeforeCompile=ue=>{ue.vertexShader=ue.vertexShader.replace("#include <common>",`#include <common>
attribute vec3 aLight; varying vec3 vLight; varying float vDeep;`).replace("#include <begin_vertex>",`#include <begin_vertex>
vLight = aLight; vDeep = position.z;`),ue.fragmentShader=ue.fragmentShader.replace("#include <common>",`#include <common>
varying vec3 vLight; varying float vDeep;`).replace("#include <opaque_fragment>",`outgoingLight *= vLight.x * mix(.22, 1., smoothstep(-.08, .05, vDeep)); outgoingLight += diffuseColor.rgb * vLight.y;
#include <opaque_fragment>`),ne&&(ue.fragmentShader=ue.fragmentShader.replace("#include <metalnessmap_fragment>",`#include <metalnessmap_fragment>
metalnessFactor = vLight.z * .82; roughnessFactor = mix(roughnessFactor, .26, vLight.z);`))},Y.customProgramCacheKey=()=>`piece${ne}`};u(l,!0),u(h,!1);let p=new yn(new Float32Array(yt*3).fill(1),3);p.setUsage(Ln);let c=new Vu([[0,.026],[.046,.026],[.062,.022],[.07,.012],[.072,0],[.072,-.03]].reverse().map(([Y,ne])=>new _e(Y,ne)),i?14:24).rotateX(Math.PI/2),A=new tl(Pg(.372,.216,i),l,yt),_=new tl(c,h,yt);for(let Y of[A,_])Y.geometry.setAttribute("aLight",p),Y.instanceColor=new yn(new Float32Array(yt*3),3),Y.instanceColor.setUsage(Ln);let M=new yi;for(let Y of[A,_])Y.instanceMatrix.setUsage(Ln),Y.castShadow=Y.receiveShadow=!0,Y.frustumCulled=!1,M.add(Y);let f=(Y,ne)=>new ir({color:Y,roughness:.2,clearcoat:1,clearcoatRoughness:.03,...ne}),d=f("#08070d"),w=f("#dedbea",{metalness:1,roughness:.16,clearcoat:0}),b=new ir({color:"#1c1440",roughness:.7}),x=f(Si,{roughness:.34}),E=f(sr,{roughness:.3}),T={},C=(Y,ne,ue,Ce)=>{let Ie=T[Y]??=M.add(new yi).children.at(-1),lt=new Lt(ne,ue);return lt.castShadow=lt.receiveShadow=!0,Ce?.(lt),Ie.add(lt),lt},m=(Y,ne,ue,Ce,Ie)=>C(Y,new ou(Ce,ne.distanceTo(ue),12,28),Ie,lt=>{lt.position.copy(ne).lerp(ue,.5),lt.quaternion.setFromUnitVectors(gt(0,1),ue.clone().sub(ne).normalize())});m("x",gt(-1.42,-1.72),gt(1.42,1.72),.32,b),m("x",gt(-.84,1.66),gt(-.56,1),.34,b),m("x",gt(.84,-1.66),gt(.56,-1),.34,b);{let Y=new pa;Y.moveTo(-.3,.2),Y.bezierCurveTo(-.1,.25,.2,.25,.34,.2),Y.bezierCurveTo(.38,.02,.3,-.22,.06,-.25),Y.bezierCurveTo(-.2,-.27,-.32,-.1,-.3,.2);for(let ne of[-1,1])C("bust",new fn(Y,{depth:.05,bevelThickness:.035,bevelSize:.035,bevelSegments:6,curveSegments:24}),d,ue=>{ne<0&&(ue.geometry.scale(-1,1,1),ue.material=d);let Ce=ue.geometry.attributes.position;for(let Ie=0;Ie<Ce.count;Ie++){let lt=Ce.getX(Ie)+ne*.4;Ce.setX(Ie,lt),Ce.setZ(Ie,Ce.getZ(Ie)+.92-lt*lt*.42)}if(ne<0){let Ie=ue.geometry,lt=Ie.attributes.position.array;for(let Rt=0;Rt<lt.length;Rt+=9)for(let st=0;st<3;st++){let Et=lt[Rt+3+st];lt[Rt+3+st]=lt[Rt+6+st],lt[Rt+6+st]=Et}}ue.geometry.computeVertexNormals(),ue.position.y=1.1});m("bust",gt(-.1,1.24,.96),gt(.1,1.24,.96),.035,d);for(let ne of[-1,1])m("bust",gt(ne*.74,1.24,.72),gt(ne*.84,1.16,-.12),.04,d)}{let Y=new pa;Y.moveTo(-1.66,.26),Y.lineTo(-.94,.86),Y.quadraticCurveTo(-.3,.95,.22,.88),Y.lineTo(1.26,.28),Y.closePath(),C("car",new fn(Y,{depth:1.36,bevelThickness:.06,bevelSize:.03,bevelSegments:5,curveSegments:16}).translate(0,0,-.68),d),C("car",new wa(4.5,.5,1.5),b,ne=>ne.position.set(0,-.14,0));for(let ne of[-1.55,1.55])for(let ue of[-.8,.8])C("car",new ku(.35,.15,20,48),new ir({color:"#1d1b29",roughness:.5,clearcoat:.5}),Ce=>{Ce.position.set(ne,-.46,ue),Ce.scale.z=1.25}),C("car",new lu(.3,.26,.3,40),w,Ce=>{Ce.position.set(ne,-.46,ue),Ce.rotation.x=Math.PI/2*Math.sign(ue)}),C("car",new $a(.08,20,12),d,Ce=>Ce.position.set(ne,-.46,ue+.15*Math.sign(ue)))}C("cross",new $a(.34,48,32),d),C("hole",new $a(.78,64,40),d),m("clock",gt(0,0,.12),gt(0,.78,.12),.1,E).parent;let S=[new yi,new yi];{let Y=T.clock,ne=Y.children[0];S[0].add(ne),S[1].add(m("clock",gt(0,-.2,.32),gt(0,1.2,.32),.07,x)),Y.add(...S),C("clock",new $a(.19,32,20),w,ue=>ue.position.z=.26);for(let ue=0;ue<12;ue++){let Ce=ue*Math.PI/6,Ie=gt(Math.sin(Ce),Math.cos(Ce));m("clock",Ie.clone().multiplyScalar(ue%3?1.22:1.1),Ie.clone().multiplyScalar(1.28),ue%3?.035:.05,E)}}for(let Y of Object.values(T))Y.scale.setScalar(.001),Y.visible=!1;a.add(M);let H=document.createElement("canvas");H.width=H.height=128;{let Y=H.getContext("2d"),ne=Y.createRadialGradient(64,64,0,64,64,64);ne.addColorStop(0,"#8f7cffb0"),ne.addColorStop(.4,"#6f58f04d"),ne.addColorStop(1,"#5b42d800"),Y.fillStyle=ne,Y.fillRect(0,0,128,128)}let I=new Lt(new En(1,1),new va({map:new il(H),transparent:!0,depthWrite:!1,toneMapped:!1}));I.rotation.x=-Math.PI/2,M.add(I),await ln();let L=new yi,Q=new yi;L.add(Q),a.add(L),L.visible=!1;{let Y=[[1.02,0,7],[1.03,.06,7],[.99,.35,6.5],[.9,.85,5.6],[.83,1.12,5],[.795,1.2,4.8],[.75,1.245,4.6],[.69,1.255,4.4],[.55,1.232,4],[.38,1.205,3.4],[.2,1.19,2.6],[.001,1.185,2]],ne=[],ue=[],Ce=(le,Ae,Se)=>{let Ee=Math.cos(Se),Ve=Math.sin(Se),Ke=le/(Math.abs(Ee)**Ae+Math.abs(Ve)**Ae)**(1/Ae);return[Ee*Ke,Ve*Ke]};for(let[le,Ae,Se]of Y)for(let Ee=0;Ee<96;Ee++){let[Ve,Ke]=Ce(le,Se,Ee/96*si);ne.push(Ve,Ae,Ke)}for(let le=0;le<Y.length-1;le++)for(let Ae=0;Ae<96;Ae++){let Se=le*96+Ae,Ee=le*96+(Ae+1)%96;ue.push(Se,Se+96,Ee,Ee,Se+96,Ee+96)}let Ie=new Jt;Ie.setAttribute("position",new St(ne,3)),Ie.setIndex(ue),Ie.computeVertexNormals();let lt=new Lt(Ie,x);lt.castShadow=lt.receiveShadow=!0,Q.add(lt);let Rt=document.createElement("canvas");Rt.width=Rt.height=512;let st=Rt.getContext("2d"),Et=new il(Rt);Et.colorSpace=ti,Et.anisotropy=8;let Tt=()=>{st.clearRect(0,0,512,512),st.fillStyle="#fff",st.font="560 250px 'Mona Sans', sans-serif",st.textAlign="center",st.textBaseline="middle",st.fillText("F4",250,268),Et.needsUpdate=!0};Tt(),document.fonts?.load("560 40px 'Mona Sans'").then(Tt).catch(()=>{});let Yt=new En(1.1,1.1,20,20).rotateX(-Math.PI/2),Vt=Yt.attributes.position;for(let le=0;le<Vt.count;le++){let Ae=Math.hypot(Vt.getX(le),Vt.getZ(le));Vt.setY(le,1.189+.064*Math.min(1,(Ae/.68)**2)+.003)}Yt.computeVertexNormals();let hi=new Lt(Yt,new ir({map:Et,transparent:!0,roughness:.4,clearcoat:1,clearcoatRoughness:.06,polygonOffset:!0,polygonOffsetFactor:-2}));hi.receiveShadow=!0,Q.add(hi);let v=new pa,R=1.28,G=.42;v.moveTo(-R+G,-R),v.lineTo(R-G,-R),v.absarc(R-G,-R+G,G,-Math.PI/2,0),v.lineTo(R,R-G),v.absarc(R-G,R-G,G,0,Math.PI/2),v.lineTo(-R+G,R),v.absarc(-R+G,R-G,G,Math.PI/2,Math.PI),v.lineTo(-R,-R+G),v.absarc(-R+G,-R+G,G,Math.PI,Math.PI*1.5);let V=new Lt(new fn(v,{depth:.34,bevelThickness:.09,bevelSize:.09,bevelSegments:8,curveSegments:20}).rotateX(-Math.PI/2).translate(0,-.5,0),new ir({color:sr,roughness:.42,clearcoat:.8,clearcoatRoughness:.12}));V.castShadow=V.receiveShadow=!0,L.add(V);let z=I.clone();z.material=I.material.clone(),z.material.opacity=.62,z.scale.setScalar(4.3),z.position.y=-.62,L.add(z)}let D=new Float32Array(yt*3),O=new Float32Array(yt*3),q=new Float32Array(yt),k=new Float32Array(yt),de=new Float32Array(yt),X=new Float32Array(yt),K=new Float32Array(yt),re=new Float32Array(yt).fill(1),ke=Array.from({length:yt},()=>({a:ar(),b:ar(),c:ar(),d:gt(ar()-.5,ar()-.5,ar()-.5).normalize(),k:ot(58,104,ar())})),Ne={};for(let[Y,ne]of Object.entries(Tg))Ne[Y]=ne.map(aa);let mt=new Ze("#efeaff"),Ye=new Ze(Si),j=new Ze,ae=new Ze,J={from:"x",to:"x",mix:0,cx:0,cy:0,size:500,show:!0},we={cx:null,cy:0,size:0,mix:0},Fe={cx:0,cy:0,size:300,show:!1},ge="tornado",$e=10.2,ie=0,$=0,ce=0,Me=1,Te=1,De=1,Ge=Math.min(devicePixelRatio||1,i?1.75:2),Oe=-1,je=0,P=0,At=0,tt=0,it=0,y=0,g=-2,N=2.6,W=-1,te=0,Z={x:0,y:0,in:!1,sx:0,sy:0,px:0,py:0,v:0,moved:-9},fe=new mh,B=new xt,pe=new xt,me=new Ti,Ue=new Ti,he=new Ti,be=gt(),He=gt(),ze=gt(),at=gt(),U=gt(),ee=gt(),oe=new xt,Pe=gt(),Be=gt(),se=gt(),ye=gt(),We=gt(1,0,0),Ct=gt(0,0,1),ct=(Y,ne,ue)=>{se.copy(ue).normalize(),Pe.copy(ne).addScaledVector(se,-ne.dot(se)).normalize(),Be.crossVectors(se,Pe),Y.setFromRotationMatrix(oe.makeBasis(Pe,Be,se))};function Gt(Y,ne,ue,Ce){let Ie=ke[ne],lt=ne/(yt-1);if(Y==="box"&&(Y=ge),Y==="tornado"){let st=1-lt,Et=.16+1.5*st**1.7+(Ie.a-.5)*.34*(.3+st),Tt=Ie.b*si+ce*ot(4.6,1.7,st),Yt=Math.sin(ce*.9+st*3.2)*.34*(.25+st);return ue.set(Math.cos(Tt)*Et+Yt,-2.15+4.3*st+(Ie.c-.5)*.16,Math.sin(Tt)*Et),ze.set(Math.cos(Tt),.42,Math.sin(Tt)),at.set(-Math.sin(Tt),.12,Math.cos(Tt)),ct(Ce,at,ze),ot(.62,1.16,st)}if(Y==="hole"){if(ne%5===0){let Tt=lt*si*1+ce*.5,Yt=1.02+Ie.a*.14;return ue.set(Math.cos(Tt)*Yt,Math.sin(Tt)*Yt,-.2+Ie.b*.2),ze.set(Math.cos(Tt)*.5,Math.sin(Tt)*.5,1),at.set(-Math.sin(Tt),Math.cos(Tt),0),ct(Ce,at,ze),.62}let st=1.06+1.42*Ie.a**1.25,Et=Ie.b*si+ce*1.9/st**1.5;return ue.set(Math.cos(Et)*st,(Ie.c-.5)*.12,Math.sin(Et)*st),ze.set(0,1,0),at.set(-Math.sin(Et),0,Math.cos(Et)),ct(Ce,at,ze),Ce.premultiply(he.setFromAxisAngle(We,.42)),ue.applyAxisAngle(We,.42),ot(.6,.95,Ie.c)}if(Y==="meteors"){let st=(ce*ot(.22,.5,Ie.a)+Ie.b)%1,Et=ot(-3.4,3.4,st);return ue.set((Ie.c-.5)*4.6-Et*.5,-Et,Ie.d.z*2.4),at.set(-.5,-1,0).normalize(),ze.set(.3,.1,1),ct(Ce,at,ze),Math.sin(st*Math.PI)**.6*ot(.5,1.5,Ie.a**2)}let Rt=la[Y==="float"?"x":Y];if(ue.fromArray(Rt.p,ne*3),Ce.fromArray(Rt.q,ne*4),Y==="float"){let st=ce*.5+Ie.a*9;return ue.multiplyScalar(1.12).addScaledVector(Ie.d,.55+.25*Math.sin(st)),ue.y+=Math.sin(st*.8+Ie.b*6)*.22,Ce.premultiply(he.setFromAxisAngle(Ie.d,Math.sin(st*.5)*1.3+Ie.c*2)),1}return Rt.scale}let jt=(Y,ne)=>{Y==="box"&&(Y=ge);let ue=Ne[Y],Ce=la[Y==="float"?"x":Y];return Ce?ue[Ce.g[ne]]:ue[Math.floor(ke[ne].c*2.999)]},Ra=Y=>bg[Y==="box"?ge:Y],fr=(Y,ne)=>{K[Y]<$&&(de[Y]+=si*(Y%2?1:-1)),K[Y]=$+ne};function Qr(Y){Y=Math.min(Y,1/24),$+=Y,te+=Y;let ne=1,ue=1;Oe>=0&&(Oe+=Y,ne=Oe<.2?1:Oe<1.35?ot(1,.025,Ai((Oe-.2)/.1)):1,ue=Oe<1.35?0:ra(Ai((Oe-1.35)/.5)),je=ra(Ai((Oe-.1)/2.1))*si,Oe>2.4&&(Oe=-1,je=0));let Ce=Y*ne;ce+=Ce;let Ie=t?1:1-Math.exp(-Y*11);we.cx===null&&Object.assign(we,{cx:J.cx,cy:J.cy,size:J.size,mix:J.mix}),we.cx=ot(we.cx,J.cx,Ie),we.cy=J.hard?J.cy:ot(we.cy,J.cy,Ie),we.size=ot(we.size,J.size,Ie),At+=(-P*60-At*5)*Y,P=Math.max(-.12,P+At*Y),tt*=Math.exp(-Y*5),ie=ot(ie,J.night??0,1-Math.exp(-Y*5)),a.environmentIntensity=ot(1,.5,ie),s.intensity=ot(2.1,1.25,ie),o.intensity=ot(.12,.05,ie),I.material.opacity=0;let lt=1-Math.exp(-Y*14);Z.sx=ot(Z.sx,Z.x,lt),Z.sy=ot(Z.sy,Z.y,lt);let Rt=Z.sx-Z.px,st=Z.sy-Z.py;Z.px=Z.sx,Z.py=Z.sy,Z.v=ot(Z.v,Math.min(1,Math.hypot(Rt,st)*Me/Math.max(Y,.004)/14),.25);let Et=J.show&&we.cy+we.size>-60&&we.cy-we.size<De+60;if(M.visible=Et,W=-1,Et){let hi=Ra(J.from),v=Ra(J.to),R=ra(Ai(J.mix)),G=t?0:1,V=Z.in?1:0;M.rotation.x=ot(hi[0],v[0],R)+G*Math.sin($*.6)*.03+(Z.lx=ot(Z.lx??0,V*(Z.sy/De-.5)*.34,lt*.35))+tt*.1,M.rotation.y=ot(hi[1],v[1],R)+G*Math.sin($*.42)*.09+(Z.ly=ot(Z.ly??0,V*(Z.sx/Te-.5)*.7,lt*.35))+je,M.scale.setScalar(we.size*Me/4.4),M.position.set((we.cx-Te/2)*Me,(De/2-we.cy+P*we.size*.2)*Me,-tt*.8),M.updateMatrixWorld();let z=ve=>ve==="bust"?0:ve==="car"?.75:0,le=ot(z(J.from),z(J.to),R);I.material.opacity=le*(1-Ai(P*.5))*(1-ie*.5);let Ae=ot(J.from==="car"?1:0,J.to==="car"?1:0,R);I.scale.set(ot(2.6,6.6,Ae),ot(2.2,3.6,Ae),1),I.position.y=ot(-2.12,-.95,Ae)-P*.9,I.visible=I.material.opacity>.01;let Se=1-Math.exp(-Y*9);for(let[ve,xe]of Object.entries(T)){let qe=pt=>(pt==="box"?ge:pt)===ve?1:0,ft=(J.from===J.to?qe(J.from):qe(J.from)*(1-Ai(R*3))+qe(J.to)*Ai(R*3-2))*(te<1.1&&!t?0:1)*(ue<1?ra(ue)*.999:1);xe.scale.setScalar(t?Math.max(.001,ft):Math.max(.001,ot(xe.scale.x,ft,ue<1||ft<xe.scale.x?Se*1.6:Se))),xe.visible=xe.scale.x>.02}S[0].rotation.z=-$e/12*si,S[1].rotation.z=-$e*si,B.copy(M.matrixWorld).invert(),fe.origin.copy(n.position),fe.direction.set((Z.sx/Te*2-1)*Math.tan(sn*Math.PI/360)*n.aspect,(1-Z.sy/De*2)*Math.tan(sn*Math.PI/360),-1).normalize(),fe.applyMatrix4(B),ye.set(Rt*Me,-st*Me,0).divideScalar(M.scale.x).applyQuaternion(me.copy(M.quaternion).invert()).multiplyScalar(1/Math.max(Y,.004)),ye.length()>16&&ye.setLength(16),t||($>N&&Oe<0&&(g=-3.4,N=$+6.5),g<3.4&&(g+=Y*3.4));let Ee=se.clone().copy(fe.origin).normalize(),Ve=J.from===J.to,Ke=1e9;for(let ve=0;ve<yt;ve++){let xe=ve*3,qe=ke[ve],ft,pt,ut=Ve?0:ra(Ai(J.mix*1.5-ve/yt*.3-qe.a*.2));if(ut<=0){ft=Gt(J.from,ve,be,me);let Je=jt(J.from,ve);ae.copy(Je),pt=Je.metal}else if(ut>=1){ft=Gt(J.to,ve,be,me);let Je=jt(J.to,ve);ae.copy(Je),pt=Je.metal}else{ft=Gt(J.from,ve,be,me);let Je=Gt(J.to,ve,He,Ue);ft=ot(ft,Je,ut),be.lerp(He,ut),me.slerp(Ue,ut);let vt=Math.sin(ut*Math.PI);be.applyAxisAngle(Pa,vt*(.5+qe.b*.9)),be.multiplyScalar(1+vt*(.12+qe.c*.4)),me.premultiply(he.setFromAxisAngle(qe.d,vt*1.6));let Wt=jt(J.from,ve),ht=jt(J.to,ve);ae.copy(Wt).lerp(ht,ut),pt=ot(Wt.metal,ht.metal,ut)}ze.copy(Ct).applyQuaternion(me);let Mt=D[xe],Le=D[xe+1],Pt=D[xe+2],_i=(be.x-Mt)*qe.k*ue,kt=(be.y-Le)*qe.k*ue,qt=(be.z-Pt)*qe.k*ue,ci=ze.dot(Ee);if(Z.in&&ci>-.15&&Oe<0){let Je=be.x-fe.origin.x,vt=be.y-fe.origin.y,Wt=be.z-fe.origin.z,ht=Je*fe.direction.x+vt*fe.direction.y+Wt*fe.direction.z,ai=Math.sqrt(Math.max(0,Je*Je+vt*vt+Wt*Wt-ht*ht));if(ai<.62){let Zt=(1-ai/.62)**2*(.35+Z.v);_i+=ze.x*Zt*30+ye.x*Zt*5,kt+=ze.y*Zt*30+ye.y*Zt*5,qt+=ze.z*Zt*30+ye.z*Zt*5,ai<.3&&Z.v>.03&&fr(ve,2.2+qe.a*1.6),ai<.17*ft+.04&&ht+ai*3<Ke&&(Ke=ht+ai*3,W=ve)}}if(g>-3.3&&g<3.3&&Math.abs(be.x*.8+be.y*.6-g)<.1&&fr(ve,.28+qe.a*.2),t)Mt=be.x,Le=be.y,Pt=be.z,q[ve]=de[ve],k[ve]=0;else{let Je=Math.exp(-Ce*(ue<1?.4+ue*9:10.5));O[xe]=(O[xe]+_i*Ce)*Je,O[xe+1]=(O[xe+1]+kt*Ce)*Je,O[xe+2]=(O[xe+2]+qt*Ce)*Je,Mt+=O[xe]*Ce,Le+=O[xe+1]*Ce,Pt+=O[xe+2]*Ce,k[ve]=(k[ve]+(de[ve]-q[ve])*90*Ce)*Math.exp(-Ce*11),q[ve]+=k[ve]*Ce}D[xe]=Mt,D[xe+1]=Le,D[xe+2]=Pt,re[ve]=ot(re[ve],ft,t?1:1-Math.exp(-Y*10)),X[ve]=ot(X[ve],K[ve]>$?1:0,t?1:1-Math.exp(-Y*9)),me.multiply(he.setFromAxisAngle(We,q[ve])),He.set(Mt,Le,Pt),U.setScalar(Math.max(1e-4,re[ve])),A.setMatrixAt(ve,pe.compose(He,me,U)),ee.set(ot(-.072,.072,X[ve]),0,.062).applyQuaternion(me).multiplyScalar(re[ve]).add(He),_.setMatrixAt(ve,pe.compose(ee,me,U));let Wi=ae.r*.3+ae.g*.6+ae.b*.1;j.copy(Wi>.4?Ye:mt),ae.lerp(j,X[ve]*.94).multiplyScalar(1+(qe.b-.5)*.1),A.instanceColor.setXYZ(ve,ae.r,ae.g,ae.b),ae.r*.3+ae.g*.6+ae.b*.1>.4?j.copy(ae).multiplyScalar(.74):j.copy(ae).lerp(mt,.16+X[ve]*.76),_.instanceColor.setXYZ(ve,j.r,j.g,j.b),p.setXYZ(ve,ot(.42,1,Ai(ci*.75+.6)),X[ve]*ot(.02,.25,ie),pt*(1-X[ve]))}A.instanceMatrix.needsUpdate=_.instanceMatrix.needsUpdate=A.instanceColor.needsUpdate=_.instanceColor.needsUpdate=p.needsUpdate=!0}if(L.visible=Fe.show,Fe.show){it=ot(it,y,1-Math.exp(-Y*22));let hi=Fe.size*Me/3.75,v=(Z.sx-Fe.cx)/Te,R=(Z.sy-Fe.cy)/De,G=Z.in&&!t?1:0;L.scale.setScalar(hi),L.position.set((Fe.cx-Te/2)*Me,(De/2-Fe.cy)*Me-hi*.2,0),L.rotation.x=ot(L.rotation.x,.72+G*Ai(R,-.6,.6)*.5,lt*.4),L.rotation.y=ot(L.rotation.y,-.52+G*Ai(v,-.7,.7)*.8+(t?0:Math.sin($*.5)*.07),lt*.4),Q.position.y=.08-it*.42}let Tt=Et?M:L;s.target.position.copy(Tt.position),s.position.copy(Tt.position).add(be.set(-4.5,8.5,7.5));let Yt=Tt.scale.x*(Et?3.6:2.4),Vt=s.shadow.camera;Math.abs(Vt.right-Yt)>.05&&(Vt.left=Vt.bottom=-Yt,Vt.right=Vt.top=Yt,Vt.near=1,Vt.far=30,Vt.updateProjectionMatrix()),Et||Fe.show?(r.render(a,n),mr=!1):mr||(r.clear(),mr=!0)}let mr=!1,Pa=gt(0,1,0);function Xr(Y=1){te=0;for(let ne=0;ne<yt;ne++){let ue=ke[ne],Ce=ue.a*si,Ie=(4+ue.b*5)*Y;D.set([Math.cos(Ce)*Ie,(ue.c-.5)*7*Y,Math.sin(Ce)*Ie*.7-1],ne*3),O.fill(0,ne*3,ne*3+3),q[ne]=de[ne]-8*(ue.b-.5),re[ne]=.2}}Xr(),r.setClearAlpha(0),await ln(),await r.compileAsync(a,n);{let Y=Object.values(T),ne=r.getContext();r.setSize(64,64,!1),L.visible=!0;for(let Ce of Y)Ce.visible=!0,Ce.scale.setScalar(1);r.render(a,n),L.visible=!1;for(let Ce of Y)Ce.visible=!1,Ce.scale.setScalar(.001);r.clear();let ue=ne.fenceSync(ne.SYNC_GPU_COMMANDS_COMPLETE,0);ne.flush();for(let Ce=0;ue&&Ce<60&&ne.getSyncParameter(ue,ne.SYNC_STATUS)!==ne.SIGNALED;Ce++)await new Promise(Ie=>setTimeout(Ie,16));ne.deleteSync(ue)}let Li={burst(){if(!(t||Oe>=0||!M.visible)){Oe=0;for(let Y=0;Y<yt;Y++){let ne=ke[Y],ue=Y*3,Ce=Math.hypot(D[ue],D[ue+1],D[ue+2])||1,Ie=7+ne.a*11;O[ue]+=D[ue]/Ce*Ie+ne.d.x*5,O[ue+1]+=D[ue+1]/Ce*Ie*.7+ne.d.y*5,O[ue+2]+=D[ue+2]/Ce*Ie+ne.d.z*6,de[Y]+=si*Math.round(ne.b*2),K[Y]=0}}},jump(){t||(At=7.5)},fire(Y){if(!t){tt=Y?0:1;for(let ne=0;ne<yt;ne++){let ue=ne*3,Ce=Math.hypot(D[ue],D[ue+1])||1,Ie=5.5;O[ue]+=D[ue]/Ce*Ie,O[ue+1]+=D[ue+1]/Ce*Ie,O[ue+2]+=3*ke[ne].a,fr(ne,.3+Ce*.22)}}},outfit(){let Y=[Si,Jh,lo,nr,"#2f6fd0","#1f9d78","#e0a52b","#d8577f"],ne=Ne.bust,ue,Ce;do ue=Math.floor(Math.random()*Y.length),Ce=Math.floor(Math.random()*Y.length);while(ue===Ce||aa(Y[Ce]).equals(ne[2]));if(Ne.bust=[ne[0],aa(Y[ue]),aa(Y[Ce])],!t)for(let Ie=0;Ie<yt;Ie++)la.bust.g[Ie]&&(de[Ie]+=si,O[Ie*3]+=ke[Ie].d.x*3,O[Ie*3+2]+=2.5)}};return{renderer:r,view:J,key:Fe,frame:Qr,scatter:Xr,force:Y=>{Cg.includes(Y)&&(ge=Y)},hour:Y=>{$e=Y},paint:Y=>{if(Ne.car[0]=aa(Y),!t)for(let ne=0;ne<yt;ne++)la.car.g[ne]||(de[ne]+=si)},act:(Y,ne)=>Li[Y]?.(ne),press:Y=>{y=Y?1:0},pointer(Y,ne,ue){!Z.in&&ue&&(Z.sx=Z.px=Y,Z.sy=Z.py=ne),Z.x=Y,Z.y=ne,Z.in=ue,ue&&(N=Math.max(N,$+3))},get hit(){return W},get speed(){return Z.v},snap(){we.cx=null},resize(Y,ne){Te=Y,De=ne,Me=2*Ol*Math.tan(sn*Math.PI/360)/ne,n.aspect=Y/ne,n.updateProjectionMatrix(),r.setPixelRatio(Ge),r.setSize(Y,ne,!1),mr=!1},lower(){return Ge<=1?!1:(Ge=Math.max(1,Ge-.35),r.setPixelRatio(Ge),r.setSize(Te,De,!1),!0)}}}export{yt as N,Fg as createStage};
