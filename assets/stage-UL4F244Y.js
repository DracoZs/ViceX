var Zh=Uint8Array.fromBase64||(()=>{for(var e=new Uint8Array(128),t=0;t<64;t++)e[t<26?t+65:t<52?t+71:t<62?t-4:t*4-205]=t;return i=>{for(var r=i.length,a=new Uint8Array((r-(i[r-1]=="=")-(i[r-2]=="="))*3/4|0),n=0,s=0;n<r;){var o=e[i.charCodeAt(n++)],l=e[i.charCodeAt(n++)],h=e[i.charCodeAt(n++)],u=e[i.charCodeAt(n++)];a[s++]=o<<2|l>>4,a[s++]=l<<4|h>>2,a[s++]=h<<6|u}return a}})(),Kh=0,Co=1,$h=2,ha=1,ec=2,na=3,hr=0,Xt=1,zi=2,Gi=0,ca=1,Ro=2,Po=3,Do=4,tc=5,Lr=100,ic=101,rc=102,ac=103,nc=104,sc=200,oc=201,lc=202,hc=203,Hl=204,Gl=205,cc=206,uc=207,dc=208,pc=209,fc=210,Ac=211,mc=212,gc=213,vc=214,ps=0,fs=1,As=2,fa=3,ms=4,gs=5,vs=6,_s=7,Vl=0,_c=1,Mc=2,gi=0,kl=1,Wl=2,Ql=3,Xl=4,jl=5,Yl=6,ho=7,ql=300,cr=301,Or=302,Cn=303,Rn=304,Tn=306,Ms=1e3,Hi=1001,xs=1002,Ft=1003,xc=1004,Da=1005,Ht=1006,Pn=1007,or=1008,ri=1009,Jl=1010,Zl=1011,Aa=1012,co=1013,Ci=1014,Ai=1015,Ri=1016,uo=1017,po=1018,ma=1020,Kl=35902,$l=35899,eh=1021,th=1022,mi=1023,ki=1026,lr=1027,fo=1028,Ao=1029,ur=1030,mo=1031,go=1033,hn=33776,cn=33777,un=33778,dn=33779,Ss=35840,ys=35841,Es=35842,Ts=35843,bs=36196,ws=37492,Cs=37496,Rs=37488,Ps=37489,gn=37490,Ds=37491,Ls=37808,Is=37809,Ns=37810,Us=37811,Bs=37812,Fs=37813,Os=37814,zs=37815,Hs=37816,Gs=37817,Vs=37818,ks=37819,Ws=37820,Qs=37821,Xs=36492,js=36494,Ys=36495,qs=36283,Js=36284,vn=36285,Zs=36286,_n=2300,Ks=2301,Dn=2302,Lo=2303,Io=2400,No=2401,Uo=2402,Sc=3200,$s=0,yc=1,Zi="",ti="srgb",Mn="srgb-linear",xn="linear",_t="srgb",Ln=7680,Ec=519,Tc=512,bc=513,wc=514,vo=515,Cc=516,Rc=517,_o=518,Pc=519,Dc=35044,In=35048,Bo="300 es",Ti=2e3,ga=2001;function Lc(e){for(let t=e.length-1;t>=0;--t)if(e[t]>=65535)return!0;return!1}function Ic(e){return ArrayBuffer.isView(e)&&!(e instanceof DataView)}function Sn(e){return document.createElementNS("http://www.w3.org/1999/xhtml",e)}function Nc(){let e=Sn("canvas");return e.style.display="block",e}var Fo={},zr=null;function Oo(...e){let t="THREE."+e.shift();zr?zr("log",t,...e):console.log(t,...e)}function ih(e){let t=e[0];if(typeof t=="string"&&t.startsWith("TSL:")){let i=e[1];i&&i.isStackTrace?e[0]+=" "+i.getLocation():e[1]='Stack trace not available. Enable "THREE.Node.captureStackTrace" to capture stack traces.'}return e}function Qe(...e){e=ih(e);let t="THREE."+e.shift();if(zr)zr("warn",t,...e);else{let i=e[0];i&&i.isStackTrace?console.warn(i.getError(t)):console.warn(t,...e)}}function Xe(...e){e=ih(e);let t="THREE."+e.shift();if(zr)zr("error",t,...e);else{let i=e[0];i&&i.isStackTrace?console.error(i.getError(t)):console.error(t,...e)}}function Br(...e){let t=e.join(" ");t in Fo||(Fo[t]=!0,Qe(...e))}function Uc(e,t,i){return new Promise(function(r,a){function n(){switch(e.clientWaitSync(t,e.SYNC_FLUSH_COMMANDS_BIT,0)){case e.WAIT_FAILED:a();break;case e.TIMEOUT_EXPIRED:setTimeout(n,i);break;default:r()}}setTimeout(n,i)})}var Bc={[ps]:fs,[As]:vs,[ms]:_s,[fa]:gs,[fs]:ps,[vs]:As,[_s]:ms,[gs]:fa},pr=class{addEventListener(e,t){this._listeners===void 0&&(this._listeners={});let i=this._listeners;i[e]===void 0&&(i[e]=[]),i[e].indexOf(t)===-1&&i[e].push(t)}hasEventListener(e,t){let i=this._listeners;return i===void 0?!1:i[e]!==void 0&&i[e].indexOf(t)!==-1}removeEventListener(e,t){let i=this._listeners;if(i===void 0)return;let r=i[e];if(r!==void 0){let a=r.indexOf(t);a!==-1&&r.splice(a,1)}}dispatchEvent(e){let t=this._listeners;if(t===void 0)return;let i=t[e.type];if(i!==void 0){e.target=this;let r=i.slice(0);for(let a=0,n=r.length;a<n;a++)r[a].call(this,e);e.target=null}}},Ot=["00","01","02","03","04","05","06","07","08","09","0a","0b","0c","0d","0e","0f","10","11","12","13","14","15","16","17","18","19","1a","1b","1c","1d","1e","1f","20","21","22","23","24","25","26","27","28","29","2a","2b","2c","2d","2e","2f","30","31","32","33","34","35","36","37","38","39","3a","3b","3c","3d","3e","3f","40","41","42","43","44","45","46","47","48","49","4a","4b","4c","4d","4e","4f","50","51","52","53","54","55","56","57","58","59","5a","5b","5c","5d","5e","5f","60","61","62","63","64","65","66","67","68","69","6a","6b","6c","6d","6e","6f","70","71","72","73","74","75","76","77","78","79","7a","7b","7c","7d","7e","7f","80","81","82","83","84","85","86","87","88","89","8a","8b","8c","8d","8e","8f","90","91","92","93","94","95","96","97","98","99","9a","9b","9c","9d","9e","9f","a0","a1","a2","a3","a4","a5","a6","a7","a8","a9","aa","ab","ac","ad","ae","af","b0","b1","b2","b3","b4","b5","b6","b7","b8","b9","ba","bb","bc","bd","be","bf","c0","c1","c2","c3","c4","c5","c6","c7","c8","c9","ca","cb","cc","cd","ce","cf","d0","d1","d2","d3","d4","d5","d6","d7","d8","d9","da","db","dc","dd","de","df","e0","e1","e2","e3","e4","e5","e6","e7","e8","e9","ea","eb","ec","ed","ee","ef","f0","f1","f2","f3","f4","f5","f6","f7","f8","f9","fa","fb","fc","fd","fe","ff"],Nn=Math.PI/180,eo=180/Math.PI;function kr(){let e=Math.random()*4294967295|0,t=Math.random()*4294967295|0,i=Math.random()*4294967295|0,r=Math.random()*4294967295|0;return(Ot[e&255]+Ot[e>>8&255]+Ot[e>>16&255]+Ot[e>>24&255]+"-"+Ot[t&255]+Ot[t>>8&255]+"-"+Ot[t>>16&15|64]+Ot[t>>24&255]+"-"+Ot[i&63|128]+Ot[i>>8&255]+"-"+Ot[i>>16&255]+Ot[i>>24&255]+Ot[r&255]+Ot[r>>8&255]+Ot[r>>16&255]+Ot[r>>24&255]).toLowerCase()}function nt(e,t,i){return Math.max(t,Math.min(i,e))}function Fc(e,t){return(e%t+t)%t}function Un(e,t,i){return(1-i)*e+i*t}function jr(e,t){switch(t.constructor){case Float32Array:return e;case Uint32Array:return e/4294967295;case Uint16Array:return e/65535;case Uint8Array:case Uint8ClampedArray:return e/255;case Int32Array:return Math.max(e/2147483647,-1);case Int16Array:return Math.max(e/32767,-1);case Int8Array:return Math.max(e/127,-1);default:throw new Error("THREE.MathUtils: Invalid component type.")}}function qt(e,t){switch(t.constructor){case Float32Array:return e;case Uint32Array:return Math.round(e*4294967295);case Uint16Array:return Math.round(e*65535);case Uint8Array:case Uint8ClampedArray:return Math.round(e*255);case Int32Array:return Math.round(e*2147483647);case Int16Array:return Math.round(e*32767);case Int8Array:return Math.round(e*127);default:throw new Error("THREE.MathUtils: Invalid component type.")}}var rh=class{constructor(t=0,i=0){this.x=t,this.y=i}get width(){return this.x}set width(t){this.x=t}get height(){return this.y}set height(t){this.y=t}set(t,i){return this.x=t,this.y=i,this}setScalar(t){return this.x=t,this.y=t,this}setX(t){return this.x=t,this}setY(t){return this.y=t,this}setComponent(t,i){switch(t){case 0:this.x=i;break;case 1:this.y=i;break;default:throw new Error("THREE.Vector2: index is out of range: "+t)}return this}getComponent(t){switch(t){case 0:return this.x;case 1:return this.y;default:throw new Error("THREE.Vector2: index is out of range: "+t)}}clone(){return new this.constructor(this.x,this.y)}copy(t){return this.x=t.x,this.y=t.y,this}add(t){return this.x+=t.x,this.y+=t.y,this}addScalar(t){return this.x+=t,this.y+=t,this}addVectors(t,i){return this.x=t.x+i.x,this.y=t.y+i.y,this}addScaledVector(t,i){return this.x+=t.x*i,this.y+=t.y*i,this}sub(t){return this.x-=t.x,this.y-=t.y,this}subScalar(t){return this.x-=t,this.y-=t,this}subVectors(t,i){return this.x=t.x-i.x,this.y=t.y-i.y,this}multiply(t){return this.x*=t.x,this.y*=t.y,this}multiplyScalar(t){return this.x*=t,this.y*=t,this}divide(t){return this.x/=t.x,this.y/=t.y,this}divideScalar(t){return this.multiplyScalar(1/t)}applyMatrix3(t){let i=this.x,r=this.y,a=t.elements;return this.x=a[0]*i+a[3]*r+a[6],this.y=a[1]*i+a[4]*r+a[7],this}min(t){return this.x=Math.min(this.x,t.x),this.y=Math.min(this.y,t.y),this}max(t){return this.x=Math.max(this.x,t.x),this.y=Math.max(this.y,t.y),this}clamp(t,i){return this.x=nt(this.x,t.x,i.x),this.y=nt(this.y,t.y,i.y),this}clampScalar(t,i){return this.x=nt(this.x,t,i),this.y=nt(this.y,t,i),this}clampLength(t,i){let r=this.length();return this.divideScalar(r||1).multiplyScalar(nt(r,t,i))}floor(){return this.x=Math.floor(this.x),this.y=Math.floor(this.y),this}ceil(){return this.x=Math.ceil(this.x),this.y=Math.ceil(this.y),this}round(){return this.x=Math.round(this.x),this.y=Math.round(this.y),this}roundToZero(){return this.x=Math.trunc(this.x),this.y=Math.trunc(this.y),this}negate(){return this.x=-this.x,this.y=-this.y,this}dot(t){return this.x*t.x+this.y*t.y}cross(t){return this.x*t.y-this.y*t.x}lengthSq(){return this.x*this.x+this.y*this.y}length(){return Math.sqrt(this.x*this.x+this.y*this.y)}manhattanLength(){return Math.abs(this.x)+Math.abs(this.y)}normalize(){return this.divideScalar(this.length()||1)}angle(){return Math.atan2(-this.y,-this.x)+Math.PI}angleTo(t){let i=Math.sqrt(this.lengthSq()*t.lengthSq());if(i===0)return Math.PI/2;let r=this.dot(t)/i;return Math.acos(nt(r,-1,1))}distanceTo(t){return Math.sqrt(this.distanceToSquared(t))}distanceToSquared(t){let i=this.x-t.x,r=this.y-t.y;return i*i+r*r}manhattanDistanceTo(t){return Math.abs(this.x-t.x)+Math.abs(this.y-t.y)}setLength(t){return this.normalize().multiplyScalar(t)}lerp(t,i){return this.x+=(t.x-this.x)*i,this.y+=(t.y-this.y)*i,this}lerpVectors(t,i,r){return this.x=t.x+(i.x-t.x)*r,this.y=t.y+(i.y-t.y)*r,this}equals(t){return t.x===this.x&&t.y===this.y}fromArray(t,i=0){return this.x=t[i],this.y=t[i+1],this}toArray(t=[],i=0){return t[i]=this.x,t[i+1]=this.y,t}fromBufferAttribute(t,i){return this.x=t.getX(i),this.y=t.getY(i),this}rotateAround(t,i){let r=Math.cos(i),a=Math.sin(i),n=this.x-t.x,s=this.y-t.y;return this.x=n*r-s*a+t.x,this.y=n*a+s*r+t.y,this}random(){return this.x=Math.random(),this.y=Math.random(),this}*[Symbol.iterator](){yield this.x,yield this.y}};rh.prototype.isVector2=!0;var _e=rh,bi=class{constructor(e=0,t=0,i=0,r=1){this.isQuaternion=!0,this._x=e,this._y=t,this._z=i,this._w=r}static slerpFlat(e,t,i,r,a,n,s){let o=i[r+0],l=i[r+1],h=i[r+2],u=i[r+3],p=a[n+0],c=a[n+1],f=a[n+2],_=a[n+3];if(u!==_||o!==p||l!==c||h!==f){let M=o*p+l*c+h*f+u*_;M<0&&(p=-p,c=-c,f=-f,_=-_,M=-M);let A=1-s;if(M<.9995){let d=Math.acos(M),T=Math.sin(d);A=Math.sin(A*d)/T,s=Math.sin(s*d)/T,o=o*A+p*s,l=l*A+c*s,h=h*A+f*s,u=u*A+_*s}else{o=o*A+p*s,l=l*A+c*s,h=h*A+f*s,u=u*A+_*s;let d=1/Math.sqrt(o*o+l*l+h*h+u*u);o*=d,l*=d,h*=d,u*=d}}e[t]=o,e[t+1]=l,e[t+2]=h,e[t+3]=u}static multiplyQuaternionsFlat(e,t,i,r,a,n){let s=i[r],o=i[r+1],l=i[r+2],h=i[r+3],u=a[n],p=a[n+1],c=a[n+2],f=a[n+3];return e[t]=s*f+h*u+o*c-l*p,e[t+1]=o*f+h*p+l*u-s*c,e[t+2]=l*f+h*c+s*p-o*u,e[t+3]=h*f-s*u-o*p-l*c,e}get x(){return this._x}set x(e){this._x=e,this._onChangeCallback()}get y(){return this._y}set y(e){this._y=e,this._onChangeCallback()}get z(){return this._z}set z(e){this._z=e,this._onChangeCallback()}get w(){return this._w}set w(e){this._w=e,this._onChangeCallback()}set(e,t,i,r){return this._x=e,this._y=t,this._z=i,this._w=r,this._onChangeCallback(),this}clone(){return new this.constructor(this._x,this._y,this._z,this._w)}copy(e){return this._x=e.x,this._y=e.y,this._z=e.z,this._w=e.w,this._onChangeCallback(),this}setFromEuler(e,t=!0){let i=e._x,r=e._y,a=e._z,n=e._order,s=Math.cos,o=Math.sin,l=s(i/2),h=s(r/2),u=s(a/2),p=o(i/2),c=o(r/2),f=o(a/2);switch(n){case"XYZ":this._x=p*h*u+l*c*f,this._y=l*c*u-p*h*f,this._z=l*h*f+p*c*u,this._w=l*h*u-p*c*f;break;case"YXZ":this._x=p*h*u+l*c*f,this._y=l*c*u-p*h*f,this._z=l*h*f-p*c*u,this._w=l*h*u+p*c*f;break;case"ZXY":this._x=p*h*u-l*c*f,this._y=l*c*u+p*h*f,this._z=l*h*f+p*c*u,this._w=l*h*u-p*c*f;break;case"ZYX":this._x=p*h*u-l*c*f,this._y=l*c*u+p*h*f,this._z=l*h*f-p*c*u,this._w=l*h*u+p*c*f;break;case"YZX":this._x=p*h*u+l*c*f,this._y=l*c*u+p*h*f,this._z=l*h*f-p*c*u,this._w=l*h*u-p*c*f;break;case"XZY":this._x=p*h*u-l*c*f,this._y=l*c*u-p*h*f,this._z=l*h*f+p*c*u,this._w=l*h*u+p*c*f;break;default:Qe("Quaternion: .setFromEuler() encountered an unknown order: "+n)}return t===!0&&this._onChangeCallback(),this}setFromAxisAngle(e,t){let i=t/2,r=Math.sin(i);return this._x=e.x*r,this._y=e.y*r,this._z=e.z*r,this._w=Math.cos(i),this._onChangeCallback(),this}setFromRotationMatrix(e){let t=e.elements,i=t[0],r=t[4],a=t[8],n=t[1],s=t[5],o=t[9],l=t[2],h=t[6],u=t[10],p=i+s+u;if(p>0){let c=.5/Math.sqrt(p+1);this._w=.25/c,this._x=(h-o)*c,this._y=(a-l)*c,this._z=(n-r)*c}else if(i>s&&i>u){let c=2*Math.sqrt(1+i-s-u);this._w=(h-o)/c,this._x=.25*c,this._y=(r+n)/c,this._z=(a+l)/c}else if(s>u){let c=2*Math.sqrt(1+s-i-u);this._w=(a-l)/c,this._x=(r+n)/c,this._y=.25*c,this._z=(o+h)/c}else{let c=2*Math.sqrt(1+u-i-s);this._w=(n-r)/c,this._x=(a+l)/c,this._y=(o+h)/c,this._z=.25*c}return this._onChangeCallback(),this}setFromUnitVectors(e,t){let i=e.dot(t)+1;return i<1e-8?(i=0,Math.abs(e.x)>Math.abs(e.z)?(this._x=-e.y,this._y=e.x,this._z=0,this._w=i):(this._x=0,this._y=-e.z,this._z=e.y,this._w=i)):(this._x=e.y*t.z-e.z*t.y,this._y=e.z*t.x-e.x*t.z,this._z=e.x*t.y-e.y*t.x,this._w=i),this.normalize()}angleTo(e){return 2*Math.acos(Math.abs(nt(this.dot(e),-1,1)))}rotateTowards(e,t){let i=this.angleTo(e);if(i===0)return this;let r=Math.min(1,t/i);return this.slerp(e,r),this}identity(){return this.set(0,0,0,1)}invert(){return this.conjugate()}conjugate(){return this._x*=-1,this._y*=-1,this._z*=-1,this._onChangeCallback(),this}dot(e){return this._x*e._x+this._y*e._y+this._z*e._z+this._w*e._w}lengthSq(){return this._x*this._x+this._y*this._y+this._z*this._z+this._w*this._w}length(){return Math.sqrt(this._x*this._x+this._y*this._y+this._z*this._z+this._w*this._w)}normalize(){let e=this.length();return e===0?(this._x=0,this._y=0,this._z=0,this._w=1):(e=1/e,this._x=this._x*e,this._y=this._y*e,this._z=this._z*e,this._w=this._w*e),this._onChangeCallback(),this}multiply(e){return this.multiplyQuaternions(this,e)}premultiply(e){return this.multiplyQuaternions(e,this)}multiplyQuaternions(e,t){let i=e._x,r=e._y,a=e._z,n=e._w,s=t._x,o=t._y,l=t._z,h=t._w;return this._x=i*h+n*s+r*l-a*o,this._y=r*h+n*o+a*s-i*l,this._z=a*h+n*l+i*o-r*s,this._w=n*h-i*s-r*o-a*l,this._onChangeCallback(),this}slerp(e,t){let i=e._x,r=e._y,a=e._z,n=e._w,s=this.dot(e);s<0&&(i=-i,r=-r,a=-a,n=-n,s=-s);let o=1-t;if(s<.9995){let l=Math.acos(s),h=Math.sin(l);o=Math.sin(o*l)/h,t=Math.sin(t*l)/h,this._x=this._x*o+i*t,this._y=this._y*o+r*t,this._z=this._z*o+a*t,this._w=this._w*o+n*t,this._onChangeCallback()}else this._x=this._x*o+i*t,this._y=this._y*o+r*t,this._z=this._z*o+a*t,this._w=this._w*o+n*t,this.normalize();return this}slerpQuaternions(e,t,i){return this.copy(e).slerp(t,i)}random(){let e=2*Math.PI*Math.random(),t=2*Math.PI*Math.random(),i=Math.random(),r=Math.sqrt(1-i),a=Math.sqrt(i);return this.set(r*Math.sin(e),r*Math.cos(e),a*Math.sin(t),a*Math.cos(t))}equals(e){return e._x===this._x&&e._y===this._y&&e._z===this._z&&e._w===this._w}fromArray(e,t=0){return this._x=e[t],this._y=e[t+1],this._z=e[t+2],this._w=e[t+3],this._onChangeCallback(),this}toArray(e=[],t=0){return e[t]=this._x,e[t+1]=this._y,e[t+2]=this._z,e[t+3]=this._w,e}fromBufferAttribute(e,t){return this._x=e.getX(t),this._y=e.getY(t),this._z=e.getZ(t),this._w=e.getW(t),this._onChangeCallback(),this}toJSON(){return this.toArray()}_onChange(e){return this._onChangeCallback=e,this}_onChangeCallback(){}*[Symbol.iterator](){yield this._x,yield this._y,yield this._z,yield this._w}},ah=class{constructor(t=0,i=0,r=0){this.x=t,this.y=i,this.z=r}set(t,i,r){return r===void 0&&(r=this.z),this.x=t,this.y=i,this.z=r,this}setScalar(t){return this.x=t,this.y=t,this.z=t,this}setX(t){return this.x=t,this}setY(t){return this.y=t,this}setZ(t){return this.z=t,this}setComponent(t,i){switch(t){case 0:this.x=i;break;case 1:this.y=i;break;case 2:this.z=i;break;default:throw new Error("THREE.Vector3: index is out of range: "+t)}return this}getComponent(t){switch(t){case 0:return this.x;case 1:return this.y;case 2:return this.z;default:throw new Error("THREE.Vector3: index is out of range: "+t)}}clone(){return new this.constructor(this.x,this.y,this.z)}copy(t){return this.x=t.x,this.y=t.y,this.z=t.z,this}add(t){return this.x+=t.x,this.y+=t.y,this.z+=t.z,this}addScalar(t){return this.x+=t,this.y+=t,this.z+=t,this}addVectors(t,i){return this.x=t.x+i.x,this.y=t.y+i.y,this.z=t.z+i.z,this}addScaledVector(t,i){return this.x+=t.x*i,this.y+=t.y*i,this.z+=t.z*i,this}sub(t){return this.x-=t.x,this.y-=t.y,this.z-=t.z,this}subScalar(t){return this.x-=t,this.y-=t,this.z-=t,this}subVectors(t,i){return this.x=t.x-i.x,this.y=t.y-i.y,this.z=t.z-i.z,this}multiply(t){return this.x*=t.x,this.y*=t.y,this.z*=t.z,this}multiplyScalar(t){return this.x*=t,this.y*=t,this.z*=t,this}multiplyVectors(t,i){return this.x=t.x*i.x,this.y=t.y*i.y,this.z=t.z*i.z,this}applyEuler(t){return this.applyQuaternion(zo.setFromEuler(t))}applyAxisAngle(t,i){return this.applyQuaternion(zo.setFromAxisAngle(t,i))}applyMatrix3(t){let i=this.x,r=this.y,a=this.z,n=t.elements;return this.x=n[0]*i+n[3]*r+n[6]*a,this.y=n[1]*i+n[4]*r+n[7]*a,this.z=n[2]*i+n[5]*r+n[8]*a,this}applyNormalMatrix(t){return this.applyMatrix3(t).normalize()}applyMatrix4(t){let i=this.x,r=this.y,a=this.z,n=t.elements,s=1/(n[3]*i+n[7]*r+n[11]*a+n[15]);return this.x=(n[0]*i+n[4]*r+n[8]*a+n[12])*s,this.y=(n[1]*i+n[5]*r+n[9]*a+n[13])*s,this.z=(n[2]*i+n[6]*r+n[10]*a+n[14])*s,this}applyQuaternion(t){let i=this.x,r=this.y,a=this.z,n=t.x,s=t.y,o=t.z,l=t.w,h=2*(s*a-o*r),u=2*(o*i-n*a),p=2*(n*r-s*i);return this.x=i+l*h+s*p-o*u,this.y=r+l*u+o*h-n*p,this.z=a+l*p+n*u-s*h,this}project(t){return this.applyMatrix4(t.matrixWorldInverse).applyMatrix4(t.projectionMatrix)}unproject(t){return this.applyMatrix4(t.projectionMatrixInverse).applyMatrix4(t.matrixWorld)}transformDirection(t){let i=this.x,r=this.y,a=this.z,n=t.elements;return this.x=n[0]*i+n[4]*r+n[8]*a,this.y=n[1]*i+n[5]*r+n[9]*a,this.z=n[2]*i+n[6]*r+n[10]*a,this.normalize()}divide(t){return this.x/=t.x,this.y/=t.y,this.z/=t.z,this}divideScalar(t){return this.multiplyScalar(1/t)}min(t){return this.x=Math.min(this.x,t.x),this.y=Math.min(this.y,t.y),this.z=Math.min(this.z,t.z),this}max(t){return this.x=Math.max(this.x,t.x),this.y=Math.max(this.y,t.y),this.z=Math.max(this.z,t.z),this}clamp(t,i){return this.x=nt(this.x,t.x,i.x),this.y=nt(this.y,t.y,i.y),this.z=nt(this.z,t.z,i.z),this}clampScalar(t,i){return this.x=nt(this.x,t,i),this.y=nt(this.y,t,i),this.z=nt(this.z,t,i),this}clampLength(t,i){let r=this.length();return this.divideScalar(r||1).multiplyScalar(nt(r,t,i))}floor(){return this.x=Math.floor(this.x),this.y=Math.floor(this.y),this.z=Math.floor(this.z),this}ceil(){return this.x=Math.ceil(this.x),this.y=Math.ceil(this.y),this.z=Math.ceil(this.z),this}round(){return this.x=Math.round(this.x),this.y=Math.round(this.y),this.z=Math.round(this.z),this}roundToZero(){return this.x=Math.trunc(this.x),this.y=Math.trunc(this.y),this.z=Math.trunc(this.z),this}negate(){return this.x=-this.x,this.y=-this.y,this.z=-this.z,this}dot(t){return this.x*t.x+this.y*t.y+this.z*t.z}lengthSq(){return this.x*this.x+this.y*this.y+this.z*this.z}length(){return Math.sqrt(this.x*this.x+this.y*this.y+this.z*this.z)}manhattanLength(){return Math.abs(this.x)+Math.abs(this.y)+Math.abs(this.z)}normalize(){return this.divideScalar(this.length()||1)}setLength(t){return this.normalize().multiplyScalar(t)}lerp(t,i){return this.x+=(t.x-this.x)*i,this.y+=(t.y-this.y)*i,this.z+=(t.z-this.z)*i,this}lerpVectors(t,i,r){return this.x=t.x+(i.x-t.x)*r,this.y=t.y+(i.y-t.y)*r,this.z=t.z+(i.z-t.z)*r,this}cross(t){return this.crossVectors(this,t)}crossVectors(t,i){let r=t.x,a=t.y,n=t.z,s=i.x,o=i.y,l=i.z;return this.x=a*l-n*o,this.y=n*s-r*l,this.z=r*o-a*s,this}projectOnVector(t){let i=t.lengthSq();if(i===0)return this.set(0,0,0);let r=t.dot(this)/i;return this.copy(t).multiplyScalar(r)}projectOnPlane(t){return Bn.copy(this).projectOnVector(t),this.sub(Bn)}reflect(t){return this.sub(Bn.copy(t).multiplyScalar(2*this.dot(t)))}angleTo(t){let i=Math.sqrt(this.lengthSq()*t.lengthSq());if(i===0)return Math.PI/2;let r=this.dot(t)/i;return Math.acos(nt(r,-1,1))}distanceTo(t){return Math.sqrt(this.distanceToSquared(t))}distanceToSquared(t){let i=this.x-t.x,r=this.y-t.y,a=this.z-t.z;return i*i+r*r+a*a}manhattanDistanceTo(t){return Math.abs(this.x-t.x)+Math.abs(this.y-t.y)+Math.abs(this.z-t.z)}setFromSpherical(t){return this.setFromSphericalCoords(t.radius,t.phi,t.theta)}setFromSphericalCoords(t,i,r){let a=Math.sin(i)*t;return this.x=a*Math.sin(r),this.y=Math.cos(i)*t,this.z=a*Math.cos(r),this}setFromCylindrical(t){return this.setFromCylindricalCoords(t.radius,t.theta,t.y)}setFromCylindricalCoords(t,i,r){return this.x=t*Math.sin(i),this.y=r,this.z=t*Math.cos(i),this}setFromMatrixPosition(t){let i=t.elements;return this.x=i[12],this.y=i[13],this.z=i[14],this}setFromMatrixScale(t){let i=this.setFromMatrixColumn(t,0).length(),r=this.setFromMatrixColumn(t,1).length(),a=this.setFromMatrixColumn(t,2).length();return this.x=i,this.y=r,this.z=a,this}setFromMatrixColumn(t,i){return this.fromArray(t.elements,i*4)}setFromMatrix3Column(t,i){return this.fromArray(t.elements,i*3)}setFromEuler(t){return this.x=t._x,this.y=t._y,this.z=t._z,this}setFromColor(t){return this.x=t.r,this.y=t.g,this.z=t.b,this}equals(t){return t.x===this.x&&t.y===this.y&&t.z===this.z}fromArray(t,i=0){return this.x=t[i],this.y=t[i+1],this.z=t[i+2],this}toArray(t=[],i=0){return t[i]=this.x,t[i+1]=this.y,t[i+2]=this.z,t}fromBufferAttribute(t,i){return this.x=t.getX(i),this.y=t.getY(i),this.z=t.getZ(i),this}random(){return this.x=Math.random(),this.y=Math.random(),this.z=Math.random(),this}randomDirection(){let t=Math.random()*Math.PI*2,i=Math.random()*2-1,r=Math.sqrt(1-i*i);return this.x=r*Math.cos(t),this.y=i,this.z=r*Math.sin(t),this}*[Symbol.iterator](){yield this.x,yield this.y,yield this.z}};ah.prototype.isVector3=!0;var F=ah,Bn=new F,zo=new bi,nh=class{constructor(t,i,r,a,n,s,o,l,h){this.elements=[1,0,0,0,1,0,0,0,1],t!==void 0&&this.set(t,i,r,a,n,s,o,l,h)}set(t,i,r,a,n,s,o,l,h){let u=this.elements;return u[0]=t,u[1]=a,u[2]=o,u[3]=i,u[4]=n,u[5]=l,u[6]=r,u[7]=s,u[8]=h,this}identity(){return this.set(1,0,0,0,1,0,0,0,1),this}copy(t){let i=this.elements,r=t.elements;return i[0]=r[0],i[1]=r[1],i[2]=r[2],i[3]=r[3],i[4]=r[4],i[5]=r[5],i[6]=r[6],i[7]=r[7],i[8]=r[8],this}extractBasis(t,i,r){return t.setFromMatrix3Column(this,0),i.setFromMatrix3Column(this,1),r.setFromMatrix3Column(this,2),this}setFromMatrix4(t){let i=t.elements;return this.set(i[0],i[4],i[8],i[1],i[5],i[9],i[2],i[6],i[10]),this}multiply(t){return this.multiplyMatrices(this,t)}premultiply(t){return this.multiplyMatrices(t,this)}multiplyMatrices(t,i){let r=t.elements,a=i.elements,n=this.elements,s=r[0],o=r[3],l=r[6],h=r[1],u=r[4],p=r[7],c=r[2],f=r[5],_=r[8],M=a[0],A=a[3],d=a[6],T=a[1],w=a[4],x=a[7],E=a[2],b=a[5],C=a[8];return n[0]=s*M+o*T+l*E,n[3]=s*A+o*w+l*b,n[6]=s*d+o*x+l*C,n[1]=h*M+u*T+p*E,n[4]=h*A+u*w+p*b,n[7]=h*d+u*x+p*C,n[2]=c*M+f*T+_*E,n[5]=c*A+f*w+_*b,n[8]=c*d+f*x+_*C,this}multiplyScalar(t){let i=this.elements;return i[0]*=t,i[3]*=t,i[6]*=t,i[1]*=t,i[4]*=t,i[7]*=t,i[2]*=t,i[5]*=t,i[8]*=t,this}determinant(){let t=this.elements,i=t[0],r=t[1],a=t[2],n=t[3],s=t[4],o=t[5],l=t[6],h=t[7],u=t[8];return i*s*u-i*o*h-r*n*u+r*o*l+a*n*h-a*s*l}invert(){let t=this.elements,i=t[0],r=t[1],a=t[2],n=t[3],s=t[4],o=t[5],l=t[6],h=t[7],u=t[8],p=u*s-o*h,c=o*l-u*n,f=h*n-s*l,_=i*p+r*c+a*f;if(_===0)return this.set(0,0,0,0,0,0,0,0,0);let M=1/_;return t[0]=p*M,t[1]=(a*h-u*r)*M,t[2]=(o*r-a*s)*M,t[3]=c*M,t[4]=(u*i-a*l)*M,t[5]=(a*n-o*i)*M,t[6]=f*M,t[7]=(r*l-h*i)*M,t[8]=(s*i-r*n)*M,this}transpose(){let t,i=this.elements;return t=i[1],i[1]=i[3],i[3]=t,t=i[2],i[2]=i[6],i[6]=t,t=i[5],i[5]=i[7],i[7]=t,this}getNormalMatrix(t){return this.setFromMatrix4(t).invert().transpose()}transposeIntoArray(t){let i=this.elements;return t[0]=i[0],t[1]=i[3],t[2]=i[6],t[3]=i[1],t[4]=i[4],t[5]=i[7],t[6]=i[2],t[7]=i[5],t[8]=i[8],this}setUvTransform(t,i,r,a,n,s,o){let l=Math.cos(n),h=Math.sin(n);return this.set(r*l,r*h,-r*(l*s+h*o)+s+t,-a*h,a*l,-a*(-h*s+l*o)+o+i,0,0,1),this}scale(t,i){return Br("Matrix3: .scale() is deprecated. Use .makeScale() instead."),this.premultiply(Fn.makeScale(t,i)),this}rotate(t){return Br("Matrix3: .rotate() is deprecated. Use .makeRotation() instead."),this.premultiply(Fn.makeRotation(-t)),this}translate(t,i){return Br("Matrix3: .translate() is deprecated. Use .makeTranslation() instead."),this.premultiply(Fn.makeTranslation(t,i)),this}makeTranslation(t,i){return t.isVector2?this.set(1,0,t.x,0,1,t.y,0,0,1):this.set(1,0,t,0,1,i,0,0,1),this}makeRotation(t){let i=Math.cos(t),r=Math.sin(t);return this.set(i,-r,0,r,i,0,0,0,1),this}makeScale(t,i){return this.set(t,0,0,0,i,0,0,0,1),this}equals(t){let i=this.elements,r=t.elements;for(let a=0;a<9;a++)if(i[a]!==r[a])return!1;return!0}fromArray(t,i=0){for(let r=0;r<9;r++)this.elements[r]=t[r+i];return this}toArray(t=[],i=0){let r=this.elements;return t[i]=r[0],t[i+1]=r[1],t[i+2]=r[2],t[i+3]=r[3],t[i+4]=r[4],t[i+5]=r[5],t[i+6]=r[6],t[i+7]=r[7],t[i+8]=r[8],t}clone(){return new this.constructor().fromArray(this.elements)}};nh.prototype.isMatrix3=!0;var et=nh,Fn=new et,Ho=new et().set(.4123908,.3575843,.1804808,.212639,.7151687,.0721923,.0193308,.1191948,.9505322),Go=new et().set(3.2409699,-1.5373832,-.4986108,-.9692436,1.8759675,.0415551,.0556301,-.203977,1.0569715);function Oc(){let e={enabled:!0,workingColorSpace:Mn,spaces:{},convert:function(a,n,s){return this.enabled===!1||n===s||!n||!s||(this.spaces[n].transfer===_t&&(a.r=Vi(a.r),a.g=Vi(a.g),a.b=Vi(a.b)),this.spaces[n].primaries!==this.spaces[s].primaries&&(a.applyMatrix3(this.spaces[n].toXYZ),a.applyMatrix3(this.spaces[s].fromXYZ)),this.spaces[s].transfer===_t&&(a.r=Fr(a.r),a.g=Fr(a.g),a.b=Fr(a.b))),a},workingToColorSpace:function(a,n){return this.convert(a,this.workingColorSpace,n)},colorSpaceToWorking:function(a,n){return this.convert(a,n,this.workingColorSpace)},getPrimaries:function(a){return this.spaces[a].primaries},getTransfer:function(a){return a===Zi?xn:this.spaces[a].transfer},getToneMappingMode:function(a){return this.spaces[a].outputColorSpaceConfig.toneMappingMode||"standard"},getLuminanceCoefficients:function(a,n=this.workingColorSpace){return a.fromArray(this.spaces[n].luminanceCoefficients)},define:function(a){Object.assign(this.spaces,a)},_getMatrix:function(a,n,s){return a.copy(this.spaces[n].toXYZ).multiply(this.spaces[s].fromXYZ)},_getDrawingBufferColorSpace:function(a){return this.spaces[a].outputColorSpaceConfig.drawingBufferColorSpace},_getUnpackColorSpace:function(a=this.workingColorSpace){return this.spaces[a].workingColorSpaceConfig.unpackColorSpace},fromWorkingColorSpace:function(a,n){return Br("ColorManagement: .fromWorkingColorSpace() has been renamed to .workingToColorSpace()."),e.workingToColorSpace(a,n)},toWorkingColorSpace:function(a,n){return Br("ColorManagement: .toWorkingColorSpace() has been renamed to .colorSpaceToWorking()."),e.colorSpaceToWorking(a,n)}},t=[.64,.33,.3,.6,.15,.06],i=[.2126,.7152,.0722],r=[.3127,.329];return e.define({[Mn]:{primaries:t,whitePoint:r,transfer:xn,toXYZ:Ho,fromXYZ:Go,luminanceCoefficients:i,workingColorSpaceConfig:{unpackColorSpace:ti},outputColorSpaceConfig:{drawingBufferColorSpace:ti}},[ti]:{primaries:t,whitePoint:r,transfer:_t,toXYZ:Ho,fromXYZ:Go,luminanceCoefficients:i,outputColorSpaceConfig:{drawingBufferColorSpace:ti}}}),e}var dt=Oc();function Vi(e){return e<.04045?e*.0773993808:Math.pow(e*.9478672986+.0521327014,2.4)}function Fr(e){return e<.0031308?e*12.92:1.055*Math.pow(e,.41666)-.055}var gr,zc=class{static getDataURL(e,t="image/png"){if(/^data:/i.test(e.src)||typeof HTMLCanvasElement>"u")return e.src;let i;if(e instanceof HTMLCanvasElement)i=e;else{gr===void 0&&(gr=Sn("canvas")),gr.width=e.width,gr.height=e.height;let r=gr.getContext("2d");e instanceof ImageData?r.putImageData(e,0,0):r.drawImage(e,0,0,e.width,e.height),i=gr}return i.toDataURL(t)}static sRGBToLinear(e){if(typeof HTMLImageElement<"u"&&e instanceof HTMLImageElement||typeof HTMLCanvasElement<"u"&&e instanceof HTMLCanvasElement||typeof ImageBitmap<"u"&&e instanceof ImageBitmap){let t=Sn("canvas");t.width=e.width,t.height=e.height;let i=t.getContext("2d");i.drawImage(e,0,0,e.width,e.height);let r=i.getImageData(0,0,e.width,e.height),a=r.data;for(let n=0;n<a.length;n++)a[n]=Vi(a[n]/255)*255;return i.putImageData(r,0,0),t}else if(e.data){let t=e.data.slice(0);for(let i=0;i<t.length;i++)t instanceof Uint8Array||t instanceof Uint8ClampedArray?t[i]=Math.floor(Vi(t[i]/255)*255):t[i]=Vi(t[i]);return{data:t,width:e.width,height:e.height}}else return Qe("ImageUtils.sRGBToLinear(): Unsupported image type. No color space conversion applied."),e}},Hc=0,Mo=class{constructor(e=null){this.isTextureSource=!0,Object.defineProperty(this,"id",{value:Hc++}),this.uuid=kr(),this.data=e,this.dataReady=!0,this.version=0}getSize(e){let t=this.data;return typeof HTMLVideoElement<"u"&&t instanceof HTMLVideoElement?e.set(t.videoWidth,t.videoHeight,0):typeof VideoFrame<"u"&&t instanceof VideoFrame?e.set(t.displayWidth,t.displayHeight,0):t!==null?e.set(t.width,t.height,t.depth||0):e.set(0,0,0),e}set needsUpdate(e){e===!0&&this.version++}toJSON(e){let t=e===void 0||typeof e=="string";if(!t&&e.images[this.uuid]!==void 0)return e.images[this.uuid];let i={uuid:this.uuid,url:""},r=this.data;if(r!==null){let a;if(Array.isArray(r)){a=[];for(let n=0,s=r.length;n<s;n++)r[n].isDataTexture?a.push(On(r[n].image)):a.push(On(r[n]))}else a=On(r);i.url=a}return t||(e.images[this.uuid]=i),i}};function On(e){return typeof HTMLImageElement<"u"&&e instanceof HTMLImageElement||typeof HTMLCanvasElement<"u"&&e instanceof HTMLCanvasElement||typeof ImageBitmap<"u"&&e instanceof ImageBitmap?zc.getDataURL(e):e.data?{data:Array.from(e.data),width:e.width,height:e.height,type:e.data.constructor.name}:(Qe("Texture: Unable to serialize Texture."),{})}var Gc=0,zn=new F,li=class pn extends pr{constructor(t=pn.DEFAULT_IMAGE,i=pn.DEFAULT_MAPPING,r=Hi,a=Hi,n=Ht,s=or,o=mi,l=ri,h=pn.DEFAULT_ANISOTROPY,u=Zi){super(),this.isTexture=!0,Object.defineProperty(this,"id",{value:Gc++}),this.uuid=kr(),this.name="",this.source=new Mo(t),this.mipmaps=[],this.mapping=i,this.channel=0,this.wrapS=r,this.wrapT=a,this.magFilter=n,this.minFilter=s,this.anisotropy=h,this.format=o,this.internalFormat=null,this.type=l,this.offset=new _e(0,0),this.repeat=new _e(1,1),this.center=new _e(0,0),this.rotation=0,this.matrixAutoUpdate=!0,this.matrix=new et,this.generateMipmaps=!0,this.premultiplyAlpha=!1,this.flipY=!0,this.unpackAlignment=4,this.colorSpace=u,this.userData={},this.updateRanges=[],this.version=0,this.onUpdate=null,this.renderTarget=null,this.isRenderTargetTexture=!1,this.isArrayTexture=!!(t&&t.depth&&t.depth>1),this.pmremVersion=0,this.normalized=!1}get width(){return this.source.getSize(zn).x}get height(){return this.source.getSize(zn).y}get depth(){return this.source.getSize(zn).z}get image(){return this.source.data}set image(t){this.source.data=t}updateMatrix(){this.matrix.setUvTransform(this.offset.x,this.offset.y,this.repeat.x,this.repeat.y,this.rotation,this.center.x,this.center.y)}addUpdateRange(t,i){this.updateRanges.push({start:t,count:i})}clearUpdateRanges(){this.updateRanges.length=0}clone(){return new this.constructor().copy(this)}copy(t){return this.name=t.name,this.source=t.source,this.mipmaps=t.mipmaps.slice(0),this.mapping=t.mapping,this.channel=t.channel,this.wrapS=t.wrapS,this.wrapT=t.wrapT,this.magFilter=t.magFilter,this.minFilter=t.minFilter,this.anisotropy=t.anisotropy,this.format=t.format,this.internalFormat=t.internalFormat,this.type=t.type,this.normalized=t.normalized,this.offset.copy(t.offset),this.repeat.copy(t.repeat),this.center.copy(t.center),this.rotation=t.rotation,this.matrixAutoUpdate=t.matrixAutoUpdate,this.matrix.copy(t.matrix),this.generateMipmaps=t.generateMipmaps,this.premultiplyAlpha=t.premultiplyAlpha,this.flipY=t.flipY,this.unpackAlignment=t.unpackAlignment,this.colorSpace=t.colorSpace,this.renderTarget=t.renderTarget,this.isRenderTargetTexture=t.isRenderTargetTexture,this.isArrayTexture=t.isArrayTexture,this.userData=JSON.parse(JSON.stringify(t.userData)),this.needsUpdate=!0,this}setValues(t){for(let i in t){let r=t[i];if(r===void 0){Qe(`Texture.setValues(): parameter '${i}' has value of undefined.`);continue}let a=this[i];if(a===void 0){Qe(`Texture.setValues(): property '${i}' does not exist.`);continue}a&&r&&a.isVector2&&r.isVector2||a&&r&&a.isVector3&&r.isVector3||a&&r&&a.isMatrix3&&r.isMatrix3?a.copy(r):this[i]=r}}toJSON(t){let i=t===void 0||typeof t=="string";if(!i&&t.textures[this.uuid]!==void 0)return t.textures[this.uuid];let r={metadata:{version:4.7,type:"Texture",generator:"Texture.toJSON"},uuid:this.uuid,name:this.name,image:this.source.toJSON(t).uuid,mapping:this.mapping,channel:this.channel,repeat:[this.repeat.x,this.repeat.y],offset:[this.offset.x,this.offset.y],center:[this.center.x,this.center.y],rotation:this.rotation,wrap:[this.wrapS,this.wrapT],format:this.format,internalFormat:this.internalFormat,type:this.type,normalized:this.normalized,colorSpace:this.colorSpace,minFilter:this.minFilter,magFilter:this.magFilter,anisotropy:this.anisotropy,flipY:this.flipY,generateMipmaps:this.generateMipmaps,premultiplyAlpha:this.premultiplyAlpha,unpackAlignment:this.unpackAlignment};return Object.keys(this.userData).length>0&&(r.userData=this.userData),i||(t.textures[this.uuid]=r),r}dispose(){this.dispatchEvent({type:"dispose"})}transformUv(t){if(this.mapping!==ql)return t;if(t.applyMatrix3(this.matrix),t.x<0||t.x>1)switch(this.wrapS){case Ms:t.x=t.x-Math.floor(t.x);break;case Hi:t.x=t.x<0?0:1;break;case xs:Math.abs(Math.floor(t.x)%2)===1?t.x=Math.ceil(t.x)-t.x:t.x=t.x-Math.floor(t.x);break}if(t.y<0||t.y>1)switch(this.wrapT){case Ms:t.y=t.y-Math.floor(t.y);break;case Hi:t.y=t.y<0?0:1;break;case xs:Math.abs(Math.floor(t.y)%2)===1?t.y=Math.ceil(t.y)-t.y:t.y=t.y-Math.floor(t.y);break}return this.flipY&&(t.y=1-t.y),t}set needsUpdate(t){t===!0&&(this.version++,this.source.needsUpdate=!0)}set needsPMREMUpdate(t){t===!0&&this.pmremVersion++}};li.DEFAULT_IMAGE=null;li.DEFAULT_MAPPING=ql;li.DEFAULT_ANISOTROPY=1;var sh=class{constructor(t=0,i=0,r=0,a=1){this.x=t,this.y=i,this.z=r,this.w=a}get width(){return this.z}set width(t){this.z=t}get height(){return this.w}set height(t){this.w=t}set(t,i,r,a){return this.x=t,this.y=i,this.z=r,this.w=a,this}setScalar(t){return this.x=t,this.y=t,this.z=t,this.w=t,this}setX(t){return this.x=t,this}setY(t){return this.y=t,this}setZ(t){return this.z=t,this}setW(t){return this.w=t,this}setComponent(t,i){switch(t){case 0:this.x=i;break;case 1:this.y=i;break;case 2:this.z=i;break;case 3:this.w=i;break;default:throw new Error("THREE.Vector4: index is out of range: "+t)}return this}getComponent(t){switch(t){case 0:return this.x;case 1:return this.y;case 2:return this.z;case 3:return this.w;default:throw new Error("THREE.Vector4: index is out of range: "+t)}}clone(){return new this.constructor(this.x,this.y,this.z,this.w)}copy(t){return this.x=t.x,this.y=t.y,this.z=t.z,this.w=t.w!==void 0?t.w:1,this}add(t){return this.x+=t.x,this.y+=t.y,this.z+=t.z,this.w+=t.w,this}addScalar(t){return this.x+=t,this.y+=t,this.z+=t,this.w+=t,this}addVectors(t,i){return this.x=t.x+i.x,this.y=t.y+i.y,this.z=t.z+i.z,this.w=t.w+i.w,this}addScaledVector(t,i){return this.x+=t.x*i,this.y+=t.y*i,this.z+=t.z*i,this.w+=t.w*i,this}sub(t){return this.x-=t.x,this.y-=t.y,this.z-=t.z,this.w-=t.w,this}subScalar(t){return this.x-=t,this.y-=t,this.z-=t,this.w-=t,this}subVectors(t,i){return this.x=t.x-i.x,this.y=t.y-i.y,this.z=t.z-i.z,this.w=t.w-i.w,this}multiply(t){return this.x*=t.x,this.y*=t.y,this.z*=t.z,this.w*=t.w,this}multiplyScalar(t){return this.x*=t,this.y*=t,this.z*=t,this.w*=t,this}applyMatrix4(t){let i=this.x,r=this.y,a=this.z,n=this.w,s=t.elements;return this.x=s[0]*i+s[4]*r+s[8]*a+s[12]*n,this.y=s[1]*i+s[5]*r+s[9]*a+s[13]*n,this.z=s[2]*i+s[6]*r+s[10]*a+s[14]*n,this.w=s[3]*i+s[7]*r+s[11]*a+s[15]*n,this}divide(t){return this.x/=t.x,this.y/=t.y,this.z/=t.z,this.w/=t.w,this}divideScalar(t){return this.multiplyScalar(1/t)}setAxisAngleFromQuaternion(t){this.w=2*Math.acos(t.w);let i=Math.sqrt(1-t.w*t.w);return i<1e-4?(this.x=1,this.y=0,this.z=0):(this.x=t.x/i,this.y=t.y/i,this.z=t.z/i),this}setAxisAngleFromRotationMatrix(t){let i,r,a,n,s=t.elements,o=s[0],l=s[4],h=s[8],u=s[1],p=s[5],c=s[9],f=s[2],_=s[6],M=s[10];if(Math.abs(l-u)<.01&&Math.abs(h-f)<.01&&Math.abs(c-_)<.01){if(Math.abs(l+u)<.1&&Math.abs(h+f)<.1&&Math.abs(c+_)<.1&&Math.abs(o+p+M-3)<.1)return this.set(1,0,0,0),this;i=Math.PI;let d=(o+1)/2,T=(p+1)/2,w=(M+1)/2,x=(l+u)/4,E=(h+f)/4,b=(c+_)/4;return d>T&&d>w?d<.01?(r=0,a=.707106781,n=.707106781):(r=Math.sqrt(d),a=x/r,n=E/r):T>w?T<.01?(r=.707106781,a=0,n=.707106781):(a=Math.sqrt(T),r=x/a,n=b/a):w<.01?(r=.707106781,a=.707106781,n=0):(n=Math.sqrt(w),r=E/n,a=b/n),this.set(r,a,n,i),this}let A=Math.sqrt((_-c)*(_-c)+(h-f)*(h-f)+(u-l)*(u-l));return Math.abs(A)<.001&&(A=1),this.x=(_-c)/A,this.y=(h-f)/A,this.z=(u-l)/A,this.w=Math.acos((o+p+M-1)/2),this}setFromMatrixPosition(t){let i=t.elements;return this.x=i[12],this.y=i[13],this.z=i[14],this.w=i[15],this}min(t){return this.x=Math.min(this.x,t.x),this.y=Math.min(this.y,t.y),this.z=Math.min(this.z,t.z),this.w=Math.min(this.w,t.w),this}max(t){return this.x=Math.max(this.x,t.x),this.y=Math.max(this.y,t.y),this.z=Math.max(this.z,t.z),this.w=Math.max(this.w,t.w),this}clamp(t,i){return this.x=nt(this.x,t.x,i.x),this.y=nt(this.y,t.y,i.y),this.z=nt(this.z,t.z,i.z),this.w=nt(this.w,t.w,i.w),this}clampScalar(t,i){return this.x=nt(this.x,t,i),this.y=nt(this.y,t,i),this.z=nt(this.z,t,i),this.w=nt(this.w,t,i),this}clampLength(t,i){let r=this.length();return this.divideScalar(r||1).multiplyScalar(nt(r,t,i))}floor(){return this.x=Math.floor(this.x),this.y=Math.floor(this.y),this.z=Math.floor(this.z),this.w=Math.floor(this.w),this}ceil(){return this.x=Math.ceil(this.x),this.y=Math.ceil(this.y),this.z=Math.ceil(this.z),this.w=Math.ceil(this.w),this}round(){return this.x=Math.round(this.x),this.y=Math.round(this.y),this.z=Math.round(this.z),this.w=Math.round(this.w),this}roundToZero(){return this.x=Math.trunc(this.x),this.y=Math.trunc(this.y),this.z=Math.trunc(this.z),this.w=Math.trunc(this.w),this}negate(){return this.x=-this.x,this.y=-this.y,this.z=-this.z,this.w=-this.w,this}dot(t){return this.x*t.x+this.y*t.y+this.z*t.z+this.w*t.w}lengthSq(){return this.x*this.x+this.y*this.y+this.z*this.z+this.w*this.w}length(){return Math.sqrt(this.x*this.x+this.y*this.y+this.z*this.z+this.w*this.w)}manhattanLength(){return Math.abs(this.x)+Math.abs(this.y)+Math.abs(this.z)+Math.abs(this.w)}normalize(){return this.divideScalar(this.length()||1)}setLength(t){return this.normalize().multiplyScalar(t)}lerp(t,i){return this.x+=(t.x-this.x)*i,this.y+=(t.y-this.y)*i,this.z+=(t.z-this.z)*i,this.w+=(t.w-this.w)*i,this}lerpVectors(t,i,r){return this.x=t.x+(i.x-t.x)*r,this.y=t.y+(i.y-t.y)*r,this.z=t.z+(i.z-t.z)*r,this.w=t.w+(i.w-t.w)*r,this}equals(t){return t.x===this.x&&t.y===this.y&&t.z===this.z&&t.w===this.w}fromArray(t,i=0){return this.x=t[i],this.y=t[i+1],this.z=t[i+2],this.w=t[i+3],this}toArray(t=[],i=0){return t[i]=this.x,t[i+1]=this.y,t[i+2]=this.z,t[i+3]=this.w,t}fromBufferAttribute(t,i){return this.x=t.getX(i),this.y=t.getY(i),this.z=t.getZ(i),this.w=t.getW(i),this}random(){return this.x=Math.random(),this.y=Math.random(),this.z=Math.random(),this.w=Math.random(),this}*[Symbol.iterator](){yield this.x,yield this.y,yield this.z,yield this.w}};sh.prototype.isVector4=!0;var Dt=sh,Vc=class extends pr{constructor(e=1,t=1,i={}){super(),i=Object.assign({generateMipmaps:!1,internalFormat:null,minFilter:Ht,depthBuffer:!0,stencilBuffer:!1,resolveColorBuffer:!0,resolveDepthBuffer:!0,resolveStencilBuffer:!0,storeMultisampledColorBuffer:!0,storeMultisampledDepthBuffer:!0,storeMultisampledStencilBuffer:!0,depthTexture:null,samples:0,count:1,depth:1,multiview:!1,useArrayDepthTexture:!1},i),this.isRenderTarget=!0,this.width=e,this.height=t,this.depth=i.depth,this.scissor=new Dt(0,0,e,t),this.scissorTest=!1,this.viewport=new Dt(0,0,e,t),this.textures=[];let r={width:e,height:t,depth:i.depth},a=new li(r),n=i.count;for(let s=0;s<n;s++)this.textures[s]=a.clone(),this.textures[s].isRenderTargetTexture=!0,this.textures[s].renderTarget=this;this._setTextureOptions(i),this.depthBuffer=i.depthBuffer,this.stencilBuffer=i.stencilBuffer,this.resolveColorBuffer=i.resolveColorBuffer,this.resolveDepthBuffer=i.resolveDepthBuffer,this.resolveStencilBuffer=i.resolveStencilBuffer,this.storeMultisampledColorBuffer=i.storeMultisampledColorBuffer,this.storeMultisampledDepthBuffer=i.storeMultisampledDepthBuffer,this.storeMultisampledStencilBuffer=i.storeMultisampledStencilBuffer,this._depthTexture=null,this.depthTexture=i.depthTexture,this.samples=i.samples,this.multiview=i.multiview,this.useArrayDepthTexture=i.useArrayDepthTexture}_setTextureOptions(e={}){let t={minFilter:Ht,generateMipmaps:!1,flipY:!1,internalFormat:null};e.mapping!==void 0&&(t.mapping=e.mapping),e.wrapS!==void 0&&(t.wrapS=e.wrapS),e.wrapT!==void 0&&(t.wrapT=e.wrapT),e.wrapR!==void 0&&(t.wrapR=e.wrapR),e.magFilter!==void 0&&(t.magFilter=e.magFilter),e.minFilter!==void 0&&(t.minFilter=e.minFilter),e.format!==void 0&&(t.format=e.format),e.type!==void 0&&(t.type=e.type),e.anisotropy!==void 0&&(t.anisotropy=e.anisotropy),e.colorSpace!==void 0&&(t.colorSpace=e.colorSpace),e.flipY!==void 0&&(t.flipY=e.flipY),e.generateMipmaps!==void 0&&(t.generateMipmaps=e.generateMipmaps),e.internalFormat!==void 0&&(t.internalFormat=e.internalFormat);for(let i=0;i<this.textures.length;i++)this.textures[i].setValues(t)}get texture(){return this.textures[0]}set texture(e){this.textures[0]=e}set depthTexture(e){this._depthTexture!==null&&this._depthTexture.renderTarget===this&&(this._depthTexture.renderTarget=null),e!==null&&e.renderTarget===null&&(e.renderTarget=this),this._depthTexture=e}get depthTexture(){return this._depthTexture}setSize(e,t,i=1){if(this.width!==e||this.height!==t||this.depth!==i){this.width=e,this.height=t,this.depth=i;for(let r=0,a=this.textures.length;r<a;r++)this.textures[r].image.width=e,this.textures[r].image.height=t,this.textures[r].image.depth=i,this.textures[r].isData3DTexture!==!0&&(this.textures[r].isArrayTexture=this.textures[r].image.depth>1);this.dispose()}this.viewport.set(0,0,e,t),this.scissor.set(0,0,e,t)}clone(){return new this.constructor().copy(this)}copy(e){this.width=e.width,this.height=e.height,this.depth=e.depth,this.scissor.copy(e.scissor),this.scissorTest=e.scissorTest,this.viewport.copy(e.viewport),this.textures.length=0;for(let t=0,i=e.textures.length;t<i;t++){this.textures[t]=e.textures[t].clone(),this.textures[t].isRenderTargetTexture=!0,this.textures[t].renderTarget=this;let r=Object.assign({},e.textures[t].image);this.textures[t].source=new Mo(r)}if(this.depthBuffer=e.depthBuffer,this.stencilBuffer=e.stencilBuffer,this.resolveColorBuffer=e.resolveColorBuffer,this.resolveDepthBuffer=e.resolveDepthBuffer,this.resolveStencilBuffer=e.resolveStencilBuffer,this.storeMultisampledColorBuffer=e.storeMultisampledColorBuffer,this.storeMultisampledDepthBuffer=e.storeMultisampledDepthBuffer,this.storeMultisampledStencilBuffer=e.storeMultisampledStencilBuffer,e.depthTexture!==null)if(e.depthTexture.renderTarget===e){let t=e.depthTexture.clone();t.renderTarget=null,this.depthTexture=t}else this.depthTexture=e.depthTexture;return this.samples=e.samples,this.multiview=e.multiview,this.useArrayDepthTexture=e.useArrayDepthTexture,this}dispose(){this.dispatchEvent({type:"dispose"})}},vi=class extends Vc{constructor(e=1,t=1,i={}){super(e,t,i),this.isWebGLRenderTarget=!0}},oh=class extends li{constructor(e=null,t=1,i=1,r=1){super(null),this.isDataArrayTexture=!0,this.image={data:e,width:t,height:i,depth:r},this.magFilter=Ft,this.minFilter=Ft,this.wrapR=Hi,this.generateMipmaps=!1,this.flipY=!1,this.unpackAlignment=1,this.layerUpdates=new Set}copy(e){return super.copy(e),this.wrapR=e.wrapR,this}addLayerUpdate(e){this.layerUpdates.add(e)}clearLayerUpdates(){this.layerUpdates.clear()}},kc=class extends li{constructor(e=null,t=1,i=1,r=1){super(null),this.isData3DTexture=!0,this.image={data:e,width:t,height:i,depth:r},this.magFilter=Ft,this.minFilter=Ft,this.wrapR=Hi,this.generateMipmaps=!1,this.flipY=!1,this.unpackAlignment=1}copy(e){return super.copy(e),this.wrapR=e.wrapR,this}},lh=class hh{constructor(t,i,r,a,n,s,o,l,h,u,p,c,f,_,M,A){this.elements=[1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1],t!==void 0&&this.set(t,i,r,a,n,s,o,l,h,u,p,c,f,_,M,A)}set(t,i,r,a,n,s,o,l,h,u,p,c,f,_,M,A){let d=this.elements;return d[0]=t,d[4]=i,d[8]=r,d[12]=a,d[1]=n,d[5]=s,d[9]=o,d[13]=l,d[2]=h,d[6]=u,d[10]=p,d[14]=c,d[3]=f,d[7]=_,d[11]=M,d[15]=A,this}identity(){return this.set(1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1),this}clone(){return new hh().fromArray(this.elements)}copy(t){let i=this.elements,r=t.elements;return i[0]=r[0],i[1]=r[1],i[2]=r[2],i[3]=r[3],i[4]=r[4],i[5]=r[5],i[6]=r[6],i[7]=r[7],i[8]=r[8],i[9]=r[9],i[10]=r[10],i[11]=r[11],i[12]=r[12],i[13]=r[13],i[14]=r[14],i[15]=r[15],this}copyPosition(t){let i=this.elements,r=t.elements;return i[12]=r[12],i[13]=r[13],i[14]=r[14],this}setFromMatrix3(t){let i=t.elements;return this.set(i[0],i[3],i[6],0,i[1],i[4],i[7],0,i[2],i[5],i[8],0,0,0,0,1),this}extractBasis(t,i,r){return this.determinantAffine()===0?(t.set(1,0,0),i.set(0,1,0),r.set(0,0,1),this):(t.setFromMatrixColumn(this,0),i.setFromMatrixColumn(this,1),r.setFromMatrixColumn(this,2),this)}makeBasis(t,i,r){return this.set(t.x,i.x,r.x,0,t.y,i.y,r.y,0,t.z,i.z,r.z,0,0,0,0,1),this}extractRotation(t){if(t.determinantAffine()===0)return this.identity();let i=this.elements,r=t.elements,a=1/vr.setFromMatrixColumn(t,0).length(),n=1/vr.setFromMatrixColumn(t,1).length(),s=1/vr.setFromMatrixColumn(t,2).length();return i[0]=r[0]*a,i[1]=r[1]*a,i[2]=r[2]*a,i[3]=0,i[4]=r[4]*n,i[5]=r[5]*n,i[6]=r[6]*n,i[7]=0,i[8]=r[8]*s,i[9]=r[9]*s,i[10]=r[10]*s,i[11]=0,i[12]=0,i[13]=0,i[14]=0,i[15]=1,this}makeRotationFromEuler(t){let i=this.elements,r=t.x,a=t.y,n=t.z,s=Math.cos(r),o=Math.sin(r),l=Math.cos(a),h=Math.sin(a),u=Math.cos(n),p=Math.sin(n);if(t.order==="XYZ"){let c=s*u,f=s*p,_=o*u,M=o*p;i[0]=l*u,i[4]=-l*p,i[8]=h,i[1]=f+_*h,i[5]=c-M*h,i[9]=-o*l,i[2]=M-c*h,i[6]=_+f*h,i[10]=s*l}else if(t.order==="YXZ"){let c=l*u,f=l*p,_=h*u,M=h*p;i[0]=c+M*o,i[4]=_*o-f,i[8]=s*h,i[1]=s*p,i[5]=s*u,i[9]=-o,i[2]=f*o-_,i[6]=M+c*o,i[10]=s*l}else if(t.order==="ZXY"){let c=l*u,f=l*p,_=h*u,M=h*p;i[0]=c-M*o,i[4]=-s*p,i[8]=_+f*o,i[1]=f+_*o,i[5]=s*u,i[9]=M-c*o,i[2]=-s*h,i[6]=o,i[10]=s*l}else if(t.order==="ZYX"){let c=s*u,f=s*p,_=o*u,M=o*p;i[0]=l*u,i[4]=_*h-f,i[8]=c*h+M,i[1]=l*p,i[5]=M*h+c,i[9]=f*h-_,i[2]=-h,i[6]=o*l,i[10]=s*l}else if(t.order==="YZX"){let c=s*l,f=s*h,_=o*l,M=o*h;i[0]=l*u,i[4]=M-c*p,i[8]=_*p+f,i[1]=p,i[5]=s*u,i[9]=-o*u,i[2]=-h*u,i[6]=f*p+_,i[10]=c-M*p}else if(t.order==="XZY"){let c=s*l,f=s*h,_=o*l,M=o*h;i[0]=l*u,i[4]=-p,i[8]=h*u,i[1]=c*p+M,i[5]=s*u,i[9]=f*p-_,i[2]=_*p-f,i[6]=o*u,i[10]=M*p+c}return i[3]=0,i[7]=0,i[11]=0,i[12]=0,i[13]=0,i[14]=0,i[15]=1,this}makeRotationFromQuaternion(t){return this.compose(Wc,t,Qc)}lookAt(t,i,r){let a=this.elements;return $t.subVectors(t,i),$t.lengthSq()===0&&($t.z=1),$t.normalize(),Qi.crossVectors(r,$t),Qi.lengthSq()===0&&(Math.abs(r.z)===1?$t.x+=1e-4:$t.z+=1e-4,$t.normalize(),Qi.crossVectors(r,$t)),Qi.normalize(),La.crossVectors($t,Qi),a[0]=Qi.x,a[4]=La.x,a[8]=$t.x,a[1]=Qi.y,a[5]=La.y,a[9]=$t.y,a[2]=Qi.z,a[6]=La.z,a[10]=$t.z,this}multiply(t){return this.multiplyMatrices(this,t)}premultiply(t){return this.multiplyMatrices(t,this)}multiplyMatrices(t,i){let r=t.elements,a=i.elements,n=this.elements,s=r[0],o=r[4],l=r[8],h=r[12],u=r[1],p=r[5],c=r[9],f=r[13],_=r[2],M=r[6],A=r[10],d=r[14],T=r[3],w=r[7],x=r[11],E=r[15],b=a[0],C=a[4],m=a[8],S=a[12],z=a[1],L=a[5],I=a[9],Q=a[13],D=a[2],O=a[6],Z=a[10],k=a[14],de=a[3],X=a[7],q=a[11],re=a[15];return n[0]=s*b+o*z+l*D+h*de,n[4]=s*C+o*L+l*O+h*X,n[8]=s*m+o*I+l*Z+h*q,n[12]=s*S+o*Q+l*k+h*re,n[1]=u*b+p*z+c*D+f*de,n[5]=u*C+p*L+c*O+f*X,n[9]=u*m+p*I+c*Z+f*q,n[13]=u*S+p*Q+c*k+f*re,n[2]=_*b+M*z+A*D+d*de,n[6]=_*C+M*L+A*O+d*X,n[10]=_*m+M*I+A*Z+d*q,n[14]=_*S+M*Q+A*k+d*re,n[3]=T*b+w*z+x*D+E*de,n[7]=T*C+w*L+x*O+E*X,n[11]=T*m+w*I+x*Z+E*q,n[15]=T*S+w*Q+x*k+E*re,this}multiplyScalar(t){let i=this.elements;return i[0]*=t,i[4]*=t,i[8]*=t,i[12]*=t,i[1]*=t,i[5]*=t,i[9]*=t,i[13]*=t,i[2]*=t,i[6]*=t,i[10]*=t,i[14]*=t,i[3]*=t,i[7]*=t,i[11]*=t,i[15]*=t,this}determinant(){let t=this.elements,i=t[0],r=t[4],a=t[8],n=t[12],s=t[1],o=t[5],l=t[9],h=t[13],u=t[2],p=t[6],c=t[10],f=t[14],_=t[3],M=t[7],A=t[11],d=t[15],T=l*f-h*c,w=o*f-h*p,x=o*c-l*p,E=s*f-h*u,b=s*c-l*u,C=s*p-o*u;return i*(M*T-A*w+d*x)-r*(_*T-A*E+d*b)+a*(_*w-M*E+d*C)-n*(_*x-M*b+A*C)}determinantAffine(){let t=this.elements,i=t[0],r=t[4],a=t[8],n=t[1],s=t[5],o=t[9],l=t[2],h=t[6],u=t[10];return i*(s*u-o*h)-r*(n*u-o*l)+a*(n*h-s*l)}transpose(){let t=this.elements,i;return i=t[1],t[1]=t[4],t[4]=i,i=t[2],t[2]=t[8],t[8]=i,i=t[6],t[6]=t[9],t[9]=i,i=t[3],t[3]=t[12],t[12]=i,i=t[7],t[7]=t[13],t[13]=i,i=t[11],t[11]=t[14],t[14]=i,this}setPosition(t,i,r){let a=this.elements;return t.isVector3?(a[12]=t.x,a[13]=t.y,a[14]=t.z):(a[12]=t,a[13]=i,a[14]=r),this}invert(){let t=this.elements,i=t[0],r=t[1],a=t[2],n=t[3],s=t[4],o=t[5],l=t[6],h=t[7],u=t[8],p=t[9],c=t[10],f=t[11],_=t[12],M=t[13],A=t[14],d=t[15],T=i*o-r*s,w=i*l-a*s,x=i*h-n*s,E=r*l-a*o,b=r*h-n*o,C=a*h-n*l,m=u*M-p*_,S=u*A-c*_,z=u*d-f*_,L=p*A-c*M,I=p*d-f*M,Q=c*d-f*A,D=T*Q-w*I+x*L+E*z-b*S+C*m;if(D===0)return this.set(0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0);let O=1/D;return t[0]=(o*Q-l*I+h*L)*O,t[1]=(a*I-r*Q-n*L)*O,t[2]=(M*C-A*b+d*E)*O,t[3]=(c*b-p*C-f*E)*O,t[4]=(l*z-s*Q-h*S)*O,t[5]=(i*Q-a*z+n*S)*O,t[6]=(A*x-_*C-d*w)*O,t[7]=(u*C-c*x+f*w)*O,t[8]=(s*I-o*z+h*m)*O,t[9]=(r*z-i*I-n*m)*O,t[10]=(_*b-M*x+d*T)*O,t[11]=(p*x-u*b-f*T)*O,t[12]=(o*S-s*L-l*m)*O,t[13]=(i*L-r*S+a*m)*O,t[14]=(M*w-_*E-A*T)*O,t[15]=(u*E-p*w+c*T)*O,this}scale(t){let i=this.elements,r=t.x,a=t.y,n=t.z;return i[0]*=r,i[4]*=a,i[8]*=n,i[1]*=r,i[5]*=a,i[9]*=n,i[2]*=r,i[6]*=a,i[10]*=n,i[3]*=r,i[7]*=a,i[11]*=n,this}getMaxScaleOnAxis(){let t=this.elements,i=t[0]*t[0]+t[1]*t[1]+t[2]*t[2],r=t[4]*t[4]+t[5]*t[5]+t[6]*t[6],a=t[8]*t[8]+t[9]*t[9]+t[10]*t[10];return Math.sqrt(Math.max(i,r,a))}makeTranslation(t,i,r){return t.isVector3?this.set(1,0,0,t.x,0,1,0,t.y,0,0,1,t.z,0,0,0,1):this.set(1,0,0,t,0,1,0,i,0,0,1,r,0,0,0,1),this}makeRotationX(t){let i=Math.cos(t),r=Math.sin(t);return this.set(1,0,0,0,0,i,-r,0,0,r,i,0,0,0,0,1),this}makeRotationY(t){let i=Math.cos(t),r=Math.sin(t);return this.set(i,0,r,0,0,1,0,0,-r,0,i,0,0,0,0,1),this}makeRotationZ(t){let i=Math.cos(t),r=Math.sin(t);return this.set(i,-r,0,0,r,i,0,0,0,0,1,0,0,0,0,1),this}makeRotationAxis(t,i){let r=Math.cos(i),a=Math.sin(i),n=1-r,s=t.x,o=t.y,l=t.z,h=n*s,u=n*o;return this.set(h*s+r,h*o-a*l,h*l+a*o,0,h*o+a*l,u*o+r,u*l-a*s,0,h*l-a*o,u*l+a*s,n*l*l+r,0,0,0,0,1),this}makeScale(t,i,r){return this.set(t,0,0,0,0,i,0,0,0,0,r,0,0,0,0,1),this}makeShear(t,i,r,a,n,s){return this.set(1,r,n,0,t,1,s,0,i,a,1,0,0,0,0,1),this}compose(t,i,r){let a=this.elements,n=i._x,s=i._y,o=i._z,l=i._w,h=n+n,u=s+s,p=o+o,c=n*h,f=n*u,_=n*p,M=s*u,A=s*p,d=o*p,T=l*h,w=l*u,x=l*p,E=r.x,b=r.y,C=r.z;return a[0]=(1-(M+d))*E,a[1]=(f+x)*E,a[2]=(_-w)*E,a[3]=0,a[4]=(f-x)*b,a[5]=(1-(c+d))*b,a[6]=(A+T)*b,a[7]=0,a[8]=(_+w)*C,a[9]=(A-T)*C,a[10]=(1-(c+M))*C,a[11]=0,a[12]=t.x,a[13]=t.y,a[14]=t.z,a[15]=1,this}decompose(t,i,r){let a=this.elements;t.x=a[12],t.y=a[13],t.z=a[14];let n=this.determinantAffine();if(n===0)return r.set(1,1,1),i.identity(),this;let s=vr.set(a[0],a[1],a[2]).length(),o=vr.set(a[4],a[5],a[6]).length(),l=vr.set(a[8],a[9],a[10]).length();n<0&&(s=-s),ui.copy(this);let h=1/s,u=1/o,p=1/l;return ui.elements[0]*=h,ui.elements[1]*=h,ui.elements[2]*=h,ui.elements[4]*=u,ui.elements[5]*=u,ui.elements[6]*=u,ui.elements[8]*=p,ui.elements[9]*=p,ui.elements[10]*=p,i.setFromRotationMatrix(ui),r.x=s,r.y=o,r.z=l,this}makePerspective(t,i,r,a,n,s,o=Ti,l=!1){let h=this.elements,u=2*n/(i-t),p=2*n/(r-a),c=(i+t)/(i-t),f=(r+a)/(r-a),_,M;if(l)_=n/(s-n),M=s*n/(s-n);else if(o===Ti)_=-(s+n)/(s-n),M=-2*s*n/(s-n);else if(o===ga)_=-s/(s-n),M=-s*n/(s-n);else throw new Error("THREE.Matrix4.makePerspective(): Invalid coordinate system: "+o);return h[0]=u,h[4]=0,h[8]=c,h[12]=0,h[1]=0,h[5]=p,h[9]=f,h[13]=0,h[2]=0,h[6]=0,h[10]=_,h[14]=M,h[3]=0,h[7]=0,h[11]=-1,h[15]=0,this}makeOrthographic(t,i,r,a,n,s,o=Ti,l=!1){let h=this.elements,u=2/(i-t),p=2/(r-a),c=-(i+t)/(i-t),f=-(r+a)/(r-a),_,M;if(l)_=1/(s-n),M=s/(s-n);else if(o===Ti)_=-2/(s-n),M=-(s+n)/(s-n);else if(o===ga)_=-1/(s-n),M=-n/(s-n);else throw new Error("THREE.Matrix4.makeOrthographic(): Invalid coordinate system: "+o);return h[0]=u,h[4]=0,h[8]=0,h[12]=c,h[1]=0,h[5]=p,h[9]=0,h[13]=f,h[2]=0,h[6]=0,h[10]=_,h[14]=M,h[3]=0,h[7]=0,h[11]=0,h[15]=1,this}equals(t){let i=this.elements,r=t.elements;for(let a=0;a<16;a++)if(i[a]!==r[a])return!1;return!0}fromArray(t,i=0){for(let r=0;r<16;r++)this.elements[r]=t[r+i];return this}toArray(t=[],i=0){let r=this.elements;return t[i]=r[0],t[i+1]=r[1],t[i+2]=r[2],t[i+3]=r[3],t[i+4]=r[4],t[i+5]=r[5],t[i+6]=r[6],t[i+7]=r[7],t[i+8]=r[8],t[i+9]=r[9],t[i+10]=r[10],t[i+11]=r[11],t[i+12]=r[12],t[i+13]=r[13],t[i+14]=r[14],t[i+15]=r[15],t}};lh.prototype.isMatrix4=!0;var xt=lh,vr=new F,ui=new xt,Wc=new F(0,0,0),Qc=new F(1,1,1),Qi=new F,La=new F,$t=new F,Vo=new xt,ko=new bi,Hr=class ch{constructor(t=0,i=0,r=0,a=ch.DEFAULT_ORDER){this.isEuler=!0,this._x=t,this._y=i,this._z=r,this._order=a}get x(){return this._x}set x(t){this._x=t,this._onChangeCallback()}get y(){return this._y}set y(t){this._y=t,this._onChangeCallback()}get z(){return this._z}set z(t){this._z=t,this._onChangeCallback()}get order(){return this._order}set order(t){this._order=t,this._onChangeCallback()}set(t,i,r,a=this._order){return this._x=t,this._y=i,this._z=r,this._order=a,this._onChangeCallback(),this}clone(){return new this.constructor(this._x,this._y,this._z,this._order)}copy(t){return this._x=t._x,this._y=t._y,this._z=t._z,this._order=t._order,this._onChangeCallback(),this}setFromRotationMatrix(t,i=this._order,r=!0){let a=t.elements,n=a[0],s=a[4],o=a[8],l=a[1],h=a[5],u=a[9],p=a[2],c=a[6],f=a[10];switch(i){case"XYZ":this._y=Math.asin(nt(o,-1,1)),Math.abs(o)<.9999999?(this._x=Math.atan2(-u,f),this._z=Math.atan2(-s,n)):(this._x=Math.atan2(c,h),this._z=0);break;case"YXZ":this._x=Math.asin(-nt(u,-1,1)),Math.abs(u)<.9999999?(this._y=Math.atan2(o,f),this._z=Math.atan2(l,h)):(this._y=Math.atan2(-p,n),this._z=0);break;case"ZXY":this._x=Math.asin(nt(c,-1,1)),Math.abs(c)<.9999999?(this._y=Math.atan2(-p,f),this._z=Math.atan2(-s,h)):(this._y=0,this._z=Math.atan2(l,n));break;case"ZYX":this._y=Math.asin(-nt(p,-1,1)),Math.abs(p)<.9999999?(this._x=Math.atan2(c,f),this._z=Math.atan2(l,n)):(this._x=0,this._z=Math.atan2(-s,h));break;case"YZX":this._z=Math.asin(nt(l,-1,1)),Math.abs(l)<.9999999?(this._x=Math.atan2(-u,h),this._y=Math.atan2(-p,n)):(this._x=0,this._y=Math.atan2(o,f));break;case"XZY":this._z=Math.asin(-nt(s,-1,1)),Math.abs(s)<.9999999?(this._x=Math.atan2(c,h),this._y=Math.atan2(o,n)):(this._x=Math.atan2(-u,f),this._y=0);break;default:Qe("Euler: .setFromRotationMatrix() encountered an unknown order: "+i)}return this._order=i,r===!0&&this._onChangeCallback(),this}setFromQuaternion(t,i,r){return Vo.makeRotationFromQuaternion(t),this.setFromRotationMatrix(Vo,i,r)}setFromVector3(t,i=this._order){return this.set(t.x,t.y,t.z,i)}reorder(t){return ko.setFromEuler(this),this.setFromQuaternion(ko,t)}equals(t){return t._x===this._x&&t._y===this._y&&t._z===this._z&&t._order===this._order}fromArray(t){return this._x=t[0],this._y=t[1],this._z=t[2],t[3]!==void 0&&(this._order=t[3]),this._onChangeCallback(),this}toArray(t=[],i=0){return t[i]=this._x,t[i+1]=this._y,t[i+2]=this._z,t[i+3]=this._order,t}_onChange(t){return this._onChangeCallback=t,this}_onChangeCallback(){}*[Symbol.iterator](){yield this._x,yield this._y,yield this._z,yield this._order}};Hr.DEFAULT_ORDER="XYZ";var uh=class{constructor(){this.mask=1}set(e){this.mask=(1<<e|0)>>>0}enable(e){this.mask|=1<<e|0}enableAll(){this.mask=-1}toggle(e){this.mask^=1<<e|0}disable(e){this.mask&=~(1<<e|0)}disableAll(){this.mask=0}test(e){return(this.mask&e.mask)!==0}isEnabled(e){return(this.mask&(1<<e|0))!==0}},Xc=0,Wo=new F,_r=new bi,Ni=new xt,Ia=new F,Yr=new F,jc=new F,Yc=new bi,Qo=new F(1,0,0),Xo=new F(0,1,0),jo=new F(0,0,1),Yo={type:"added"},qc={type:"removed"},Mr={type:"childadded",child:null},Hn={type:"childremoved",child:null},oi=class fn extends pr{constructor(){super(),this.isObject3D=!0,Object.defineProperty(this,"id",{value:Xc++}),this.uuid=kr(),this.name="",this.type="Object3D",this.parent=null,this.children=[],this.up=fn.DEFAULT_UP.clone();let t=new F,i=new Hr,r=new bi,a=new F(1,1,1);function n(){r.setFromEuler(i,!1)}function s(){i.setFromQuaternion(r,void 0,!1)}i._onChange(n),r._onChange(s),Object.defineProperties(this,{position:{configurable:!0,enumerable:!0,value:t},rotation:{configurable:!0,enumerable:!0,value:i},quaternion:{configurable:!0,enumerable:!0,value:r},scale:{configurable:!0,enumerable:!0,value:a},modelViewMatrix:{value:new xt},normalMatrix:{value:new et}}),this.matrix=new xt,this.matrixWorld=new xt,this.matrixAutoUpdate=fn.DEFAULT_MATRIX_AUTO_UPDATE,this.matrixWorldAutoUpdate=fn.DEFAULT_MATRIX_WORLD_AUTO_UPDATE,this.matrixWorldNeedsUpdate=!1,this.layers=new uh,this.visible=!0,this.castShadow=!1,this.receiveShadow=!1,this.frustumCulled=!0,this.renderOrder=0,this.animations=[],this.customDepthMaterial=void 0,this.customDistanceMaterial=void 0,this.static=!1,this.userData={},this.pivot=null}onBeforeShadow(){}onAfterShadow(){}onBeforeRender(){}onAfterRender(){}applyMatrix4(t){this.matrixAutoUpdate&&this.updateMatrix(),this.matrix.premultiply(t),this.matrix.decompose(this.position,this.quaternion,this.scale)}applyQuaternion(t){return this.quaternion.premultiply(t),this}setRotationFromAxisAngle(t,i){this.quaternion.setFromAxisAngle(t,i)}setRotationFromEuler(t){this.quaternion.setFromEuler(t,!0)}setRotationFromMatrix(t){this.quaternion.setFromRotationMatrix(t)}setRotationFromQuaternion(t){this.quaternion.copy(t)}rotateOnAxis(t,i){return _r.setFromAxisAngle(t,i),this.quaternion.multiply(_r),this}rotateOnWorldAxis(t,i){return _r.setFromAxisAngle(t,i),this.quaternion.premultiply(_r),this}rotateX(t){return this.rotateOnAxis(Qo,t)}rotateY(t){return this.rotateOnAxis(Xo,t)}rotateZ(t){return this.rotateOnAxis(jo,t)}translateOnAxis(t,i){return Wo.copy(t).applyQuaternion(this.quaternion),this.position.add(Wo.multiplyScalar(i)),this}translateX(t){return this.translateOnAxis(Qo,t)}translateY(t){return this.translateOnAxis(Xo,t)}translateZ(t){return this.translateOnAxis(jo,t)}localToWorld(t){return this.updateWorldMatrix(!0,!1),t.applyMatrix4(this.matrixWorld)}worldToLocal(t){return this.updateWorldMatrix(!0,!1),t.applyMatrix4(Ni.copy(this.matrixWorld).invert())}lookAt(t,i,r){t.isVector3?Ia.copy(t):Ia.set(t,i,r);let a=this.parent;this.updateWorldMatrix(!0,!1),Yr.setFromMatrixPosition(this.matrixWorld),this.isCamera||this.isLight?Ni.lookAt(Yr,Ia,this.up):Ni.lookAt(Ia,Yr,this.up),this.quaternion.setFromRotationMatrix(Ni),a&&(Ni.extractRotation(a.matrixWorld),_r.setFromRotationMatrix(Ni),this.quaternion.premultiply(_r.invert()))}add(t){if(arguments.length>1){for(let i=0;i<arguments.length;i++)this.add(arguments[i]);return this}return t===this?(Xe("Object3D.add: object can't be added as a child of itself.",t),this):(t&&t.isObject3D?(t.removeFromParent(),t.parent=this,this.children.push(t),t.dispatchEvent(Yo),Mr.child=t,this.dispatchEvent(Mr),Mr.child=null):Xe("Object3D.add: object not an instance of THREE.Object3D.",t),this)}remove(t){if(arguments.length>1){for(let r=0;r<arguments.length;r++)this.remove(arguments[r]);return this}let i=this.children.indexOf(t);return i!==-1&&(t.parent=null,this.children.splice(i,1),t.dispatchEvent(qc),Hn.child=t,this.dispatchEvent(Hn),Hn.child=null),this}removeFromParent(){let t=this.parent;return t!==null&&t.remove(this),this}clear(){return this.remove(...this.children)}attach(t){return this.updateWorldMatrix(!0,!1),Ni.copy(this.matrixWorld).invert(),t.parent!==null&&(t.parent.updateWorldMatrix(!0,!1),Ni.multiply(t.parent.matrixWorld)),t.applyMatrix4(Ni),t.removeFromParent(),t.parent=this,this.children.push(t),t.updateWorldMatrix(!1,!0),t.dispatchEvent(Yo),Mr.child=t,this.dispatchEvent(Mr),Mr.child=null,this}getObjectById(t){return this.getObjectByProperty("id",t)}getObjectByName(t){return this.getObjectByProperty("name",t)}getObjectByProperty(t,i){if(this[t]===i)return this;for(let r=0,a=this.children.length;r<a;r++){let n=this.children[r].getObjectByProperty(t,i);if(n!==void 0)return n}}getObjectsByProperty(t,i,r=[]){this[t]===i&&r.push(this);let a=this.children;for(let n=0,s=a.length;n<s;n++)a[n].getObjectsByProperty(t,i,r);return r}getWorldPosition(t){return this.updateWorldMatrix(!0,!1),t.setFromMatrixPosition(this.matrixWorld)}getWorldQuaternion(t){return this.updateWorldMatrix(!0,!1),this.matrixWorld.decompose(Yr,t,jc),t}getWorldScale(t){return this.updateWorldMatrix(!0,!1),this.matrixWorld.decompose(Yr,Yc,t),t}getWorldDirection(t){this.updateWorldMatrix(!0,!1);let i=this.matrixWorld.elements;return t.set(i[8],i[9],i[10]).normalize()}raycast(){}intersectsFrustum(){}traverse(t){t(this);let i=this.children;for(let r=0,a=i.length;r<a;r++)i[r].traverse(t)}traverseVisible(t){if(this.visible===!1)return;t(this);let i=this.children;for(let r=0,a=i.length;r<a;r++)i[r].traverseVisible(t)}traverseAncestors(t){let i=this.parent;i!==null&&(t(i),i.traverseAncestors(t))}updateMatrix(){this.matrix.compose(this.position,this.quaternion,this.scale);let t=this.pivot;if(t!==null){let i=t.x,r=t.y,a=t.z,n=this.matrix.elements;n[12]+=i-n[0]*i-n[4]*r-n[8]*a,n[13]+=r-n[1]*i-n[5]*r-n[9]*a,n[14]+=a-n[2]*i-n[6]*r-n[10]*a}this.matrixWorldNeedsUpdate=!0}updateMatrixWorld(t){this.matrixAutoUpdate&&this.updateMatrix(),(this.matrixWorldNeedsUpdate||t)&&(this.matrixWorldAutoUpdate===!0&&(this.parent===null?this.matrixWorld.copy(this.matrix):this.matrixWorld.multiplyMatrices(this.parent.matrixWorld,this.matrix)),this.matrixWorldNeedsUpdate=!1,t=!0);let i=this.children;for(let r=0,a=i.length;r<a;r++)i[r].updateMatrixWorld(t)}updateWorldMatrix(t,i,r=!1){let a=this.parent;if(t===!0&&a!==null&&a.updateWorldMatrix(!0,!1),this.matrixAutoUpdate&&this.updateMatrix(),(this.matrixWorldNeedsUpdate||r)&&(this.matrixWorldAutoUpdate===!0&&(this.parent===null?this.matrixWorld.copy(this.matrix):this.matrixWorld.multiplyMatrices(this.parent.matrixWorld,this.matrix)),this.matrixWorldNeedsUpdate=!1,r=!0),i===!0){let n=this.children;for(let s=0,o=n.length;s<o;s++)n[s].updateWorldMatrix(!1,!0,r)}}toJSON(t){let i=t===void 0||typeof t=="string",r={};i&&(t={geometries:{},materials:{},textures:{},images:{},shapes:{},skeletons:{},animations:{},nodes:{}},r.metadata={version:4.7,type:"Object",generator:"Object3D.toJSON"});let a={};a.uuid=this.uuid,a.type=this.type,a.name=this.name,a.castShadow=this.castShadow,a.receiveShadow=this.receiveShadow,a.visible=this.visible,a.frustumCulled=this.frustumCulled,a.renderOrder=this.renderOrder,a.static=this.static,a.matrixAutoUpdate=this.matrixAutoUpdate,Object.keys(this.userData).length>0&&(a.userData=this.userData),a.layers=this.layers.mask,a.matrix=this.matrix.toArray(),a.up=this.up.toArray(),this.pivot!==null&&(a.pivot=this.pivot.toArray()),this.morphTargetDictionary!==void 0&&(a.morphTargetDictionary=Object.assign({},this.morphTargetDictionary)),this.morphTargetInfluences!==void 0&&(a.morphTargetInfluences=this.morphTargetInfluences.slice()),this.isInstancedMesh&&(a.type="InstancedMesh",a.count=this.count,a.instanceMatrix=this.instanceMatrix.toJSON(),this.instanceColor!==null&&(a.instanceColor=this.instanceColor.toJSON())),this.isBatchedMesh&&(a.type="BatchedMesh",a.perObjectFrustumCulled=this.perObjectFrustumCulled,a.sortObjects=this.sortObjects,a.drawRanges=this._drawRanges,a.reservedRanges=this._reservedRanges,a.geometryInfo=this._geometryInfo.map(o=>({...o,boundingBox:o.boundingBox?o.boundingBox.toJSON():void 0,boundingSphere:o.boundingSphere?o.boundingSphere.toJSON():void 0})),a.instanceInfo=this._instanceInfo.map(o=>({...o})),a.availableInstanceIds=this._availableInstanceIds.slice(),a.availableGeometryIds=this._availableGeometryIds.slice(),a.nextIndexStart=this._nextIndexStart,a.nextVertexStart=this._nextVertexStart,a.geometryCount=this._geometryCount,a.maxInstanceCount=this._maxInstanceCount,a.maxVertexCount=this._maxVertexCount,a.maxIndexCount=this._maxIndexCount,a.geometryInitialized=this._geometryInitialized,a.matricesTexture=this._matricesTexture.toJSON(t),a.indirectTexture=this._indirectTexture.toJSON(t),this._colorsTexture!==null&&(a.colorsTexture=this._colorsTexture.toJSON(t)),this.boundingSphere!==null&&(a.boundingSphere=this.boundingSphere.toJSON()),this.boundingBox!==null&&(a.boundingBox=this.boundingBox.toJSON()));function n(o,l){return o[l.uuid]===void 0&&(o[l.uuid]=l.toJSON(t)),l.uuid}if(this.isScene)this.background&&(this.background.isColor?a.background=this.background.toJSON():this.background.isTexture&&(a.background=this.background.toJSON(t).uuid)),this.environment&&this.environment.isTexture&&this.environment.isRenderTargetTexture!==!0&&(a.environment=this.environment.toJSON(t).uuid);else if(this.isMesh||this.isLine||this.isPoints){a.geometry=n(t.geometries,this.geometry);let o=this.geometry.parameters;if(o!==void 0&&o.shapes!==void 0){let l=o.shapes;if(Array.isArray(l))for(let h=0,u=l.length;h<u;h++){let p=l[h];n(t.shapes,p)}else n(t.shapes,l)}}if(this.isSkinnedMesh&&(a.bindMode=this.bindMode,a.bindMatrix=this.bindMatrix.toArray(),this.skeleton!==void 0&&(n(t.skeletons,this.skeleton),a.skeleton=this.skeleton.uuid)),this.material!==void 0)if(Array.isArray(this.material)){let o=[];for(let l=0,h=this.material.length;l<h;l++)o.push(n(t.materials,this.material[l]));a.material=o}else a.material=n(t.materials,this.material);if(this.children.length>0){a.children=[];for(let o=0;o<this.children.length;o++)a.children.push(this.children[o].toJSON(t).object)}if(this.animations.length>0){a.animations=[];for(let o=0;o<this.animations.length;o++){let l=this.animations[o];a.animations.push(n(t.animations,l))}}if(i){let o=s(t.geometries),l=s(t.materials),h=s(t.textures),u=s(t.images),p=s(t.shapes),c=s(t.skeletons),f=s(t.animations),_=s(t.nodes);o.length>0&&(r.geometries=o),l.length>0&&(r.materials=l),h.length>0&&(r.textures=h),u.length>0&&(r.images=u),p.length>0&&(r.shapes=p),c.length>0&&(r.skeletons=c),f.length>0&&(r.animations=f),_.length>0&&(r.nodes=_)}return r.object=a,r;function s(o){let l=[];for(let h in o){let u=o[h];delete u.metadata,l.push(u)}return l}}clone(t){return new this.constructor().copy(this,t)}copy(t,i=!0){if(this.name=t.name,this.up.copy(t.up),this.position.copy(t.position),this.rotation.order=t.rotation.order,this.quaternion.copy(t.quaternion),this.scale.copy(t.scale),this.pivot=t.pivot!==null?t.pivot.clone():null,this.matrix.copy(t.matrix),this.matrixWorld.copy(t.matrixWorld),this.matrixAutoUpdate=t.matrixAutoUpdate,this.matrixWorldAutoUpdate=t.matrixWorldAutoUpdate,this.matrixWorldNeedsUpdate=t.matrixWorldNeedsUpdate,this.layers.mask=t.layers.mask,this.visible=t.visible,this.castShadow=t.castShadow,this.receiveShadow=t.receiveShadow,this.frustumCulled=t.frustumCulled,this.renderOrder=t.renderOrder,this.static=t.static,this.animations=t.animations.slice(),this.userData=JSON.parse(JSON.stringify(t.userData)),i===!0)for(let r=0;r<t.children.length;r++){let a=t.children[r];this.add(a.clone())}return this}dispose(){this.dispatchEvent({type:"dispose"})}};oi.DEFAULT_UP=new F(0,1,0);oi.DEFAULT_MATRIX_AUTO_UPDATE=!0;oi.DEFAULT_MATRIX_WORLD_AUTO_UPDATE=!0;var yi=class extends oi{constructor(){super(),this.isGroup=!0,this.type="Group"}},Jc={type:"move"},Gn=class{constructor(){this._targetRay=null,this._grip=null,this._hand=null}getHandSpace(){return this._hand===null&&(this._hand=new yi,this._hand.matrixAutoUpdate=!1,this._hand.visible=!1,this._hand.joints={},this._hand.inputState={pinching:!1}),this._hand}getTargetRaySpace(){return this._targetRay===null&&(this._targetRay=new yi,this._targetRay.matrixAutoUpdate=!1,this._targetRay.visible=!1,this._targetRay.hasLinearVelocity=!1,this._targetRay.linearVelocity=new F,this._targetRay.hasAngularVelocity=!1,this._targetRay.angularVelocity=new F),this._targetRay}getGripSpace(){return this._grip===null&&(this._grip=new yi,this._grip.matrixAutoUpdate=!1,this._grip.visible=!1,this._grip.hasLinearVelocity=!1,this._grip.linearVelocity=new F,this._grip.hasAngularVelocity=!1,this._grip.angularVelocity=new F,this._grip.eventsEnabled=!1),this._grip}dispatchEvent(e){return this._targetRay!==null&&this._targetRay.dispatchEvent(e),this._grip!==null&&this._grip.dispatchEvent(e),this._hand!==null&&this._hand.dispatchEvent(e),this}connect(e){if(e&&e.hand){let t=this._hand;if(t)for(let i of e.hand.values())this._getHandJoint(t,i)}return this.dispatchEvent({type:"connected",data:e}),this}disconnect(e){return this.dispatchEvent({type:"disconnected",data:e}),this._targetRay!==null&&(this._targetRay.visible=!1),this._grip!==null&&(this._grip.visible=!1),this._hand!==null&&(this._hand.visible=!1),this}update(e,t,i){let r=null,a=null,n=null,s=this._targetRay,o=this._grip,l=this._hand;if(e&&t.session.visibilityState!=="visible-blurred"){if(l&&e.hand){n=!0;for(let _ of e.hand.values()){let M=t.getJointPose(_,i),A=this._getHandJoint(l,_);M!==null&&(A.matrix.fromArray(M.transform.matrix),A.matrix.decompose(A.position,A.rotation,A.scale),A.matrixWorldNeedsUpdate=!0,A.jointRadius=M.radius),A.visible=M!==null}let h=l.joints["index-finger-tip"],u=l.joints["thumb-tip"],p=h.position.distanceTo(u.position),c=.02,f=.005;l.inputState.pinching&&p>c+f?(l.inputState.pinching=!1,this.dispatchEvent({type:"pinchend",handedness:e.handedness,target:this})):!l.inputState.pinching&&p<=c-f&&(l.inputState.pinching=!0,this.dispatchEvent({type:"pinchstart",handedness:e.handedness,target:this}))}else o!==null&&e.gripSpace&&(a=t.getPose(e.gripSpace,i),a!==null&&(o.matrix.fromArray(a.transform.matrix),o.matrix.decompose(o.position,o.rotation,o.scale),o.matrixWorldNeedsUpdate=!0,a.linearVelocity?(o.hasLinearVelocity=!0,o.linearVelocity.copy(a.linearVelocity)):o.hasLinearVelocity=!1,a.angularVelocity?(o.hasAngularVelocity=!0,o.angularVelocity.copy(a.angularVelocity)):o.hasAngularVelocity=!1,o.eventsEnabled&&o.dispatchEvent({type:"gripUpdated",data:e,target:this})));s!==null&&(r=t.getPose(e.targetRaySpace,i),r===null&&a!==null&&(r=a),r!==null&&(s.matrix.fromArray(r.transform.matrix),s.matrix.decompose(s.position,s.rotation,s.scale),s.matrixWorldNeedsUpdate=!0,r.linearVelocity?(s.hasLinearVelocity=!0,s.linearVelocity.copy(r.linearVelocity)):s.hasLinearVelocity=!1,r.angularVelocity?(s.hasAngularVelocity=!0,s.angularVelocity.copy(r.angularVelocity)):s.hasAngularVelocity=!1,this.dispatchEvent(Jc)))}return s!==null&&(s.visible=r!==null),o!==null&&(o.visible=a!==null),l!==null&&(l.visible=n!==null),this}_getHandJoint(e,t){if(e.joints[t.jointName]===void 0){let i=new yi;i.matrixAutoUpdate=!1,i.visible=!1,e.joints[t.jointName]=i,e.add(i)}return e.joints[t.jointName]}},dh={aliceblue:15792383,antiquewhite:16444375,aqua:65535,aquamarine:8388564,azure:15794175,beige:16119260,bisque:16770244,black:0,blanchedalmond:16772045,blue:255,blueviolet:9055202,brown:10824234,burlywood:14596231,cadetblue:6266528,chartreuse:8388352,chocolate:13789470,coral:16744272,cornflowerblue:6591981,cornsilk:16775388,crimson:14423100,cyan:65535,darkblue:139,darkcyan:35723,darkgoldenrod:12092939,darkgray:11119017,darkgreen:25600,darkgrey:11119017,darkkhaki:12433259,darkmagenta:9109643,darkolivegreen:5597999,darkorange:16747520,darkorchid:10040012,darkred:9109504,darksalmon:15308410,darkseagreen:9419919,darkslateblue:4734347,darkslategray:3100495,darkslategrey:3100495,darkturquoise:52945,darkviolet:9699539,deeppink:16716947,deepskyblue:49151,dimgray:6908265,dimgrey:6908265,dodgerblue:2003199,firebrick:11674146,floralwhite:16775920,forestgreen:2263842,fuchsia:16711935,gainsboro:14474460,ghostwhite:16316671,gold:16766720,goldenrod:14329120,gray:8421504,green:32768,greenyellow:11403055,grey:8421504,honeydew:15794160,hotpink:16738740,indianred:13458524,indigo:4915330,ivory:16777200,khaki:15787660,lavender:15132410,lavenderblush:16773365,lawngreen:8190976,lemonchiffon:16775885,lightblue:11393254,lightcoral:15761536,lightcyan:14745599,lightgoldenrodyellow:16448210,lightgray:13882323,lightgreen:9498256,lightgrey:13882323,lightpink:16758465,lightsalmon:16752762,lightseagreen:2142890,lightskyblue:8900346,lightslategray:7833753,lightslategrey:7833753,lightsteelblue:11584734,lightyellow:16777184,lime:65280,limegreen:3329330,linen:16445670,magenta:16711935,maroon:8388608,mediumaquamarine:6737322,mediumblue:205,mediumorchid:12211667,mediumpurple:9662683,mediumseagreen:3978097,mediumslateblue:8087790,mediumspringgreen:64154,mediumturquoise:4772300,mediumvioletred:13047173,midnightblue:1644912,mintcream:16121850,mistyrose:16770273,moccasin:16770229,navajowhite:16768685,navy:128,oldlace:16643558,olive:8421376,olivedrab:7048739,orange:16753920,orangered:16729344,orchid:14315734,palegoldenrod:15657130,palegreen:10025880,paleturquoise:11529966,palevioletred:14381203,papayawhip:16773077,peachpuff:16767673,peru:13468991,pink:16761035,plum:14524637,powderblue:11591910,purple:8388736,rebeccapurple:6697881,red:16711680,rosybrown:12357519,royalblue:4286945,saddlebrown:9127187,salmon:16416882,sandybrown:16032864,seagreen:3050327,seashell:16774638,sienna:10506797,silver:12632256,skyblue:8900331,slateblue:6970061,slategray:7372944,slategrey:7372944,snow:16775930,springgreen:65407,steelblue:4620980,tan:13808780,teal:32896,thistle:14204888,tomato:16737095,turquoise:4251856,violet:15631086,wheat:16113331,white:16777215,whitesmoke:16119285,yellow:16776960,yellowgreen:10145074},Xi={h:0,s:0,l:0},Na={h:0,s:0,l:0};function Vn(e,t,i){return i<0&&(i+=1),i>1&&(i-=1),i<1/6?e+(t-e)*6*i:i<1/2?t:i<2/3?e+(t-e)*6*(2/3-i):e}var Ke=class{constructor(e,t,i){return this.isColor=!0,this.r=1,this.g=1,this.b=1,this.set(e,t,i)}set(e,t,i){if(t===void 0&&i===void 0){let r=e;r&&r.isColor?this.copy(r):typeof r=="number"?this.setHex(r):typeof r=="string"&&this.setStyle(r)}else this.setRGB(e,t,i);return this}setScalar(e){return this.r=e,this.g=e,this.b=e,this}setHex(e,t=ti){return e=Math.floor(e),this.r=(e>>16&255)/255,this.g=(e>>8&255)/255,this.b=(e&255)/255,dt.colorSpaceToWorking(this,t),this}setRGB(e,t,i,r=dt.workingColorSpace){return this.r=e,this.g=t,this.b=i,dt.colorSpaceToWorking(this,r),this}setHSL(e,t,i,r=dt.workingColorSpace){if(e=Fc(e,1),t=nt(t,0,1),i=nt(i,0,1),t===0)this.r=this.g=this.b=i;else{let a=i<=.5?i*(1+t):i+t-i*t,n=2*i-a;this.r=Vn(n,a,e+1/3),this.g=Vn(n,a,e),this.b=Vn(n,a,e-1/3)}return dt.colorSpaceToWorking(this,r),this}setStyle(e,t=ti){function i(a){a!==void 0&&parseFloat(a)<1&&Qe("Color: Alpha component of "+e+" will be ignored.")}let r;if(r=/^(\w+)\(([^\)]*)\)/.exec(e)){let a,n=r[1],s=r[2];switch(n){case"rgb":case"rgba":if(a=/^\s*(\d+)\s*,\s*(\d+)\s*,\s*(\d+)\s*(?:,\s*(\d*\.?\d+)\s*)?$/.exec(s))return i(a[4]),this.setRGB(Math.min(255,parseInt(a[1],10))/255,Math.min(255,parseInt(a[2],10))/255,Math.min(255,parseInt(a[3],10))/255,t);if(a=/^\s*(\d+)\%\s*,\s*(\d+)\%\s*,\s*(\d+)\%\s*(?:,\s*(\d*\.?\d+)\s*)?$/.exec(s))return i(a[4]),this.setRGB(Math.min(100,parseInt(a[1],10))/100,Math.min(100,parseInt(a[2],10))/100,Math.min(100,parseInt(a[3],10))/100,t);break;case"hsl":case"hsla":if(a=/^\s*(\d*\.?\d+)\s*,\s*(\d*\.?\d+)\%\s*,\s*(\d*\.?\d+)\%\s*(?:,\s*(\d*\.?\d+)\s*)?$/.exec(s))return i(a[4]),this.setHSL(parseFloat(a[1])/360,parseFloat(a[2])/100,parseFloat(a[3])/100,t);break;default:Qe("Color: Unknown color model "+e)}}else if(r=/^\#([A-Fa-f\d]+)$/.exec(e)){let a=r[1],n=a.length;if(n===3)return this.setRGB(parseInt(a.charAt(0),16)/15,parseInt(a.charAt(1),16)/15,parseInt(a.charAt(2),16)/15,t);if(n===6)return this.setHex(parseInt(a,16),t);Qe("Color: Invalid hex color "+e)}else if(e&&e.length>0)return this.setColorName(e,t);return this}setColorName(e,t=ti){let i=dh[e.toLowerCase()];return i!==void 0?this.setHex(i,t):Qe("Color: Unknown color "+e),this}clone(){return new this.constructor(this.r,this.g,this.b)}copy(e){return this.r=e.r,this.g=e.g,this.b=e.b,this}copySRGBToLinear(e){return this.r=Vi(e.r),this.g=Vi(e.g),this.b=Vi(e.b),this}copyLinearToSRGB(e){return this.r=Fr(e.r),this.g=Fr(e.g),this.b=Fr(e.b),this}convertSRGBToLinear(){return this.copySRGBToLinear(this),this}convertLinearToSRGB(){return this.copyLinearToSRGB(this),this}getHex(e=ti){return dt.workingToColorSpace(zt.copy(this),e),Math.round(nt(zt.r*255,0,255))*65536+Math.round(nt(zt.g*255,0,255))*256+Math.round(nt(zt.b*255,0,255))}getHexString(e=ti){return("000000"+this.getHex(e).toString(16)).slice(-6)}getHSL(e,t=dt.workingColorSpace){dt.workingToColorSpace(zt.copy(this),t);let i=zt.r,r=zt.g,a=zt.b,n=Math.max(i,r,a),s=Math.min(i,r,a),o,l,h=(s+n)/2;if(s===n)o=0,l=0;else{let u=n-s;switch(l=h<=.5?u/(n+s):u/(2-n-s),n){case i:o=(r-a)/u+(r<a?6:0);break;case r:o=(a-i)/u+2;break;case a:o=(i-r)/u+4;break}o/=6}return e.h=o,e.s=l,e.l=h,e}getRGB(e,t=dt.workingColorSpace){return dt.workingToColorSpace(zt.copy(this),t),e.r=zt.r,e.g=zt.g,e.b=zt.b,e}getStyle(e=ti){dt.workingToColorSpace(zt.copy(this),e);let t=zt.r,i=zt.g,r=zt.b;return e!==ti?`color(${e} ${t.toFixed(3)} ${i.toFixed(3)} ${r.toFixed(3)})`:`rgb(${Math.round(t*255)},${Math.round(i*255)},${Math.round(r*255)})`}offsetHSL(e,t,i){return this.getHSL(Xi),this.setHSL(Xi.h+e,Xi.s+t,Xi.l+i)}add(e){return this.r+=e.r,this.g+=e.g,this.b+=e.b,this}addColors(e,t){return this.r=e.r+t.r,this.g=e.g+t.g,this.b=e.b+t.b,this}addScalar(e){return this.r+=e,this.g+=e,this.b+=e,this}sub(e){return this.r=Math.max(0,this.r-e.r),this.g=Math.max(0,this.g-e.g),this.b=Math.max(0,this.b-e.b),this}multiply(e){return this.r*=e.r,this.g*=e.g,this.b*=e.b,this}multiplyScalar(e){return this.r*=e,this.g*=e,this.b*=e,this}lerp(e,t){return this.r+=(e.r-this.r)*t,this.g+=(e.g-this.g)*t,this.b+=(e.b-this.b)*t,this}lerpColors(e,t,i){return this.r=e.r+(t.r-e.r)*i,this.g=e.g+(t.g-e.g)*i,this.b=e.b+(t.b-e.b)*i,this}lerpHSL(e,t){this.getHSL(Xi),e.getHSL(Na);let i=Un(Xi.h,Na.h,t),r=Un(Xi.s,Na.s,t),a=Un(Xi.l,Na.l,t);return this.setHSL(i,r,a),this}setFromVector3(e){return this.r=e.x,this.g=e.y,this.b=e.z,this}applyMatrix3(e){let t=this.r,i=this.g,r=this.b,a=e.elements;return this.r=a[0]*t+a[3]*i+a[6]*r,this.g=a[1]*t+a[4]*i+a[7]*r,this.b=a[2]*t+a[5]*i+a[8]*r,this}equals(e){return e.r===this.r&&e.g===this.g&&e.b===this.b}fromArray(e,t=0){return this.r=e[t],this.g=e[t+1],this.b=e[t+2],this}toArray(e=[],t=0){return e[t]=this.r,e[t+1]=this.g,e[t+2]=this.b,e}fromBufferAttribute(e,t){return this.r=e.getX(t),this.g=e.getY(t),this.b=e.getZ(t),this}toJSON(){return this.getHex()}*[Symbol.iterator](){yield this.r,yield this.g,yield this.b}},zt=new Ke;Ke.NAMES=dh;var to=class extends oi{constructor(){super(),this.isScene=!0,this.type="Scene",this.background=null,this.environment=null,this.fog=null,this.backgroundBlurriness=0,this.backgroundIntensity=1,this.backgroundRotation=new Hr,this.environmentIntensity=1,this.environmentRotation=new Hr,this.overrideMaterial=null,typeof __THREE_DEVTOOLS__<"u"&&__THREE_DEVTOOLS__.dispatchEvent(new CustomEvent("observe",{detail:this}))}copy(e,t){return super.copy(e,t),e.background!==null&&(this.background=e.background.clone()),e.environment!==null&&(this.environment=e.environment.clone()),e.fog!==null&&(this.fog=e.fog.clone()),this.backgroundBlurriness=e.backgroundBlurriness,this.backgroundIntensity=e.backgroundIntensity,this.backgroundRotation.copy(e.backgroundRotation),this.environmentIntensity=e.environmentIntensity,this.environmentRotation.copy(e.environmentRotation),e.overrideMaterial!==null&&(this.overrideMaterial=e.overrideMaterial.clone()),this.matrixAutoUpdate=e.matrixAutoUpdate,this}toJSON(e){let t=super.toJSON(e);return this.fog!==null&&(t.object.fog=this.fog.toJSON()),t.object.backgroundBlurriness=this.backgroundBlurriness,t.object.backgroundIntensity=this.backgroundIntensity,t.object.backgroundRotation=this.backgroundRotation.toArray(),t.object.environmentIntensity=this.environmentIntensity,t.object.environmentRotation=this.environmentRotation.toArray(),t}},di=new F,Ui=new F,kn=new F,Bi=new F,xr=new F,Sr=new F,qo=new F,Wn=new F,Qn=new F,Xn=new F,jn=new Dt,Yn=new Dt,qn=new Dt,qr=class Ir{constructor(t=new F,i=new F,r=new F){this.a=t,this.b=i,this.c=r}static getNormal(t,i,r,a){a.subVectors(r,i),di.subVectors(t,i),a.cross(di);let n=a.lengthSq();return n>0?a.multiplyScalar(1/Math.sqrt(n)):a.set(0,0,0)}static getBarycoord(t,i,r,a,n){di.subVectors(a,i),Ui.subVectors(r,i),kn.subVectors(t,i);let s=di.dot(di),o=di.dot(Ui),l=di.dot(kn),h=Ui.dot(Ui),u=Ui.dot(kn),p=s*h-o*o;if(p===0)return n.set(0,0,0),null;let c=1/p,f=(h*l-o*u)*c,_=(s*u-o*l)*c;return n.set(1-f-_,_,f)}static containsPoint(t,i,r,a){return this.getBarycoord(t,i,r,a,Bi)===null?!1:Bi.x>=0&&Bi.y>=0&&Bi.x+Bi.y<=1}static getInterpolation(t,i,r,a,n,s,o,l){return this.getBarycoord(t,i,r,a,Bi)===null?(l.x=0,l.y=0,"z"in l&&(l.z=0),"w"in l&&(l.w=0),null):(l.setScalar(0),l.addScaledVector(n,Bi.x),l.addScaledVector(s,Bi.y),l.addScaledVector(o,Bi.z),l)}static getInterpolatedAttribute(t,i,r,a,n,s){return jn.setScalar(0),Yn.setScalar(0),qn.setScalar(0),jn.fromBufferAttribute(t,i),Yn.fromBufferAttribute(t,r),qn.fromBufferAttribute(t,a),s.setScalar(0),s.addScaledVector(jn,n.x),s.addScaledVector(Yn,n.y),s.addScaledVector(qn,n.z),s}static isFrontFacing(t,i,r,a){return di.subVectors(r,i),Ui.subVectors(t,i),di.cross(Ui).dot(a)<0}set(t,i,r){return this.a.copy(t),this.b.copy(i),this.c.copy(r),this}setFromPointsAndIndices(t,i,r,a){return this.a.copy(t[i]),this.b.copy(t[r]),this.c.copy(t[a]),this}setFromAttributeAndIndices(t,i,r,a){return this.a.fromBufferAttribute(t,i),this.b.fromBufferAttribute(t,r),this.c.fromBufferAttribute(t,a),this}clone(){return new this.constructor().copy(this)}copy(t){return this.a.copy(t.a),this.b.copy(t.b),this.c.copy(t.c),this}getArea(){return di.subVectors(this.c,this.b),Ui.subVectors(this.a,this.b),di.cross(Ui).length()*.5}getMidpoint(t){return t.addVectors(this.a,this.b).add(this.c).multiplyScalar(1/3)}getNormal(t){return Ir.getNormal(this.a,this.b,this.c,t)}getPlane(t){return t.setFromCoplanarPoints(this.a,this.b,this.c)}getBarycoord(t,i){return Ir.getBarycoord(t,this.a,this.b,this.c,i)}getInterpolation(t,i,r,a,n){return Ir.getInterpolation(t,this.a,this.b,this.c,i,r,a,n)}containsPoint(t){return Ir.containsPoint(t,this.a,this.b,this.c)}isFrontFacing(t){return Ir.isFrontFacing(this.a,this.b,this.c,t)}intersectsBox(t){return t.intersectsTriangle(this)}closestPointToPoint(t,i){let r=this.a,a=this.b,n=this.c,s,o;xr.subVectors(a,r),Sr.subVectors(n,r),Wn.subVectors(t,r);let l=xr.dot(Wn),h=Sr.dot(Wn);if(l<=0&&h<=0)return i.copy(r);Qn.subVectors(t,a);let u=xr.dot(Qn),p=Sr.dot(Qn);if(u>=0&&p<=u)return i.copy(a);let c=l*p-u*h;if(c<=0&&l>=0&&u<=0)return s=l/(l-u),i.copy(r).addScaledVector(xr,s);Xn.subVectors(t,n);let f=xr.dot(Xn),_=Sr.dot(Xn);if(_>=0&&f<=_)return i.copy(n);let M=f*h-l*_;if(M<=0&&h>=0&&_<=0)return o=h/(h-_),i.copy(r).addScaledVector(Sr,o);let A=u*_-f*p;if(A<=0&&p-u>=0&&f-_>=0)return qo.subVectors(n,a),o=(p-u)/(p-u+(f-_)),i.copy(a).addScaledVector(qo,o);let d=1/(A+M+c);return s=M*d,o=c*d,i.copy(r).addScaledVector(xr,s).addScaledVector(Sr,o)}equals(t){return t.a.equals(this.a)&&t.b.equals(this.b)&&t.c.equals(this.c)}},fr=class{constructor(e=new F(1/0,1/0,1/0),t=new F(-1/0,-1/0,-1/0)){this.isBox3=!0,this.min=e,this.max=t}set(e,t){return this.min.copy(e),this.max.copy(t),this}setFromArray(e){this.makeEmpty();for(let t=0,i=e.length;t<i;t+=3)this.expandByPoint(pi.fromArray(e,t));return this}setFromBufferAttribute(e){this.makeEmpty();for(let t=0,i=e.count;t<i;t++)this.expandByPoint(pi.fromBufferAttribute(e,t));return this}setFromPoints(e){this.makeEmpty();for(let t=0,i=e.length;t<i;t++)this.expandByPoint(e[t]);return this}setFromCenterAndSize(e,t){let i=pi.copy(t).multiplyScalar(.5);return this.min.copy(e).sub(i),this.max.copy(e).add(i),this}setFromObject(e,t=!1){return this.makeEmpty(),this.expandByObject(e,t)}clone(){return new this.constructor().copy(this)}copy(e){return this.min.copy(e.min),this.max.copy(e.max),this}makeEmpty(){return this.min.x=this.min.y=this.min.z=1/0,this.max.x=this.max.y=this.max.z=-1/0,this}isEmpty(){return this.max.x<this.min.x||this.max.y<this.min.y||this.max.z<this.min.z}getCenter(e){return this.isEmpty()?e.set(0,0,0):e.addVectors(this.min,this.max).multiplyScalar(.5)}getSize(e){return this.isEmpty()?e.set(0,0,0):e.subVectors(this.max,this.min)}expandByPoint(e){return this.min.min(e),this.max.max(e),this}expandByVector(e){return this.min.sub(e),this.max.add(e),this}expandByScalar(e){return this.min.addScalar(-e),this.max.addScalar(e),this}expandByObject(e,t=!1){e.updateWorldMatrix(!1,!1);let i=e.geometry;if(i!==void 0){let a=i.getAttribute("position");if(t===!0&&a!==void 0&&e.isInstancedMesh!==!0)for(let n=0,s=a.count;n<s;n++)e.isMesh===!0?e.getVertexPosition(n,pi):pi.fromBufferAttribute(a,n),pi.applyMatrix4(e.matrixWorld),this.expandByPoint(pi);else e.boundingBox!==void 0?(e.boundingBox===null&&e.computeBoundingBox(),Ua.copy(e.boundingBox)):(i.boundingBox===null&&i.computeBoundingBox(),Ua.copy(i.boundingBox)),Ua.applyMatrix4(e.matrixWorld),this.union(Ua)}let r=e.children;for(let a=0,n=r.length;a<n;a++)this.expandByObject(r[a],t);return this}containsPoint(e){return e.x>=this.min.x&&e.x<=this.max.x&&e.y>=this.min.y&&e.y<=this.max.y&&e.z>=this.min.z&&e.z<=this.max.z}containsBox(e){return this.min.x<=e.min.x&&e.max.x<=this.max.x&&this.min.y<=e.min.y&&e.max.y<=this.max.y&&this.min.z<=e.min.z&&e.max.z<=this.max.z}getParameter(e,t){return t.set((e.x-this.min.x)/(this.max.x-this.min.x),(e.y-this.min.y)/(this.max.y-this.min.y),(e.z-this.min.z)/(this.max.z-this.min.z))}intersectsBox(e){return e.max.x>=this.min.x&&e.min.x<=this.max.x&&e.max.y>=this.min.y&&e.min.y<=this.max.y&&e.max.z>=this.min.z&&e.min.z<=this.max.z}intersectsSphere(e){return this.clampPoint(e.center,pi),pi.distanceToSquared(e.center)<=e.radius*e.radius}intersectsPlane(e){let t,i;return e.normal.x>0?(t=e.normal.x*this.min.x,i=e.normal.x*this.max.x):(t=e.normal.x*this.max.x,i=e.normal.x*this.min.x),e.normal.y>0?(t+=e.normal.y*this.min.y,i+=e.normal.y*this.max.y):(t+=e.normal.y*this.max.y,i+=e.normal.y*this.min.y),e.normal.z>0?(t+=e.normal.z*this.min.z,i+=e.normal.z*this.max.z):(t+=e.normal.z*this.max.z,i+=e.normal.z*this.min.z),t<=-e.constant&&i>=-e.constant}intersectsTriangle(e){if(this.isEmpty())return!1;this.getCenter(Jr),Ba.subVectors(this.max,Jr),yr.subVectors(e.a,Jr),Er.subVectors(e.b,Jr),Tr.subVectors(e.c,Jr),ji.subVectors(Er,yr),Yi.subVectors(Tr,Er),Ki.subVectors(yr,Tr);let t=[0,-ji.z,ji.y,0,-Yi.z,Yi.y,0,-Ki.z,Ki.y,ji.z,0,-ji.x,Yi.z,0,-Yi.x,Ki.z,0,-Ki.x,-ji.y,ji.x,0,-Yi.y,Yi.x,0,-Ki.y,Ki.x,0];return!Jn(t,yr,Er,Tr,Ba)||(t=[1,0,0,0,1,0,0,0,1],!Jn(t,yr,Er,Tr,Ba))?!1:(Fa.crossVectors(ji,Yi),t=[Fa.x,Fa.y,Fa.z],Jn(t,yr,Er,Tr,Ba))}clampPoint(e,t){return t.copy(e).clamp(this.min,this.max)}distanceToPoint(e){return this.clampPoint(e,pi).distanceTo(e)}getBoundingSphere(e){return this.isEmpty()?e.makeEmpty():(this.getCenter(e.center),e.radius=this.getSize(pi).length()*.5),e}intersect(e){return this.min.max(e.min),this.max.min(e.max),this.isEmpty()&&this.makeEmpty(),this}union(e){return this.min.min(e.min),this.max.max(e.max),this}applyMatrix4(e){return this.isEmpty()?this:(Fi[0].set(this.min.x,this.min.y,this.min.z).applyMatrix4(e),Fi[1].set(this.min.x,this.min.y,this.max.z).applyMatrix4(e),Fi[2].set(this.min.x,this.max.y,this.min.z).applyMatrix4(e),Fi[3].set(this.min.x,this.max.y,this.max.z).applyMatrix4(e),Fi[4].set(this.max.x,this.min.y,this.min.z).applyMatrix4(e),Fi[5].set(this.max.x,this.min.y,this.max.z).applyMatrix4(e),Fi[6].set(this.max.x,this.max.y,this.min.z).applyMatrix4(e),Fi[7].set(this.max.x,this.max.y,this.max.z).applyMatrix4(e),this.setFromPoints(Fi),this)}translate(e){return this.min.add(e),this.max.add(e),this}equals(e){return e.min.equals(this.min)&&e.max.equals(this.max)}toJSON(){return{min:this.min.toArray(),max:this.max.toArray()}}fromJSON(e){return this.min.fromArray(e.min),this.max.fromArray(e.max),this}},Fi=[new F,new F,new F,new F,new F,new F,new F,new F],pi=new F,Ua=new fr,yr=new F,Er=new F,Tr=new F,ji=new F,Yi=new F,Ki=new F,Jr=new F,Ba=new F,Fa=new F,$i=new F;function Jn(e,t,i,r,a){for(let n=0,s=e.length-3;n<=s;n+=3){$i.fromArray(e,n);let o=a.x*Math.abs($i.x)+a.y*Math.abs($i.y)+a.z*Math.abs($i.z),l=t.dot($i),h=i.dot($i),u=r.dot($i);if(Math.max(-Math.max(l,h,u),Math.min(l,h,u))>o)return!1}return!0}var Lt=new F,Oa=new _e,Zc=0,wi=class extends pr{constructor(e,t,i=!1){if(super(),Array.isArray(e))throw new TypeError("THREE.BufferAttribute: array should be a Typed Array.");this.isBufferAttribute=!0,Object.defineProperty(this,"id",{value:Zc++}),this.name="",this.array=e,this.itemSize=t,this.count=e!==void 0?e.length/t:0,this.normalized=i,this.usage=Dc,this.updateRanges=[],this.gpuType=Ai,this.version=0}onUploadCallback(){}set needsUpdate(e){e===!0&&this.version++}setUsage(e){return this.usage=e,this}addUpdateRange(e,t){this.updateRanges.push({start:e,count:t})}clearUpdateRanges(){this.updateRanges.length=0}copy(e){return this.name=e.name,this.array=new e.array.constructor(e.array),this.itemSize=e.itemSize,this.count=e.count,this.normalized=e.normalized,this.usage=e.usage,this.gpuType=e.gpuType,this}copyAt(e,t,i){e*=this.itemSize,i*=t.itemSize;for(let r=0,a=this.itemSize;r<a;r++)this.array[e+r]=t.array[i+r];return this}copyArray(e){return this.array.set(e),this}applyMatrix3(e){if(this.itemSize===2)for(let t=0,i=this.count;t<i;t++)Oa.fromBufferAttribute(this,t),Oa.applyMatrix3(e),this.setXY(t,Oa.x,Oa.y);else if(this.itemSize===3)for(let t=0,i=this.count;t<i;t++)Lt.fromBufferAttribute(this,t),Lt.applyMatrix3(e),this.setXYZ(t,Lt.x,Lt.y,Lt.z);return this}applyMatrix4(e){for(let t=0,i=this.count;t<i;t++)Lt.fromBufferAttribute(this,t),Lt.applyMatrix4(e),this.setXYZ(t,Lt.x,Lt.y,Lt.z);return this}applyNormalMatrix(e){for(let t=0,i=this.count;t<i;t++)Lt.fromBufferAttribute(this,t),Lt.applyNormalMatrix(e),this.setXYZ(t,Lt.x,Lt.y,Lt.z);return this}transformDirection(e){for(let t=0,i=this.count;t<i;t++)Lt.fromBufferAttribute(this,t),Lt.transformDirection(e),this.setXYZ(t,Lt.x,Lt.y,Lt.z);return this}set(e,t=0){return this.array.set(e,t),this}getComponent(e,t){let i=this.array[e*this.itemSize+t];return this.normalized&&(i=jr(i,this.array)),i}setComponent(e,t,i){return this.normalized&&(i=qt(i,this.array)),this.array[e*this.itemSize+t]=i,this}getX(e){let t=this.array[e*this.itemSize];return this.normalized&&(t=jr(t,this.array)),t}setX(e,t){return this.normalized&&(t=qt(t,this.array)),this.array[e*this.itemSize]=t,this}getY(e){let t=this.array[e*this.itemSize+1];return this.normalized&&(t=jr(t,this.array)),t}setY(e,t){return this.normalized&&(t=qt(t,this.array)),this.array[e*this.itemSize+1]=t,this}getZ(e){let t=this.array[e*this.itemSize+2];return this.normalized&&(t=jr(t,this.array)),t}setZ(e,t){return this.normalized&&(t=qt(t,this.array)),this.array[e*this.itemSize+2]=t,this}getW(e){let t=this.array[e*this.itemSize+3];return this.normalized&&(t=jr(t,this.array)),t}setW(e,t){return this.normalized&&(t=qt(t,this.array)),this.array[e*this.itemSize+3]=t,this}setXY(e,t,i){return e*=this.itemSize,this.normalized&&(t=qt(t,this.array),i=qt(i,this.array)),this.array[e+0]=t,this.array[e+1]=i,this}setXYZ(e,t,i,r){return e*=this.itemSize,this.normalized&&(t=qt(t,this.array),i=qt(i,this.array),r=qt(r,this.array)),this.array[e+0]=t,this.array[e+1]=i,this.array[e+2]=r,this}setXYZW(e,t,i,r,a){return e*=this.itemSize,this.normalized&&(t=qt(t,this.array),i=qt(i,this.array),r=qt(r,this.array),a=qt(a,this.array)),this.array[e+0]=t,this.array[e+1]=i,this.array[e+2]=r,this.array[e+3]=a,this}onUpload(e){return this.onUploadCallback=e,this}clone(){return new this.constructor(this.array,this.itemSize).copy(this)}toJSON(){let e={itemSize:this.itemSize,type:this.array.constructor.name,array:Array.from(this.array),normalized:this.normalized};return e.name=this.name,e.usage=this.usage,e.gpuType=this.gpuType,e}dispose(){this.dispatchEvent({type:"dispose"})}},ph=class extends wi{constructor(e,t,i){super(new Uint16Array(e),t,i)}},fh=class extends wi{constructor(e,t,i){super(new Uint32Array(e),t,i)}},St=class extends wi{constructor(e,t,i){super(new Float32Array(e),t,i)}},Kc=new fr,Zr=new F,Zn=new F,ya=class{constructor(e=new F,t=-1){this.isSphere=!0,this.center=e,this.radius=t}set(e,t){return this.center.copy(e),this.radius=t,this}setFromPoints(e,t){let i=this.center;t!==void 0?i.copy(t):Kc.setFromPoints(e).getCenter(i);let r=0;for(let a=0,n=e.length;a<n;a++)r=Math.max(r,i.distanceToSquared(e[a]));return this.radius=Math.sqrt(r),this}copy(e){return this.center.copy(e.center),this.radius=e.radius,this}isEmpty(){return this.radius<0}makeEmpty(){return this.center.set(0,0,0),this.radius=-1,this}containsPoint(e){return e.distanceToSquared(this.center)<=this.radius*this.radius}distanceToPoint(e){return e.distanceTo(this.center)-this.radius}intersectsSphere(e){let t=this.radius+e.radius;return e.center.distanceToSquared(this.center)<=t*t}intersectsBox(e){return e.intersectsSphere(this)}intersectsPlane(e){return Math.abs(e.distanceToPoint(this.center))<=this.radius}clampPoint(e,t){let i=this.center.distanceToSquared(e);return t.copy(e),i>this.radius*this.radius&&(t.sub(this.center).normalize(),t.multiplyScalar(this.radius).add(this.center)),t}getBoundingBox(e){return this.isEmpty()?(e.makeEmpty(),e):(e.set(this.center,this.center),e.expandByScalar(this.radius),e)}applyMatrix4(e){return this.center.applyMatrix4(e),this.radius=this.radius*e.getMaxScaleOnAxis(),this}translate(e){return this.center.add(e),this}expandByPoint(e){if(this.isEmpty())return this.center.copy(e),this.radius=0,this;Zr.subVectors(e,this.center);let t=Zr.lengthSq();if(t>this.radius*this.radius){let i=Math.sqrt(t),r=(i-this.radius)*.5;this.center.addScaledVector(Zr,r/i),this.radius+=r}return this}union(e){return e.isEmpty()?this:this.isEmpty()?(this.copy(e),this):(this.center.equals(e.center)===!0?this.radius=Math.max(this.radius,e.radius):(Zn.subVectors(e.center,this.center).setLength(e.radius),this.expandByPoint(Zr.copy(e.center).add(Zn)),this.expandByPoint(Zr.copy(e.center).sub(Zn))),this)}equals(e){return e.center.equals(this.center)&&e.radius===this.radius}clone(){return new this.constructor().copy(this)}toJSON(){return{radius:this.radius,center:this.center.toArray()}}fromJSON(e){return this.radius=e.radius,this.center.fromArray(e.center),this}},$c=0,ni=new xt,Kn=new oi,br=new F,ei=new fr,Kr=new fr,Bt=new F,Jt=class Ah extends pr{constructor(){super(),this.isBufferGeometry=!0,Object.defineProperty(this,"id",{value:$c++}),this.uuid=kr(),this.name="",this.type="BufferGeometry",this.index=null,this.indirect=null,this.indirectOffset=0,this.attributes={},this.morphAttributes={},this.morphTargetsRelative=!1,this.groups=[],this.boundingBox=null,this.boundingSphere=null,this.drawRange={start:0,count:1/0},this.userData={},this._transformed=!1}getIndex(){return this.index}setIndex(t){return Array.isArray(t)?this.index=new(Lc(t)?fh:ph)(t,1):this.index=t,this}setIndirect(t,i=0){return this.indirect=t,this.indirectOffset=i,this}getIndirect(){return this.indirect}getAttribute(t){return this.attributes[t]}setAttribute(t,i){return this.attributes[t]=i,this}deleteAttribute(t){return delete this.attributes[t],this}hasAttribute(t){return this.attributes[t]!==void 0}addGroup(t,i,r=0){this.groups.push({start:t,count:i,materialIndex:r})}clearGroups(){this.groups=[]}setDrawRange(t,i){this.drawRange.start=t,this.drawRange.count=i}applyMatrix4(t){let i=this.attributes.position;i!==void 0&&(i.applyMatrix4(t),i.needsUpdate=!0);let r=this.attributes.normal;if(r!==void 0){let n=new et().getNormalMatrix(t);r.applyNormalMatrix(n),r.needsUpdate=!0}let a=this.attributes.tangent;return a!==void 0&&(a.transformDirection(t),a.needsUpdate=!0),this.boundingBox!==null&&this.computeBoundingBox(),this.boundingSphere!==null&&this.computeBoundingSphere(),this._transformed=!0,this}applyQuaternion(t){return ni.makeRotationFromQuaternion(t),this.applyMatrix4(ni),this}rotateX(t){return ni.makeRotationX(t),this.applyMatrix4(ni),this}rotateY(t){return ni.makeRotationY(t),this.applyMatrix4(ni),this}rotateZ(t){return ni.makeRotationZ(t),this.applyMatrix4(ni),this}translate(t,i,r){return ni.makeTranslation(t,i,r),this.applyMatrix4(ni),this}scale(t,i,r){return ni.makeScale(t,i,r),this.applyMatrix4(ni),this}lookAt(t){return Kn.lookAt(t),Kn.updateMatrix(),this.applyMatrix4(Kn.matrix),this}center(){return this.computeBoundingBox(),this.boundingBox.getCenter(br).negate(),this.translate(br.x,br.y,br.z),this}setFromPoints(t){let i=this.getAttribute("position");if(i===void 0){let r=[];for(let a=0,n=t.length;a<n;a++){let s=t[a];r.push(s.x,s.y,s.z||0)}this.setAttribute("position",new St(r,3))}else{let r=Math.min(t.length,i.count);for(let a=0;a<r;a++){let n=t[a];i.setXYZ(a,n.x,n.y,n.z||0)}t.length>i.count&&Qe("BufferGeometry: Buffer size too small for points data. Use .dispose() and create a new geometry."),i.needsUpdate=!0}return this}computeBoundingBox(){this.boundingBox===null&&(this.boundingBox=new fr);let t=this.attributes.position,i=this.morphAttributes.position;if(t&&t.isGLBufferAttribute){Xe("BufferGeometry.computeBoundingBox(): GLBufferAttribute requires a manual bounding box.",this),this.boundingBox.set(new F(-1/0,-1/0,-1/0),new F(1/0,1/0,1/0));return}if(t!==void 0){if(this.boundingBox.setFromBufferAttribute(t),i)for(let r=0,a=i.length;r<a;r++){let n=i[r];ei.setFromBufferAttribute(n),this.morphTargetsRelative?(Bt.addVectors(this.boundingBox.min,ei.min),this.boundingBox.expandByPoint(Bt),Bt.addVectors(this.boundingBox.max,ei.max),this.boundingBox.expandByPoint(Bt)):(this.boundingBox.expandByPoint(ei.min),this.boundingBox.expandByPoint(ei.max))}}else this.boundingBox.makeEmpty();(isNaN(this.boundingBox.min.x)||isNaN(this.boundingBox.min.y)||isNaN(this.boundingBox.min.z))&&Xe('BufferGeometry.computeBoundingBox(): Computed min/max have NaN values. The "position" attribute is likely to have NaN values.',this)}computeBoundingSphere(){this.boundingSphere===null&&(this.boundingSphere=new ya);let t=this.attributes.position,i=this.morphAttributes.position;if(t&&t.isGLBufferAttribute){Xe("BufferGeometry.computeBoundingSphere(): GLBufferAttribute requires a manual bounding sphere.",this),this.boundingSphere.set(new F,1/0);return}if(t){let r=this.boundingSphere.center;if(ei.setFromBufferAttribute(t),i)for(let n=0,s=i.length;n<s;n++){let o=i[n];Kr.setFromBufferAttribute(o),this.morphTargetsRelative?(Bt.addVectors(ei.min,Kr.min),ei.expandByPoint(Bt),Bt.addVectors(ei.max,Kr.max),ei.expandByPoint(Bt)):(ei.expandByPoint(Kr.min),ei.expandByPoint(Kr.max))}ei.getCenter(r);let a=0;for(let n=0,s=t.count;n<s;n++)Bt.fromBufferAttribute(t,n),a=Math.max(a,r.distanceToSquared(Bt));if(i)for(let n=0,s=i.length;n<s;n++){let o=i[n],l=this.morphTargetsRelative;for(let h=0,u=o.count;h<u;h++)Bt.fromBufferAttribute(o,h),l&&(br.fromBufferAttribute(t,h),Bt.add(br)),a=Math.max(a,r.distanceToSquared(Bt))}this.boundingSphere.radius=Math.sqrt(a),isNaN(this.boundingSphere.radius)&&Xe('BufferGeometry.computeBoundingSphere(): Computed radius is NaN. The "position" attribute is likely to have NaN values.',this)}}computeTangents(){let t=this.index,i=this.attributes;if(t===null||i.position===void 0||i.normal===void 0||i.uv===void 0){Xe("BufferGeometry: .computeTangents() failed. Missing required attributes (index, position, normal or uv)");return}let r=i.position,a=i.normal,n=i.uv,s=this.getAttribute("tangent");(s===void 0||s.count!==r.count)&&(s=new wi(new Float32Array(4*r.count),4),this.setAttribute("tangent",s));let o=[],l=[];for(let m=0;m<r.count;m++)o[m]=new F,l[m]=new F;let h=new F,u=new F,p=new F,c=new _e,f=new _e,_=new _e,M=new F,A=new F;function d(m,S,z){h.fromBufferAttribute(r,m),u.fromBufferAttribute(r,S),p.fromBufferAttribute(r,z),c.fromBufferAttribute(n,m),f.fromBufferAttribute(n,S),_.fromBufferAttribute(n,z),u.sub(h),p.sub(h),f.sub(c),_.sub(c);let L=1/(f.x*_.y-_.x*f.y);isFinite(L)&&(M.copy(u).multiplyScalar(_.y).addScaledVector(p,-f.y).multiplyScalar(L),A.copy(p).multiplyScalar(f.x).addScaledVector(u,-_.x).multiplyScalar(L),o[m].add(M),o[S].add(M),o[z].add(M),l[m].add(A),l[S].add(A),l[z].add(A))}let T=this.groups;T.length===0&&(T=[{start:0,count:t.count}]);for(let m=0,S=T.length;m<S;++m){let z=T[m],L=z.start,I=z.count;for(let Q=L,D=L+I;Q<D;Q+=3)d(t.getX(Q+0),t.getX(Q+1),t.getX(Q+2))}let w=new F,x=new F,E=new F,b=new F;function C(m){E.fromBufferAttribute(a,m),b.copy(E);let S=o[m];w.copy(S),w.sub(E.multiplyScalar(E.dot(S))).normalize(),x.crossVectors(b,S);let z=x.dot(l[m])<0?-1:1;s.setXYZW(m,w.x,w.y,w.z,z)}for(let m=0,S=T.length;m<S;++m){let z=T[m],L=z.start,I=z.count;for(let Q=L,D=L+I;Q<D;Q+=3)C(t.getX(Q+0)),C(t.getX(Q+1)),C(t.getX(Q+2))}this._transformed=!0}computeVertexNormals(){let t=this.index,i=this.getAttribute("position");if(i!==void 0){let r=this.getAttribute("normal");if(r===void 0||r.count!==i.count)r=new wi(new Float32Array(i.count*3),3),this.setAttribute("normal",r);else for(let c=0,f=r.count;c<f;c++)r.setXYZ(c,0,0,0);let a=new F,n=new F,s=new F,o=new F,l=new F,h=new F,u=new F,p=new F;if(t)for(let c=0,f=t.count;c<f;c+=3){let _=t.getX(c+0),M=t.getX(c+1),A=t.getX(c+2);a.fromBufferAttribute(i,_),n.fromBufferAttribute(i,M),s.fromBufferAttribute(i,A),u.subVectors(s,n),p.subVectors(a,n),u.cross(p),o.fromBufferAttribute(r,_),l.fromBufferAttribute(r,M),h.fromBufferAttribute(r,A),o.add(u),l.add(u),h.add(u),r.setXYZ(_,o.x,o.y,o.z),r.setXYZ(M,l.x,l.y,l.z),r.setXYZ(A,h.x,h.y,h.z)}else for(let c=0,f=i.count;c<f;c+=3)a.fromBufferAttribute(i,c+0),n.fromBufferAttribute(i,c+1),s.fromBufferAttribute(i,c+2),u.subVectors(s,n),p.subVectors(a,n),u.cross(p),r.setXYZ(c+0,u.x,u.y,u.z),r.setXYZ(c+1,u.x,u.y,u.z),r.setXYZ(c+2,u.x,u.y,u.z);this.normalizeNormals(),r.needsUpdate=!0}}normalizeNormals(){let t=this.attributes.normal;for(let i=0,r=t.count;i<r;i++)Bt.fromBufferAttribute(t,i),Bt.normalize(),t.setXYZ(i,Bt.x,Bt.y,Bt.z)}toNonIndexed(){function t(o,l){let h=o.array,u=o.itemSize,p=o.normalized,c=new h.constructor(l.length*u),f=0,_=0;for(let M=0,A=l.length;M<A;M++){o.isInterleavedBufferAttribute?f=l[M]*o.data.stride+o.offset:f=l[M]*u;for(let d=0;d<u;d++)c[_++]=h[f++]}return new wi(c,u,p)}if(this.index===null)return Qe("BufferGeometry.toNonIndexed(): BufferGeometry is already non-indexed."),this;let i=new Ah,r=this.index.array,a=this.attributes;for(let o in a){let l=a[o],h=t(l,r);i.setAttribute(o,h)}let n=this.morphAttributes;for(let o in n){let l=[],h=n[o];for(let u=0,p=h.length;u<p;u++){let c=h[u],f=t(c,r);l.push(f)}i.morphAttributes[o]=l}i.morphTargetsRelative=this.morphTargetsRelative;let s=this.groups;for(let o=0,l=s.length;o<l;o++){let h=s[o];i.addGroup(h.start,h.count,h.materialIndex)}return i}toJSON(){let t={metadata:{version:4.7,type:"BufferGeometry",generator:"BufferGeometry.toJSON"}};if(t.uuid=this.uuid,t.type=this.parameters!==void 0&&this._transformed===!0?"BufferGeometry":this.type,t.name=this.name,Object.keys(this.userData).length>0&&(t.userData=this.userData),this.parameters!==void 0&&this._transformed!==!0){let l=this.parameters;for(let h in l)l[h]!==void 0&&(t[h]=l[h]);return t}t.data={attributes:{}};let i=this.index;i!==null&&(t.data.index={type:i.array.constructor.name,array:Array.prototype.slice.call(i.array)});let r=this.attributes;for(let l in r){let h=r[l];t.data.attributes[l]=h.toJSON(t.data)}let a={},n=!1;for(let l in this.morphAttributes){let h=this.morphAttributes[l],u=[];for(let p=0,c=h.length;p<c;p++){let f=h[p];u.push(f.toJSON(t.data))}u.length>0&&(a[l]=u,n=!0)}n&&(t.data.morphAttributes=a,t.data.morphTargetsRelative=this.morphTargetsRelative);let s=this.groups;s.length>0&&(t.data.groups=JSON.parse(JSON.stringify(s)));let o=this.boundingSphere;return o!==null&&(t.data.boundingSphere=o.toJSON()),t}clone(){return new this.constructor().copy(this)}copy(t){this.index=null,this.attributes={},this.morphAttributes={},this.groups=[],this.boundingBox=null,this.boundingSphere=null;let i={};this.name=t.name;let r=t.index;r!==null&&this.setIndex(r.clone());let a=t.attributes;for(let h in a){let u=a[h];this.setAttribute(h,u.clone(i))}let n=t.morphAttributes;for(let h in n){let u=[],p=n[h];for(let c=0,f=p.length;c<f;c++)u.push(p[c].clone(i));this.morphAttributes[h]=u}this.morphTargetsRelative=t.morphTargetsRelative;let s=t.groups;for(let h=0,u=s.length;h<u;h++){let p=s[h];this.addGroup(p.start,p.count,p.materialIndex)}let o=t.boundingBox;o!==null&&(this.boundingBox=o.clone());let l=t.boundingSphere;return l!==null&&(this.boundingSphere=l.clone()),this.drawRange.start=t.drawRange.start,this.drawRange.count=t.drawRange.count,this.userData=t.userData,this._transformed=t._transformed,this}dispose(){this.dispatchEvent({type:"dispose"})}},$n=new F,eu=new F,tu=new et,Ji=class{constructor(e=new F(1,0,0),t=0){this.isPlane=!0,this.normal=e,this.constant=t}set(e,t){return this.normal.copy(e),this.constant=t,this}setComponents(e,t,i,r){return this.normal.set(e,t,i),this.constant=r,this}setFromNormalAndCoplanarPoint(e,t){return this.normal.copy(e),this.constant=-t.dot(this.normal),this}setFromCoplanarPoints(e,t,i){let r=$n.subVectors(i,t).cross(eu.subVectors(e,t)).normalize();return this.setFromNormalAndCoplanarPoint(r,e),this}copy(e){return this.normal.copy(e.normal),this.constant=e.constant,this}normalize(){let e=1/this.normal.length();return this.normal.multiplyScalar(e),this.constant*=e,this}negate(){return this.constant*=-1,this.normal.negate(),this}distanceToPoint(e){return this.normal.dot(e)+this.constant}distanceToSphere(e){return this.distanceToPoint(e.center)-e.radius}projectPoint(e,t){return t.copy(e).addScaledVector(this.normal,-this.distanceToPoint(e))}intersectLine(e,t,i=!0){let r=e.delta($n),a=this.normal.dot(r);if(a===0)return this.distanceToPoint(e.start)===0?t.copy(e.start):null;let n=-(e.start.dot(this.normal)+this.constant)/a;return i===!0&&(n<0||n>1)?null:t.copy(e.start).addScaledVector(r,n)}intersectsLine(e){let t=this.distanceToPoint(e.start),i=this.distanceToPoint(e.end);return t<0&&i>0||i<0&&t>0}intersectsBox(e){return e.intersectsPlane(this)}intersectsSphere(e){return e.intersectsPlane(this)}coplanarPoint(e){return e.copy(this.normal).multiplyScalar(-this.constant)}applyMatrix4(e,t){let i=t||tu.getNormalMatrix(e),r=this.coplanarPoint($n).applyMatrix4(e),a=this.normal.applyMatrix3(i).normalize();return this.constant=-r.dot(a),this}translate(e){return this.constant-=e.dot(this.normal),this}equals(e){return e.normal.equals(this.normal)&&e.constant===this.constant}clone(){return new this.constructor().copy(this)}toJSON(){return{normal:this.normal.toArray(),constant:this.constant}}fromJSON(e){return this.normal.fromArray(e.normal),this.constant=e.constant,this}},iu=0,Ea=class extends pr{constructor(){super(),this.isMaterial=!0,Object.defineProperty(this,"id",{value:iu++}),this.uuid=kr(),this.name="",this.type="Material",this.blending=ca,this.side=hr,this.vertexColors=!1,this.opacity=1,this.transparent=!1,this.alphaHash=!1,this.blendSrc=Hl,this.blendDst=Gl,this.blendEquation=Lr,this.blendSrcAlpha=null,this.blendDstAlpha=null,this.blendEquationAlpha=null,this.blendColor=new Ke(0,0,0),this.blendAlpha=0,this.depthFunc=fa,this.depthTest=!0,this.depthWrite=!0,this.stencilWriteMask=255,this.stencilFunc=Ec,this.stencilRef=0,this.stencilFuncMask=255,this.stencilFail=Ln,this.stencilZFail=Ln,this.stencilZPass=Ln,this.stencilWrite=!1,this.clippingPlanes=null,this.clipIntersection=!1,this.clipShadows=!1,this.shadowSide=null,this.colorWrite=!0,this.precision=null,this.polygonOffset=!1,this.polygonOffsetFactor=0,this.polygonOffsetUnits=0,this.dithering=!1,this.alphaToCoverage=!1,this.premultipliedAlpha=!1,this.forceSinglePass=!1,this.allowOverride=!0,this.visible=!0,this.toneMapped=!0,this.userData={},this.version=0,this._alphaTest=0}get alphaTest(){return this._alphaTest}set alphaTest(e){this._alphaTest>0!=e>0&&this.version++,this._alphaTest=e}onBeforeRender(){}onBeforeCompile(){}customProgramCacheKey(){return this.onBeforeCompile.toString()}setValues(e){if(e!==void 0)for(let t in e){let i=e[t];if(i===void 0){Qe(`Material: parameter '${t}' has value of undefined.`);continue}let r=this[t];if(r===void 0){Qe(`Material: '${t}' is not a property of THREE.${this.type}.`);continue}r&&r.isColor?r.set(i):r&&r.isVector2&&i&&i.isVector2||r&&r.isEuler&&i&&i.isEuler||r&&r.isVector3&&i&&i.isVector3?r.copy(i):this[t]=i}}toJSON(e){let t=e===void 0||typeof e=="string";t&&(e={textures:{},images:{}});let i={metadata:{version:4.7,type:"Material",generator:"Material.toJSON"}};i.uuid=this.uuid,i.type=this.type,i.blending=this.blending,i.side=this.side,i.shadowSide=this.shadowSide,i.vertexColors=this.vertexColors,i.opacity=this.opacity,i.transparent=this.transparent,i.blendSrc=this.blendSrc,i.blendDst=this.blendDst,i.blendEquation=this.blendEquation,i.blendSrcAlpha=this.blendSrcAlpha,i.blendDstAlpha=this.blendDstAlpha,i.blendEquationAlpha=this.blendEquationAlpha,i.blendColor=this.blendColor.getHex(),i.blendAlpha=this.blendAlpha,i.depthFunc=this.depthFunc,i.depthTest=this.depthTest,i.depthWrite=this.depthWrite,i.colorWrite=this.colorWrite,i.clipIntersection=this.clipIntersection,i.clipShadows=this.clipShadows,i.stencilWriteMask=this.stencilWriteMask,i.stencilFunc=this.stencilFunc,i.stencilRef=this.stencilRef,i.stencilFuncMask=this.stencilFuncMask,i.stencilFail=this.stencilFail,i.stencilZFail=this.stencilZFail,i.stencilZPass=this.stencilZPass,i.stencilWrite=this.stencilWrite,i.polygonOffset=this.polygonOffset,i.polygonOffsetFactor=this.polygonOffsetFactor,i.polygonOffsetUnits=this.polygonOffsetUnits,i.dithering=this.dithering,i.alphaTest=this.alphaTest,i.alphaHash=this.alphaHash,i.alphaToCoverage=this.alphaToCoverage,i.premultipliedAlpha=this.premultipliedAlpha,i.forceSinglePass=this.forceSinglePass,i.allowOverride=this.allowOverride,i.visible=this.visible,i.toneMapped=this.toneMapped,i.name=this.name,this.color&&this.color.isColor&&(i.color=this.color.getHex()),this.roughness!==void 0&&(i.roughness=this.roughness),this.metalness!==void 0&&(i.metalness=this.metalness),this.sheen!==void 0&&(i.sheen=this.sheen),this.sheenColor&&this.sheenColor.isColor&&(i.sheenColor=this.sheenColor.getHex()),this.sheenRoughness!==void 0&&(i.sheenRoughness=this.sheenRoughness),this.emissive&&this.emissive.isColor&&(i.emissive=this.emissive.getHex()),this.emissiveIntensity!==void 0&&(i.emissiveIntensity=this.emissiveIntensity),this.specular&&this.specular.isColor&&(i.specular=this.specular.getHex()),this.specularIntensity!==void 0&&(i.specularIntensity=this.specularIntensity),this.specularColor&&this.specularColor.isColor&&(i.specularColor=this.specularColor.getHex()),this.shininess!==void 0&&(i.shininess=this.shininess),this.clearcoat!==void 0&&(i.clearcoat=this.clearcoat),this.clearcoatRoughness!==void 0&&(i.clearcoatRoughness=this.clearcoatRoughness),this.clearcoatMap&&this.clearcoatMap.isTexture&&(i.clearcoatMap=this.clearcoatMap.toJSON(e).uuid),this.clearcoatRoughnessMap&&this.clearcoatRoughnessMap.isTexture&&(i.clearcoatRoughnessMap=this.clearcoatRoughnessMap.toJSON(e).uuid),this.clearcoatNormalMap&&this.clearcoatNormalMap.isTexture&&(i.clearcoatNormalMap=this.clearcoatNormalMap.toJSON(e).uuid,i.clearcoatNormalScale=this.clearcoatNormalScale.toArray()),this.sheenColorMap&&this.sheenColorMap.isTexture&&(i.sheenColorMap=this.sheenColorMap.toJSON(e).uuid),this.sheenRoughnessMap&&this.sheenRoughnessMap.isTexture&&(i.sheenRoughnessMap=this.sheenRoughnessMap.toJSON(e).uuid),this.dispersion!==void 0&&(i.dispersion=this.dispersion),this.retroreflectivity!==void 0&&(i.retroreflectivity=this.retroreflectivity),this.iridescence!==void 0&&(i.iridescence=this.iridescence),this.iridescenceIOR!==void 0&&(i.iridescenceIOR=this.iridescenceIOR),this.iridescenceThicknessRange!==void 0&&(i.iridescenceThicknessRange=this.iridescenceThicknessRange),this.iridescenceMap&&this.iridescenceMap.isTexture&&(i.iridescenceMap=this.iridescenceMap.toJSON(e).uuid),this.iridescenceThicknessMap&&this.iridescenceThicknessMap.isTexture&&(i.iridescenceThicknessMap=this.iridescenceThicknessMap.toJSON(e).uuid),this.anisotropy!==void 0&&(i.anisotropy=this.anisotropy),this.anisotropyRotation!==void 0&&(i.anisotropyRotation=this.anisotropyRotation),this.anisotropyMap&&this.anisotropyMap.isTexture&&(i.anisotropyMap=this.anisotropyMap.toJSON(e).uuid),this.map&&this.map.isTexture&&(i.map=this.map.toJSON(e).uuid),this.matcap&&this.matcap.isTexture&&(i.matcap=this.matcap.toJSON(e).uuid),this.alphaMap&&this.alphaMap.isTexture&&(i.alphaMap=this.alphaMap.toJSON(e).uuid),this.lightMap&&this.lightMap.isTexture&&(i.lightMap=this.lightMap.toJSON(e).uuid,i.lightMapIntensity=this.lightMapIntensity),this.aoMap&&this.aoMap.isTexture&&(i.aoMap=this.aoMap.toJSON(e).uuid,i.aoMapIntensity=this.aoMapIntensity),this.bumpMap&&this.bumpMap.isTexture&&(i.bumpMap=this.bumpMap.toJSON(e).uuid,i.bumpScale=this.bumpScale),this.normalMap&&this.normalMap.isTexture&&(i.normalMap=this.normalMap.toJSON(e).uuid,i.normalMapType=this.normalMapType,i.normalScale=this.normalScale.toArray()),this.displacementMap&&this.displacementMap.isTexture&&(i.displacementMap=this.displacementMap.toJSON(e).uuid,i.displacementScale=this.displacementScale,i.displacementBias=this.displacementBias),this.roughnessMap&&this.roughnessMap.isTexture&&(i.roughnessMap=this.roughnessMap.toJSON(e).uuid),this.metalnessMap&&this.metalnessMap.isTexture&&(i.metalnessMap=this.metalnessMap.toJSON(e).uuid),this.emissiveMap&&this.emissiveMap.isTexture&&(i.emissiveMap=this.emissiveMap.toJSON(e).uuid),this.specularMap&&this.specularMap.isTexture&&(i.specularMap=this.specularMap.toJSON(e).uuid),this.specularIntensityMap&&this.specularIntensityMap.isTexture&&(i.specularIntensityMap=this.specularIntensityMap.toJSON(e).uuid),this.specularColorMap&&this.specularColorMap.isTexture&&(i.specularColorMap=this.specularColorMap.toJSON(e).uuid),this.envMap&&this.envMap.isTexture&&(i.envMap=this.envMap.toJSON(e).uuid,this.combine!==void 0&&(i.combine=this.combine)),this.envMapRotation!==void 0&&(i.envMapRotation=this.envMapRotation.toArray()),this.envMapIntensity!==void 0&&(i.envMapIntensity=this.envMapIntensity),this.reflectivity!==void 0&&(i.reflectivity=this.reflectivity),this.refractionRatio!==void 0&&(i.refractionRatio=this.refractionRatio),this.gradientMap&&this.gradientMap.isTexture&&(i.gradientMap=this.gradientMap.toJSON(e).uuid),this.transmission!==void 0&&(i.transmission=this.transmission),this.transmissionMap&&this.transmissionMap.isTexture&&(i.transmissionMap=this.transmissionMap.toJSON(e).uuid),this.thickness!==void 0&&(i.thickness=this.thickness),this.thicknessMap&&this.thicknessMap.isTexture&&(i.thicknessMap=this.thicknessMap.toJSON(e).uuid),this.attenuationDistance!==void 0&&(i.attenuationDistance=this.attenuationDistance),this.attenuationColor!==void 0&&(i.attenuationColor=this.attenuationColor.getHex()),this.size!==void 0&&(i.size=this.size),this.sizeAttenuation!==void 0&&(i.sizeAttenuation=this.sizeAttenuation),Array.isArray(this.clippingPlanes)&&this.clippingPlanes.length>0&&(i.clippingPlanes=this.clippingPlanes.map(a=>a.toJSON())),this.rotation!==void 0&&(i.rotation=this.rotation),this.depthPacking!==void 0&&(i.depthPacking=this.depthPacking),this.linewidth!==void 0&&(i.linewidth=this.linewidth),this.linecap!==void 0&&(i.linecap=this.linecap),this.linejoin!==void 0&&(i.linejoin=this.linejoin),this.dashSize!==void 0&&(i.dashSize=this.dashSize),this.gapSize!==void 0&&(i.gapSize=this.gapSize),this.scale!==void 0&&(i.scale=this.scale),this.wireframe!==void 0&&(i.wireframe=this.wireframe),this.wireframeLinewidth!==void 0&&(i.wireframeLinewidth=this.wireframeLinewidth),this.wireframeLinecap!==void 0&&(i.wireframeLinecap=this.wireframeLinecap),this.wireframeLinejoin!==void 0&&(i.wireframeLinejoin=this.wireframeLinejoin),this.flatShading!==void 0&&(i.flatShading=this.flatShading),this.fog!==void 0&&(i.fog=this.fog),Object.keys(this.userData).length>0&&(i.userData=this.userData);function r(a){let n=[];for(let s in a){let o=a[s];delete o.metadata,n.push(o)}return n}if(t){let a=r(e.textures),n=r(e.images);a.length>0&&(i.textures=a),n.length>0&&(i.images=n)}return i}fromJSON(e,t){if(e.uuid!==void 0&&(this.uuid=e.uuid),e.name!==void 0&&(this.name=e.name),e.color!==void 0&&this.color!==void 0&&this.color.setHex(e.color),e.roughness!==void 0&&(this.roughness=e.roughness),e.metalness!==void 0&&(this.metalness=e.metalness),e.sheen!==void 0&&(this.sheen=e.sheen),e.sheenColor!==void 0&&(this.sheenColor=new Ke().setHex(e.sheenColor)),e.sheenRoughness!==void 0&&(this.sheenRoughness=e.sheenRoughness),e.emissive!==void 0&&this.emissive!==void 0&&this.emissive.setHex(e.emissive),e.specular!==void 0&&this.specular!==void 0&&this.specular.setHex(e.specular),e.specularIntensity!==void 0&&(this.specularIntensity=e.specularIntensity),e.specularColor!==void 0&&this.specularColor!==void 0&&this.specularColor.setHex(e.specularColor),e.shininess!==void 0&&(this.shininess=e.shininess),e.clearcoat!==void 0&&(this.clearcoat=e.clearcoat),e.clearcoatRoughness!==void 0&&(this.clearcoatRoughness=e.clearcoatRoughness),e.dispersion!==void 0&&(this.dispersion=e.dispersion),e.retroreflectivity!==void 0&&(this.retroreflectivity=e.retroreflectivity),e.iridescence!==void 0&&(this.iridescence=e.iridescence),e.iridescenceIOR!==void 0&&(this.iridescenceIOR=e.iridescenceIOR),e.iridescenceThicknessRange!==void 0&&(this.iridescenceThicknessRange=e.iridescenceThicknessRange),e.transmission!==void 0&&(this.transmission=e.transmission),e.thickness!==void 0&&(this.thickness=e.thickness),e.attenuationDistance!==void 0&&(this.attenuationDistance=e.attenuationDistance),e.attenuationColor!==void 0&&this.attenuationColor!==void 0&&this.attenuationColor.setHex(e.attenuationColor),e.anisotropy!==void 0&&(this.anisotropy=e.anisotropy),e.anisotropyRotation!==void 0&&(this.anisotropyRotation=e.anisotropyRotation),e.fog!==void 0&&(this.fog=e.fog),e.flatShading!==void 0&&(this.flatShading=e.flatShading),e.blending!==void 0&&(this.blending=e.blending),e.combine!==void 0&&(this.combine=e.combine),e.side!==void 0&&(this.side=e.side),e.shadowSide!==void 0&&(this.shadowSide=e.shadowSide),e.opacity!==void 0&&(this.opacity=e.opacity),e.transparent!==void 0&&(this.transparent=e.transparent),e.alphaTest!==void 0&&(this.alphaTest=e.alphaTest),e.alphaHash!==void 0&&(this.alphaHash=e.alphaHash),e.depthFunc!==void 0&&(this.depthFunc=e.depthFunc),e.depthTest!==void 0&&(this.depthTest=e.depthTest),e.depthWrite!==void 0&&(this.depthWrite=e.depthWrite),e.colorWrite!==void 0&&(this.colorWrite=e.colorWrite),e.clippingPlanes!==void 0&&(this.clippingPlanes=e.clippingPlanes.map(i=>new Ji().fromJSON(i))),e.clipIntersection!==void 0&&(this.clipIntersection=e.clipIntersection),e.clipShadows!==void 0&&(this.clipShadows=e.clipShadows),e.depthPacking!==void 0&&(this.depthPacking=e.depthPacking),e.blendSrc!==void 0&&(this.blendSrc=e.blendSrc),e.blendDst!==void 0&&(this.blendDst=e.blendDst),e.blendEquation!==void 0&&(this.blendEquation=e.blendEquation),e.blendSrcAlpha!==void 0&&(this.blendSrcAlpha=e.blendSrcAlpha),e.blendDstAlpha!==void 0&&(this.blendDstAlpha=e.blendDstAlpha),e.blendEquationAlpha!==void 0&&(this.blendEquationAlpha=e.blendEquationAlpha),e.blendColor!==void 0&&this.blendColor!==void 0&&this.blendColor.setHex(e.blendColor),e.blendAlpha!==void 0&&(this.blendAlpha=e.blendAlpha),e.stencilWriteMask!==void 0&&(this.stencilWriteMask=e.stencilWriteMask),e.stencilFunc!==void 0&&(this.stencilFunc=e.stencilFunc),e.stencilRef!==void 0&&(this.stencilRef=e.stencilRef),e.stencilFuncMask!==void 0&&(this.stencilFuncMask=e.stencilFuncMask),e.stencilFail!==void 0&&(this.stencilFail=e.stencilFail),e.stencilZFail!==void 0&&(this.stencilZFail=e.stencilZFail),e.stencilZPass!==void 0&&(this.stencilZPass=e.stencilZPass),e.stencilWrite!==void 0&&(this.stencilWrite=e.stencilWrite),e.wireframe!==void 0&&(this.wireframe=e.wireframe),e.wireframeLinewidth!==void 0&&(this.wireframeLinewidth=e.wireframeLinewidth),e.wireframeLinecap!==void 0&&(this.wireframeLinecap=e.wireframeLinecap),e.wireframeLinejoin!==void 0&&(this.wireframeLinejoin=e.wireframeLinejoin),e.rotation!==void 0&&(this.rotation=e.rotation),e.linewidth!==void 0&&(this.linewidth=e.linewidth),e.linecap!==void 0&&(this.linecap=e.linecap),e.linejoin!==void 0&&(this.linejoin=e.linejoin),e.dashSize!==void 0&&(this.dashSize=e.dashSize),e.gapSize!==void 0&&(this.gapSize=e.gapSize),e.scale!==void 0&&(this.scale=e.scale),e.polygonOffset!==void 0&&(this.polygonOffset=e.polygonOffset),e.polygonOffsetFactor!==void 0&&(this.polygonOffsetFactor=e.polygonOffsetFactor),e.polygonOffsetUnits!==void 0&&(this.polygonOffsetUnits=e.polygonOffsetUnits),e.dithering!==void 0&&(this.dithering=e.dithering),e.alphaToCoverage!==void 0&&(this.alphaToCoverage=e.alphaToCoverage),e.premultipliedAlpha!==void 0&&(this.premultipliedAlpha=e.premultipliedAlpha),e.forceSinglePass!==void 0&&(this.forceSinglePass=e.forceSinglePass),e.allowOverride!==void 0&&(this.allowOverride=e.allowOverride),e.visible!==void 0&&(this.visible=e.visible),e.toneMapped!==void 0&&(this.toneMapped=e.toneMapped),e.userData!==void 0&&(this.userData=e.userData),e.vertexColors!==void 0&&(typeof e.vertexColors=="number"?this.vertexColors=e.vertexColors>0:this.vertexColors=e.vertexColors),e.size!==void 0&&(this.size=e.size),e.sizeAttenuation!==void 0&&(this.sizeAttenuation=e.sizeAttenuation),e.map!==void 0&&(this.map=t[e.map]||null),e.matcap!==void 0&&(this.matcap=t[e.matcap]||null),e.alphaMap!==void 0&&(this.alphaMap=t[e.alphaMap]||null),e.bumpMap!==void 0&&(this.bumpMap=t[e.bumpMap]||null),e.bumpScale!==void 0&&(this.bumpScale=e.bumpScale),e.normalMap!==void 0&&(this.normalMap=t[e.normalMap]||null),e.normalMapType!==void 0&&(this.normalMapType=e.normalMapType),e.normalScale!==void 0){let i=e.normalScale;Array.isArray(i)===!1&&(i=[i,i]),this.normalScale=new _e().fromArray(i)}return e.displacementMap!==void 0&&(this.displacementMap=t[e.displacementMap]||null),e.displacementScale!==void 0&&(this.displacementScale=e.displacementScale),e.displacementBias!==void 0&&(this.displacementBias=e.displacementBias),e.roughnessMap!==void 0&&(this.roughnessMap=t[e.roughnessMap]||null),e.metalnessMap!==void 0&&(this.metalnessMap=t[e.metalnessMap]||null),e.emissiveMap!==void 0&&(this.emissiveMap=t[e.emissiveMap]||null),e.emissiveIntensity!==void 0&&(this.emissiveIntensity=e.emissiveIntensity),e.specularMap!==void 0&&(this.specularMap=t[e.specularMap]||null),e.specularIntensityMap!==void 0&&(this.specularIntensityMap=t[e.specularIntensityMap]||null),e.specularColorMap!==void 0&&(this.specularColorMap=t[e.specularColorMap]||null),e.envMap!==void 0&&(this.envMap=t[e.envMap]||null),e.envMapRotation!==void 0&&this.envMapRotation.fromArray(e.envMapRotation),e.envMapIntensity!==void 0&&(this.envMapIntensity=e.envMapIntensity),e.reflectivity!==void 0&&(this.reflectivity=e.reflectivity),e.refractionRatio!==void 0&&(this.refractionRatio=e.refractionRatio),e.lightMap!==void 0&&(this.lightMap=t[e.lightMap]||null),e.lightMapIntensity!==void 0&&(this.lightMapIntensity=e.lightMapIntensity),e.aoMap!==void 0&&(this.aoMap=t[e.aoMap]||null),e.aoMapIntensity!==void 0&&(this.aoMapIntensity=e.aoMapIntensity),e.gradientMap!==void 0&&(this.gradientMap=t[e.gradientMap]||null),e.clearcoatMap!==void 0&&(this.clearcoatMap=t[e.clearcoatMap]||null),e.clearcoatRoughnessMap!==void 0&&(this.clearcoatRoughnessMap=t[e.clearcoatRoughnessMap]||null),e.clearcoatNormalMap!==void 0&&(this.clearcoatNormalMap=t[e.clearcoatNormalMap]||null),e.clearcoatNormalScale!==void 0&&(this.clearcoatNormalScale=new _e().fromArray(e.clearcoatNormalScale)),e.iridescenceMap!==void 0&&(this.iridescenceMap=t[e.iridescenceMap]||null),e.iridescenceThicknessMap!==void 0&&(this.iridescenceThicknessMap=t[e.iridescenceThicknessMap]||null),e.transmissionMap!==void 0&&(this.transmissionMap=t[e.transmissionMap]||null),e.thicknessMap!==void 0&&(this.thicknessMap=t[e.thicknessMap]||null),e.anisotropyMap!==void 0&&(this.anisotropyMap=t[e.anisotropyMap]||null),e.sheenColorMap!==void 0&&(this.sheenColorMap=t[e.sheenColorMap]||null),e.sheenRoughnessMap!==void 0&&(this.sheenRoughnessMap=t[e.sheenRoughnessMap]||null),this}clone(){return new this.constructor().copy(this)}copy(e){this.name=e.name,this.blending=e.blending,this.side=e.side,this.vertexColors=e.vertexColors,this.opacity=e.opacity,this.transparent=e.transparent,this.blendSrc=e.blendSrc,this.blendDst=e.blendDst,this.blendEquation=e.blendEquation,this.blendSrcAlpha=e.blendSrcAlpha,this.blendDstAlpha=e.blendDstAlpha,this.blendEquationAlpha=e.blendEquationAlpha,this.blendColor.copy(e.blendColor),this.blendAlpha=e.blendAlpha,this.depthFunc=e.depthFunc,this.depthTest=e.depthTest,this.depthWrite=e.depthWrite,this.stencilWriteMask=e.stencilWriteMask,this.stencilFunc=e.stencilFunc,this.stencilRef=e.stencilRef,this.stencilFuncMask=e.stencilFuncMask,this.stencilFail=e.stencilFail,this.stencilZFail=e.stencilZFail,this.stencilZPass=e.stencilZPass,this.stencilWrite=e.stencilWrite;let t=e.clippingPlanes,i=null;if(t!==null){let r=t.length;i=new Array(r);for(let a=0;a!==r;++a)i[a]=t[a].clone()}return this.clippingPlanes=i,this.clipIntersection=e.clipIntersection,this.clipShadows=e.clipShadows,this.shadowSide=e.shadowSide,this.colorWrite=e.colorWrite,this.precision=e.precision,this.polygonOffset=e.polygonOffset,this.polygonOffsetFactor=e.polygonOffsetFactor,this.polygonOffsetUnits=e.polygonOffsetUnits,this.dithering=e.dithering,this.alphaTest=e.alphaTest,this.alphaHash=e.alphaHash,this.alphaToCoverage=e.alphaToCoverage,this.premultipliedAlpha=e.premultipliedAlpha,this.forceSinglePass=e.forceSinglePass,this.allowOverride=e.allowOverride,this.visible=e.visible,this.toneMapped=e.toneMapped,this.userData=JSON.parse(JSON.stringify(e.userData)),this}dispose(){this.dispatchEvent({type:"dispose"})}set needsUpdate(e){e===!0&&this.version++}},Oi=new F,es=new F,za=new F,Ha=new F,mh=class{constructor(e=new F,t=new F(0,0,-1)){this.origin=e,this.direction=t}set(e,t){return this.origin.copy(e),this.direction.copy(t),this}copy(e){return this.origin.copy(e.origin),this.direction.copy(e.direction),this}at(e,t){return t.copy(this.origin).addScaledVector(this.direction,e)}lookAt(e){return this.direction.copy(e).sub(this.origin).normalize(),this}recast(e){return this.origin.copy(this.at(e,Oi)),this}closestPointToPoint(e,t){t.subVectors(e,this.origin);let i=t.dot(this.direction);return i<0?t.copy(this.origin):t.copy(this.origin).addScaledVector(this.direction,i)}distanceToPoint(e){return Math.sqrt(this.distanceSqToPoint(e))}distanceSqToPoint(e){let t=Oi.subVectors(e,this.origin).dot(this.direction);return t<0?this.origin.distanceToSquared(e):(Oi.copy(this.origin).addScaledVector(this.direction,t),Oi.distanceToSquared(e))}distanceSqToSegment(e,t,i,r){es.copy(e).add(t).multiplyScalar(.5),za.copy(t).sub(e).normalize(),Ha.copy(this.origin).sub(es);let a=e.distanceTo(t)*.5,n=-this.direction.dot(za),s=Ha.dot(this.direction),o=-Ha.dot(za),l=Ha.lengthSq(),h=Math.abs(1-n*n),u,p,c,f;if(h>0)if(u=n*o-s,p=n*s-o,f=a*h,u>=0)if(p>=-f)if(p<=f){let _=1/h;u*=_,p*=_,c=u*(u+n*p+2*s)+p*(n*u+p+2*o)+l}else p=a,u=Math.max(0,-(n*p+s)),c=-u*u+p*(p+2*o)+l;else p=-a,u=Math.max(0,-(n*p+s)),c=-u*u+p*(p+2*o)+l;else p<=-f?(u=Math.max(0,-(-n*a+s)),p=u>0?-a:Math.min(Math.max(-a,-o),a),c=-u*u+p*(p+2*o)+l):p<=f?(u=0,p=Math.min(Math.max(-a,-o),a),c=p*(p+2*o)+l):(u=Math.max(0,-(n*a+s)),p=u>0?a:Math.min(Math.max(-a,-o),a),c=-u*u+p*(p+2*o)+l);else p=n>0?-a:a,u=Math.max(0,-(n*p+s)),c=-u*u+p*(p+2*o)+l;return i&&i.copy(this.origin).addScaledVector(this.direction,u),r&&r.copy(es).addScaledVector(za,p),c}intersectSphere(e,t){if(e.radius<0)return null;Oi.subVectors(e.center,this.origin);let i=Oi.dot(this.direction),r=Oi.dot(Oi)-i*i,a=e.radius*e.radius;if(r>a)return null;let n=Math.sqrt(a-r),s=i-n,o=i+n;return o<0?null:s<0?this.at(o,t):this.at(s,t)}intersectsSphere(e){return e.radius<0?!1:this.distanceSqToPoint(e.center)<=e.radius*e.radius}distanceToPlane(e){let t=e.normal.dot(this.direction);if(t===0)return e.distanceToPoint(this.origin)===0?0:null;let i=-(this.origin.dot(e.normal)+e.constant)/t;return i>=0?i:null}intersectPlane(e,t){let i=this.distanceToPlane(e);return i===null?null:this.at(i,t)}intersectsPlane(e){let t=e.distanceToPoint(this.origin);return t===0||e.normal.dot(this.direction)*t<0}intersectBox(e,t){let i,r,a,n,s,o,l=1/this.direction.x,h=1/this.direction.y,u=1/this.direction.z,p=this.origin;return l>=0?(i=(e.min.x-p.x)*l,r=(e.max.x-p.x)*l):(i=(e.max.x-p.x)*l,r=(e.min.x-p.x)*l),h>=0?(a=(e.min.y-p.y)*h,n=(e.max.y-p.y)*h):(a=(e.max.y-p.y)*h,n=(e.min.y-p.y)*h),i>n||a>r||((a>i||isNaN(i))&&(i=a),(n<r||isNaN(r))&&(r=n),u>=0?(s=(e.min.z-p.z)*u,o=(e.max.z-p.z)*u):(s=(e.max.z-p.z)*u,o=(e.min.z-p.z)*u),i>o||s>r)||((s>i||i!==i)&&(i=s),(o<r||r!==r)&&(r=o),r<0)?null:this.at(i>=0?i:r,t)}intersectsBox(e){return this.intersectBox(e,Oi)!==null}intersectTriangle(e,t,i,r,a){let n=this.origin,s=this.direction,o=s.x,l=s.y,h=s.z,u=e.x-n.x,p=e.y-n.y,c=e.z-n.z,f=t.x-n.x,_=t.y-n.y,M=t.z-n.z,A=i.x-n.x,d=i.y-n.y,T=i.z-n.z,w=Math.abs(o),x=Math.abs(l),E=Math.abs(h),b,C,m,S,z,L,I,Q,D,O,Z,k;if(w>=x&&w>=E?(m=o,L=u,D=f,k=A,o>=0?(b=l,C=h,S=p,z=c,I=_,Q=M,O=d,Z=T):(b=h,C=l,S=c,z=p,I=M,Q=_,O=T,Z=d)):x>=E?(m=l,L=p,D=_,k=d,l>=0?(b=h,C=o,S=c,z=u,I=M,Q=f,O=T,Z=A):(b=o,C=h,S=u,z=c,I=f,Q=M,O=A,Z=T)):(m=h,L=c,D=M,k=T,h>=0?(b=o,C=l,S=u,z=p,I=f,Q=_,O=A,Z=d):(b=l,C=o,S=p,z=u,I=_,Q=f,O=d,Z=A)),m===0)return null;let de=b/m,X=C/m,q=1/m,re=S-de*L,ke=z-X*L,Ne=I-de*D,mt=Q-X*D,Ye=O-de*k,j=Z-X*k,ae=Ye*mt-j*Ne,J=re*j-ke*Ye,Te=Ne*ke-mt*re;if(r){if(ae<0||J<0||Te<0)return null}else if((ae<0||J<0||Te<0)&&(ae>0||J>0||Te>0))return null;let Fe=ae+J+Te;if(Fe===0)return null;let ge=q*(ae*L+J*D+Te*k);return(Fe>0?ge<0:ge>0)?null:this.at(ge/Fe,a)}applyMatrix4(e){return this.origin.applyMatrix4(e),this.direction.transformDirection(e),this}equals(e){return e.origin.equals(this.origin)&&e.direction.equals(this.direction)}clone(){return new this.constructor().copy(this)}},va=class extends Ea{constructor(e){super(),this.isMeshBasicMaterial=!0,this.type="MeshBasicMaterial",this.color=new Ke(16777215),this.map=null,this.lightMap=null,this.lightMapIntensity=1,this.aoMap=null,this.aoMapIntensity=1,this.specularMap=null,this.alphaMap=null,this.envMap=null,this.envMapRotation=new Hr,this.combine=Vl,this.reflectivity=1,this.refractionRatio=.98,this.wireframe=!1,this.wireframeLinewidth=1,this.wireframeLinecap="round",this.wireframeLinejoin="round",this.fog=!0,this.setValues(e)}copy(e){return super.copy(e),this.color.copy(e.color),this.map=e.map,this.lightMap=e.lightMap,this.lightMapIntensity=e.lightMapIntensity,this.aoMap=e.aoMap,this.aoMapIntensity=e.aoMapIntensity,this.specularMap=e.specularMap,this.alphaMap=e.alphaMap,this.envMap=e.envMap,this.envMapRotation.copy(e.envMapRotation),this.combine=e.combine,this.reflectivity=e.reflectivity,this.refractionRatio=e.refractionRatio,this.wireframe=e.wireframe,this.wireframeLinewidth=e.wireframeLinewidth,this.wireframeLinecap=e.wireframeLinecap,this.wireframeLinejoin=e.wireframeLinejoin,this.fog=e.fog,this}},Jo=new xt,er=new mh,Ga=new ya,Zo=new F,Va=new F,ka=new F,Wa=new F,ts=new F,Qa=new F,Ko=new F,Xa=new F,It=class extends oi{constructor(e=new Jt,t=new va){super(),this.isMesh=!0,this.type="Mesh",this.geometry=e,this.material=t,this.morphTargetDictionary=void 0,this.morphTargetInfluences=void 0,this.count=1,this.updateMorphTargets()}copy(e,t){return super.copy(e,t),e.morphTargetInfluences!==void 0&&(this.morphTargetInfluences=e.morphTargetInfluences.slice()),e.morphTargetDictionary!==void 0&&(this.morphTargetDictionary=Object.assign({},e.morphTargetDictionary)),this.material=Array.isArray(e.material)?e.material.slice():e.material,this.geometry=e.geometry,this}updateMorphTargets(){let e=this.geometry.morphAttributes,t=Object.keys(e);if(t.length>0){let i=e[t[0]];if(i!==void 0){this.morphTargetInfluences=[],this.morphTargetDictionary={};for(let r=0,a=i.length;r<a;r++){let n=i[r].name||String(r);this.morphTargetInfluences.push(0),this.morphTargetDictionary[n]=r}}}}getVertexPosition(e,t){let i=this.geometry,r=i.attributes.position,a=i.morphAttributes.position,n=i.morphTargetsRelative;t.fromBufferAttribute(r,e);let s=this.morphTargetInfluences;if(a&&s){Qa.set(0,0,0);for(let o=0,l=a.length;o<l;o++){let h=s[o],u=a[o];h!==0&&(ts.fromBufferAttribute(u,e),n?Qa.addScaledVector(ts,h):Qa.addScaledVector(ts.sub(t),h))}t.add(Qa)}return t}intersectsFrustum(e){return e.intersectsObject(this)}raycast(e,t){let i=this.geometry,r=this.material,a=this.matrixWorld;r!==void 0&&(i.boundingSphere===null&&i.computeBoundingSphere(),Ga.copy(i.boundingSphere),Ga.applyMatrix4(a),er.copy(e.ray).recast(e.near),!(Ga.containsPoint(er.origin)===!1&&(er.intersectSphere(Ga,Zo)===null||er.origin.distanceToSquared(Zo)>(e.far-e.near)**2))&&(Jo.copy(a).invert(),er.copy(e.ray).applyMatrix4(Jo),!(i.boundingBox!==null&&er.intersectsBox(i.boundingBox)===!1)&&this._computeIntersections(e,t,er)))}_computeIntersections(e,t,i){let r,a=this.geometry,n=this.material,s=a.index,o=a.attributes.position,l=a.attributes.uv,h=a.attributes.uv1,u=a.attributes.normal,p=a.groups,c=a.drawRange;if(s!==null)if(Array.isArray(n))for(let f=0,_=p.length;f<_;f++){let M=p[f],A=n[M.materialIndex],d=Math.max(M.start,c.start),T=Math.min(s.count,Math.min(M.start+M.count,c.start+c.count));for(let w=d,x=T;w<x;w+=3){let E=s.getX(w),b=s.getX(w+1),C=s.getX(w+2);r=ja(this,A,e,i,l,h,u,E,b,C),r&&(r.faceIndex=Math.floor(w/3),r.face.materialIndex=M.materialIndex,t.push(r))}}else{let f=Math.max(0,c.start),_=Math.min(s.count,c.start+c.count);for(let M=f,A=_;M<A;M+=3){let d=s.getX(M),T=s.getX(M+1),w=s.getX(M+2);r=ja(this,n,e,i,l,h,u,d,T,w),r&&(r.faceIndex=Math.floor(M/3),t.push(r))}}else if(o!==void 0)if(Array.isArray(n))for(let f=0,_=p.length;f<_;f++){let M=p[f],A=n[M.materialIndex],d=Math.max(M.start,c.start),T=Math.min(o.count,Math.min(M.start+M.count,c.start+c.count));for(let w=d,x=T;w<x;w+=3){let E=w,b=w+1,C=w+2;r=ja(this,A,e,i,l,h,u,E,b,C),r&&(r.faceIndex=Math.floor(w/3),r.face.materialIndex=M.materialIndex,t.push(r))}}else{let f=Math.max(0,c.start),_=Math.min(o.count,c.start+c.count);for(let M=f,A=_;M<A;M+=3){let d=M,T=M+1,w=M+2;r=ja(this,n,e,i,l,h,u,d,T,w),r&&(r.faceIndex=Math.floor(M/3),t.push(r))}}}};function ru(e,t,i,r,a,n,s,o){let l;if(t.side===Xt?l=r.intersectTriangle(s,n,a,!0,o):l=r.intersectTriangle(a,n,s,t.side===hr,o),l===null)return null;Xa.copy(o),Xa.applyMatrix4(e.matrixWorld);let h=i.ray.origin.distanceTo(Xa);return h<i.near||h>i.far?null:{distance:h,point:Xa.clone(),object:e}}function ja(e,t,i,r,a,n,s,o,l,h){e.getVertexPosition(o,Va),e.getVertexPosition(l,ka),e.getVertexPosition(h,Wa);let u=ru(e,t,i,r,Va,ka,Wa,Ko);if(u){let p=new F;qr.getBarycoord(Ko,Va,ka,Wa,p),a&&(u.uv=qr.getInterpolatedAttribute(a,o,l,h,p,new _e)),n&&(u.uv1=qr.getInterpolatedAttribute(n,o,l,h,p,new _e)),s&&(u.normal=qr.getInterpolatedAttribute(s,o,l,h,p,new F),u.normal.dot(r.direction)>0&&u.normal.multiplyScalar(-1));let c={a:o,b:l,c:h,normal:new F,materialIndex:0};qr.getNormal(Va,ka,Wa,c.normal),u.face=c,u.barycoord=p}return u}var gh=class extends li{constructor(e=null,t=1,i=1,r,a,n,s,o,l=Ft,h=Ft,u,p){super(null,n,s,o,l,h,r,a,u,p),this.isDataTexture=!0,this.image={data:e,width:t,height:i},this.generateMipmaps=!1,this.flipY=!1,this.unpackAlignment=1}},yn=class extends wi{constructor(e,t,i,r=1){super(e,t,i),this.isInstancedBufferAttribute=!0,this.meshPerAttribute=r}copy(e){return super.copy(e),this.meshPerAttribute=e.meshPerAttribute,this}toJSON(){let e=super.toJSON();return e.meshPerAttribute=this.meshPerAttribute,e.isInstancedBufferAttribute=!0,e}},wr=new xt,$o=new xt,Ya=[],el=new fr,au=new xt,$r=new It,ea=new ya,tl=class extends It{constructor(e,t,i){super(e,t),this.isInstancedMesh=!0,this.instanceMatrix=new yn(new Float32Array(i*16),16),this.instanceColor=null,this.morphTexture=null,this.count=i,this.boundingBox=null,this.boundingSphere=null;for(let r=0;r<i;r++)this.setMatrixAt(r,au)}computeBoundingBox(){let e=this.geometry,t=this.count;this.boundingBox===null&&(this.boundingBox=new fr),e.boundingBox===null&&e.computeBoundingBox(),this.boundingBox.makeEmpty();for(let i=0;i<t;i++)this.getMatrixAt(i,wr),el.copy(e.boundingBox).applyMatrix4(wr),this.boundingBox.union(el)}computeBoundingSphere(){let e=this.geometry,t=this.count;this.boundingSphere===null&&(this.boundingSphere=new ya),e.boundingSphere===null&&e.computeBoundingSphere(),this.boundingSphere.makeEmpty();for(let i=0;i<t;i++)this.getMatrixAt(i,wr),ea.copy(e.boundingSphere).applyMatrix4(wr),this.boundingSphere.union(ea)}copy(e,t){return super.copy(e,t),this.instanceMatrix.copy(e.instanceMatrix),e.morphTexture!==null&&(this.morphTexture=e.morphTexture.clone()),e.instanceColor!==null&&(this.instanceColor=e.instanceColor.clone()),this.count=e.count,e.boundingBox!==null&&(this.boundingBox=e.boundingBox.clone()),e.boundingSphere!==null&&(this.boundingSphere=e.boundingSphere.clone()),this}getColorAt(e,t){return this.instanceColor===null?t.setRGB(1,1,1):t.fromArray(this.instanceColor.array,e*3)}getMatrixAt(e,t){return t.fromArray(this.instanceMatrix.array,e*16)}getMorphAt(e,t){let i=t.morphTargetInfluences,r=this.morphTexture.source.data.data,a=i.length+1,n=e*a+1;for(let s=0;s<i.length;s++)i[s]=r[n+s]}raycast(e,t){let i=this.matrixWorld,r=this.count;if($r.geometry=this.geometry,$r.material=this.material,$r.material!==void 0&&(this.boundingSphere===null&&this.computeBoundingSphere(),ea.copy(this.boundingSphere),ea.applyMatrix4(i),e.ray.intersectsSphere(ea)!==!1))for(let a=0;a<r;a++){this.getMatrixAt(a,wr),$o.multiplyMatrices(i,wr),$r.matrixWorld=$o,$r.raycast(e,Ya);for(let n=0,s=Ya.length;n<s;n++){let o=Ya[n];o.instanceId=a,o.object=this,t.push(o)}Ya.length=0}}setColorAt(e,t){return this.instanceColor===null&&(this.instanceColor=new yn(new Float32Array(this.instanceMatrix.count*3).fill(1),3)),t.toArray(this.instanceColor.array,e*3),this}setMatrixAt(e,t){return t.toArray(this.instanceMatrix.array,e*16),this}setMorphAt(e,t){let i=t.morphTargetInfluences,r=i.length+1;this.morphTexture===null&&(this.morphTexture=new gh(new Float32Array(r*this.count),r,this.count,fo,Ai));let a=this.morphTexture.source.data.data,n=0;for(let l=0;l<i.length;l++)n+=i[l];let s=this.geometry.morphTargetsRelative?1:1-n,o=r*e;return a[o]=s,a.set(i,o+1),this}updateMorphTargets(){}dispose(){super.dispose(),this.morphTexture!==null&&(this.morphTexture.dispose(),this.morphTexture=null)}},tr=new ya,nu=new _e(.5,.5),qa=new F,xo=class{constructor(e=new Ji,t=new Ji,i=new Ji,r=new Ji,a=new Ji,n=new Ji){this.planes=[e,t,i,r,a,n]}set(e,t,i,r,a,n){let s=this.planes;return s[0].copy(e),s[1].copy(t),s[2].copy(i),s[3].copy(r),s[4].copy(a),s[5].copy(n),this}copy(e){let t=this.planes;for(let i=0;i<6;i++)t[i].copy(e.planes[i]);return this}setFromProjectionMatrix(e,t=Ti,i=!1){let r=this.planes,a=e.elements,n=a[0],s=a[1],o=a[2],l=a[3],h=a[4],u=a[5],p=a[6],c=a[7],f=a[8],_=a[9],M=a[10],A=a[11],d=a[12],T=a[13],w=a[14],x=a[15];if(r[0].setComponents(l-n,c-h,A-f,x-d).normalize(),r[1].setComponents(l+n,c+h,A+f,x+d).normalize(),r[2].setComponents(l+s,c+u,A+_,x+T).normalize(),r[3].setComponents(l-s,c-u,A-_,x-T).normalize(),i)r[4].setComponents(o,p,M,w).normalize(),r[5].setComponents(l-o,c-p,A-M,x-w).normalize();else if(r[4].setComponents(l-o,c-p,A-M,x-w).normalize(),t===Ti)r[5].setComponents(l+o,c+p,A+M,x+w).normalize();else if(t===ga)r[5].setComponents(o,p,M,w).normalize();else throw new Error("THREE.Frustum.setFromProjectionMatrix(): Invalid coordinate system: "+t);return this}intersectsObject(e){if(e.boundingSphere!==void 0)e.boundingSphere===null&&e.computeBoundingSphere(),tr.copy(e.boundingSphere).applyMatrix4(e.matrixWorld);else{let t=e.geometry;t.boundingSphere===null&&t.computeBoundingSphere(),tr.copy(t.boundingSphere).applyMatrix4(e.matrixWorld)}return this.intersectsSphere(tr)}intersectsSprite(e){tr.center.set(0,0,0);let t=nu.distanceTo(e.center);return tr.radius=.7071067811865476+t,tr.applyMatrix4(e.matrixWorld),this.intersectsSphere(tr)}intersectsSphere(e){let t=this.planes,i=e.center,r=-e.radius;for(let a=0;a<6;a++)if(t[a].distanceToPoint(i)<r)return!1;return!0}intersectsBox(e){let t=this.planes;for(let i=0;i<6;i++){let r=t[i];if(qa.x=r.normal.x>0?e.max.x:e.min.x,qa.y=r.normal.y>0?e.max.y:e.min.y,qa.z=r.normal.z>0?e.max.z:e.min.z,r.distanceToPoint(qa)<0)return!1}return!0}containsPoint(e){let t=this.planes;for(let i=0;i<6;i++)if(t[i].distanceToPoint(e)<0)return!1;return!0}clone(){return new this.constructor().copy(this)}},vh=class extends li{constructor(e=[],t=cr,i,r,a,n,s,o,l,h){super(e,t,i,r,a,n,s,o,l,h),this.isCubeTexture=!0,this.flipY=!1}get images(){return this.image}set images(e){this.image=e}},il=class extends li{constructor(e,t,i,r,a,n,s,o,l){super(e,t,i,r,a,n,s,o,l),this.isCanvasTexture=!0,this.needsUpdate=!0}},_a=class extends li{constructor(e,t,i=Ci,r,a,n,s=Ft,o=Ft,l,h=ki,u=1){if(h!==ki&&h!==lr)throw new Error("THREE.DepthTexture: format must be either THREE.DepthFormat or THREE.DepthStencilFormat");let p={width:e,height:t,depth:u};super(p,r,a,n,s,o,h,i,l),this.isDepthTexture=!0,this.flipY=!1,this.generateMipmaps=!1,this.compareFunction=null}copy(e){return super.copy(e),this.source=new Mo(Object.assign({},e.image)),this.compareFunction=e.compareFunction,this}toJSON(e){let t=super.toJSON(e);return t.compareFunction=this.compareFunction,t}},su=class extends _a{constructor(e,t=Ci,i=cr,r,a,n=Ft,s=Ft,o,l=ki){let h={width:e,height:e,depth:1},u=[h,h,h,h,h,h];super(e,e,t,i,r,a,n,s,o,l),this.image=u,this.isCubeDepthTexture=!0,this.isCubeTexture=!0}get images(){return this.image}set images(e){this.image=e}},_h=class extends li{constructor(e=null){super(),this.sourceTexture=e,this.isExternalTexture=!0}copy(e){return super.copy(e),this.sourceTexture=e.sourceTexture,this}},Ta=class Mh extends Jt{constructor(t=1,i=1,r=1,a=1,n=1,s=1){super(),this.type="BoxGeometry",this.parameters={width:t,height:i,depth:r,widthSegments:a,heightSegments:n,depthSegments:s};let o=this;a=Math.floor(a),n=Math.floor(n),s=Math.floor(s);let l=[],h=[],u=[],p=[],c=0,f=0;_("z","y","x",-1,-1,r,i,t,s,n,0),_("z","y","x",1,-1,r,i,-t,s,n,1),_("x","z","y",1,1,t,r,i,a,s,2),_("x","z","y",1,-1,t,r,-i,a,s,3),_("x","y","z",1,-1,t,i,r,a,n,4),_("x","y","z",-1,-1,t,i,-r,a,n,5),this.setIndex(l),this.setAttribute("position",new St(h,3)),this.setAttribute("normal",new St(u,3)),this.setAttribute("uv",new St(p,2));function _(M,A,d,T,w,x,E,b,C,m,S){let z=x/C,L=E/m,I=x/2,Q=E/2,D=b/2,O=C+1,Z=m+1,k=0,de=0,X=new F;for(let q=0;q<Z;q++){let re=q*L-Q;for(let ke=0;ke<O;ke++){let Ne=ke*z-I;X[M]=Ne*T,X[A]=re*w,X[d]=D,h.push(X.x,X.y,X.z),X[M]=0,X[A]=0,X[d]=b>0?1:-1,u.push(X.x,X.y,X.z),p.push(ke/C),p.push(1-q/m),k+=1}}for(let q=0;q<m;q++)for(let re=0;re<C;re++){let ke=c+re+O*q,Ne=c+re+O*(q+1),mt=c+(re+1)+O*(q+1),Ye=c+(re+1)+O*q;l.push(ke,Ne,Ye),l.push(Ne,mt,Ye),de+=6}o.addGroup(f,de,S),f+=de,c+=k}}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Mh(t.width,t.height,t.depth,t.widthSegments,t.heightSegments,t.depthSegments)}},ou=class xh extends Jt{constructor(t=1,i=1,r=4,a=8,n=1){super(),this.type="CapsuleGeometry",this.parameters={radius:t,height:i,capSegments:r,radialSegments:a,heightSegments:n},i=Math.max(0,i),r=Math.max(1,Math.floor(r)),a=Math.max(3,Math.floor(a)),n=Math.max(1,Math.floor(n));let s=[],o=[],l=[],h=[],u=i/2,p=Math.PI/2*t,c=i,f=2*p+c,_=r*2+n,M=a+1,A=new F,d=new F;for(let T=0;T<=_;T++){let w=0,x=0,E=0,b=0;if(T<=r){let S=T/r,z=S*Math.PI/2;x=-u-t*Math.cos(z),E=t*Math.sin(z),b=-t*Math.cos(z),w=S*p}else if(T<=r+n){let S=(T-r)/n;x=-u+S*i,E=t,b=0,w=p+S*c}else{let S=(T-r-n)/r,z=S*Math.PI/2;x=u+t*Math.sin(z),E=t*Math.cos(z),b=t*Math.sin(z),w=p+c+S*p}let C=Math.max(0,Math.min(1,w/f)),m=0;T===0?m=.5/a:T===_&&(m=-.5/a);for(let S=0;S<=a;S++){let z=S/a,L=z*Math.PI*2,I=Math.sin(L),Q=Math.cos(L);d.x=-E*Q,d.y=x,d.z=E*I,o.push(d.x,d.y,d.z),A.set(-E*Q,b,E*I),A.normalize(),l.push(A.x,A.y,A.z),h.push(z+m,C)}if(T>0){let S=(T-1)*M;for(let z=0;z<a;z++){let L=S+z,I=S+z+1,Q=T*M+z,D=T*M+z+1;s.push(L,I,Q),s.push(I,D,Q)}}}this.setIndex(s),this.setAttribute("position",new St(o,3)),this.setAttribute("normal",new St(l,3)),this.setAttribute("uv",new St(h,2))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new xh(t.radius,t.height,t.capSegments,t.radialSegments,t.heightSegments)}},lu=class Sh extends Jt{constructor(t=1,i=1,r=1,a=32,n=1,s=!1,o=0,l=Math.PI*2){super(),this.type="CylinderGeometry",this.parameters={radiusTop:t,radiusBottom:i,height:r,radialSegments:a,heightSegments:n,openEnded:s,thetaStart:o,thetaLength:l};let h=this;a=Math.floor(a),n=Math.floor(n);let u=[],p=[],c=[],f=[],_=0,M=[],A=r/2,d=0;T(),s===!1&&(t>0&&w(!0),i>0&&w(!1)),this.setIndex(u),this.setAttribute("position",new St(p,3)),this.setAttribute("normal",new St(c,3)),this.setAttribute("uv",new St(f,2));function T(){let x=new F,E=new F,b=0,C=(i-t)/r;for(let m=0;m<=n;m++){let S=[],z=m/n,L=z*(i-t)+t;for(let I=0;I<=a;I++){let Q=I/a,D=Q*l+o,O=Math.sin(D),Z=Math.cos(D);E.x=L*O,E.y=-z*r+A,E.z=L*Z,p.push(E.x,E.y,E.z),x.set(O,C,Z).normalize(),c.push(x.x,x.y,x.z),f.push(Q,1-z),S.push(_++)}M.push(S)}for(let m=0;m<a;m++)for(let S=0;S<n;S++){let z=M[S][m],L=M[S+1][m],I=M[S+1][m+1],Q=M[S][m+1];(t>0||S!==0)&&(u.push(z,L,Q),b+=3),(i>0||S!==n-1)&&(u.push(L,I,Q),b+=3)}h.addGroup(d,b,0),d+=b}function w(x){let E=_,b=new _e,C=new F,m=0,S=x===!0?t:i,z=x===!0?1:-1;for(let I=1;I<=a;I++)p.push(0,A*z,0),c.push(0,z,0),f.push(.5,.5),_++;let L=_;for(let I=0;I<=a;I++){let Q=I/a*l+o,D=Math.cos(Q),O=Math.sin(Q);C.x=S*O,C.y=A*z,C.z=S*D,p.push(C.x,C.y,C.z),c.push(0,z,0),b.x=D*.5+.5,b.y=O*.5*z+.5,f.push(b.x,b.y),_++}for(let I=0;I<a;I++){let Q=E+I,D=L+I;x===!0?u.push(D,D+1,Q):u.push(D+1,D,Q),m+=3}h.addGroup(d,m,x===!0?1:2),d+=m}}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Sh(t.radiusTop,t.radiusBottom,t.height,t.radialSegments,t.heightSegments,t.openEnded,t.thetaStart,t.thetaLength)}},Di=class{constructor(){this.type="Curve",this.arcLengthDivisions=200,this.needsUpdate=!1,this.cacheArcLengths=null}getPoint(){Qe("Curve: .getPoint() not implemented.")}getPointAt(e,t){let i=this.getUtoTmapping(e);return this.getPoint(i,t)}getPoints(e=5){let t=[];for(let i=0;i<=e;i++)t.push(this.getPoint(i/e));return t}getSpacedPoints(e=5){let t=[];for(let i=0;i<=e;i++)t.push(this.getPointAt(i/e));return t}getLength(){let e=this.getLengths();return e[e.length-1]}getLengths(e=this.arcLengthDivisions){if(this.cacheArcLengths&&this.cacheArcLengths.length===e+1&&!this.needsUpdate)return this.cacheArcLengths;this.needsUpdate=!1;let t=[],i,r=this.getPoint(0),a=0;t.push(0);for(let n=1;n<=e;n++)i=this.getPoint(n/e),a+=i.distanceTo(r),t.push(a),r=i;return this.cacheArcLengths=t,t}updateArcLengths(){this.needsUpdate=!0,this.getLengths()}getUtoTmapping(e,t=null){let i=this.getLengths(),r=0,a=i.length,n;t?n=t:n=e*i[a-1];let s=0,o=a-1,l;for(;s<=o;)if(r=Math.floor(s+(o-s)/2),l=i[r]-n,l<0)s=r+1;else if(l>0)o=r-1;else{o=r;break}if(r=o,i[r]===n)return r/(a-1);let h=i[r],u=i[r+1]-h,p=(n-h)/u;return(r+p)/(a-1)}getTangent(e,t){let i=e-1e-4,r=e+1e-4;i<0&&(i=0),r>1&&(r=1);let a=this.getPoint(i),n=this.getPoint(r),s=t||(a.isVector2?new _e:new F);return s.copy(n).sub(a).normalize(),s}getTangentAt(e,t){let i=this.getUtoTmapping(e);return this.getTangent(i,t)}computeFrenetFrames(e,t=!1){let i=new F,r=[],a=[],n=[],s=new F,o=new xt;for(let c=0;c<=e;c++){let f=c/e;r[c]=this.getTangentAt(f,new F)}a[0]=new F,n[0]=new F;let l=Number.MAX_VALUE,h=Math.abs(r[0].x),u=Math.abs(r[0].y),p=Math.abs(r[0].z);h<=l&&(l=h,i.set(1,0,0)),u<=l&&(l=u,i.set(0,1,0)),p<=l&&i.set(0,0,1),s.crossVectors(r[0],i).normalize(),a[0].crossVectors(r[0],s),n[0].crossVectors(r[0],a[0]);for(let c=1;c<=e;c++){if(a[c]=a[c-1].clone(),n[c]=n[c-1].clone(),s.crossVectors(r[c-1],r[c]),s.length()>Number.EPSILON){s.normalize();let f=Math.acos(nt(r[c-1].dot(r[c]),-1,1));a[c].applyMatrix4(o.makeRotationAxis(s,f))}n[c].crossVectors(r[c],a[c])}if(t===!0){let c=Math.acos(nt(a[0].dot(a[e]),-1,1));c/=e,r[0].dot(s.crossVectors(a[0],a[e]))>0&&(c=-c);for(let f=1;f<=e;f++)a[f].applyMatrix4(o.makeRotationAxis(r[f],c*f)),n[f].crossVectors(r[f],a[f])}return{tangents:r,normals:a,binormals:n}}clone(){return new this.constructor().copy(this)}copy(e){return this.arcLengthDivisions=e.arcLengthDivisions,this}toJSON(){let e={metadata:{version:4.7,type:"Curve",generator:"Curve.toJSON"}};return e.arcLengthDivisions=this.arcLengthDivisions,e.type=this.type,e}fromJSON(e){return this.arcLengthDivisions=e.arcLengthDivisions,this}},So=class extends Di{constructor(e=0,t=0,i=1,r=1,a=0,n=Math.PI*2,s=!1,o=0){super(),this.isEllipseCurve=!0,this.type="EllipseCurve",this.aX=e,this.aY=t,this.xRadius=i,this.yRadius=r,this.aStartAngle=a,this.aEndAngle=n,this.aClockwise=s,this.aRotation=o}getPoint(e,t=new _e){let i=t,r=Math.PI*2,a=this.aEndAngle-this.aStartAngle,n=Math.abs(a)<Number.EPSILON;for(;a<0;)a+=r;for(;a>r;)a-=r;a<Number.EPSILON&&(n?a=0:a=r),this.aClockwise===!0&&!n&&(a===r?a=-r:a=a-r);let s=this.aStartAngle+e*a,o=this.aX+this.xRadius*Math.cos(s),l=this.aY+this.yRadius*Math.sin(s);if(this.aRotation!==0){let h=Math.cos(this.aRotation),u=Math.sin(this.aRotation),p=o-this.aX,c=l-this.aY;o=p*h-c*u+this.aX,l=p*u+c*h+this.aY}return i.set(o,l)}copy(e){return super.copy(e),this.aX=e.aX,this.aY=e.aY,this.xRadius=e.xRadius,this.yRadius=e.yRadius,this.aStartAngle=e.aStartAngle,this.aEndAngle=e.aEndAngle,this.aClockwise=e.aClockwise,this.aRotation=e.aRotation,this}toJSON(){let e=super.toJSON();return e.aX=this.aX,e.aY=this.aY,e.xRadius=this.xRadius,e.yRadius=this.yRadius,e.aStartAngle=this.aStartAngle,e.aEndAngle=this.aEndAngle,e.aClockwise=this.aClockwise,e.aRotation=this.aRotation,e}fromJSON(e){return super.fromJSON(e),this.aX=e.aX,this.aY=e.aY,this.xRadius=e.xRadius,this.yRadius=e.yRadius,this.aStartAngle=e.aStartAngle,this.aEndAngle=e.aEndAngle,this.aClockwise=e.aClockwise,this.aRotation=e.aRotation,this}},hu=class extends So{constructor(e,t,i,r,a,n){super(e,t,i,i,r,a,n),this.isArcCurve=!0,this.type="ArcCurve"}};function yo(){let e=0,t=0,i=0,r=0;function a(n,s,o,l){e=n,t=o,i=-3*n+3*s-2*o-l,r=2*n-2*s+o+l}return{initCatmullRom:function(n,s,o,l,h){a(s,o,h*(o-n),h*(l-s))},initNonuniformCatmullRom:function(n,s,o,l,h,u,p){let c=(s-n)/h-(o-n)/(h+u)+(o-s)/u,f=(o-s)/u-(l-s)/(u+p)+(l-o)/p;c*=u,f*=u,a(s,o,c,f)},calc:function(n){let s=n*n,o=s*n;return e+t*n+i*s+r*o}}}var rl=new F,al=new F,is=new yo,rs=new yo,as=new yo,cu=class extends Di{constructor(e=[],t=!1,i="centripetal",r=.5){super(),this.isCatmullRomCurve3=!0,this.type="CatmullRomCurve3",this.points=e,this.closed=t,this.curveType=i,this.tension=r}getPoint(e,t=new F){let i=t,r=this.points,a=r.length,n=(a-(this.closed?0:1))*e,s=Math.floor(n),o=n-s;this.closed?s+=s>0?0:(Math.floor(Math.abs(s)/a)+1)*a:o===0&&s===a-1&&(s=a-2,o=1);let l,h;this.closed||s>0?l=r[(s-1)%a]:(al.subVectors(r[0],r[1]).add(r[0]),l=al);let u=r[s%a],p=r[(s+1)%a];if(this.closed||s+2<a?h=r[(s+2)%a]:(rl.subVectors(r[a-1],r[a-2]).add(r[a-1]),h=rl),this.curveType==="centripetal"||this.curveType==="chordal"){let c=this.curveType==="chordal"?.5:.25,f=Math.pow(l.distanceToSquared(u),c),_=Math.pow(u.distanceToSquared(p),c),M=Math.pow(p.distanceToSquared(h),c);_<1e-4&&(_=1),f<1e-4&&(f=_),M<1e-4&&(M=_),is.initNonuniformCatmullRom(l.x,u.x,p.x,h.x,f,_,M),rs.initNonuniformCatmullRom(l.y,u.y,p.y,h.y,f,_,M),as.initNonuniformCatmullRom(l.z,u.z,p.z,h.z,f,_,M)}else this.curveType==="catmullrom"&&(is.initCatmullRom(l.x,u.x,p.x,h.x,this.tension),rs.initCatmullRom(l.y,u.y,p.y,h.y,this.tension),as.initCatmullRom(l.z,u.z,p.z,h.z,this.tension));return i.set(is.calc(o),rs.calc(o),as.calc(o)),i}copy(e){super.copy(e),this.points=[];for(let t=0,i=e.points.length;t<i;t++){let r=e.points[t];this.points.push(r.clone())}return this.closed=e.closed,this.curveType=e.curveType,this.tension=e.tension,this}toJSON(){let e=super.toJSON();e.points=[];for(let t=0,i=this.points.length;t<i;t++){let r=this.points[t];e.points.push(r.toArray())}return e.closed=this.closed,e.curveType=this.curveType,e.tension=this.tension,e}fromJSON(e){super.fromJSON(e),this.points=[];for(let t=0,i=e.points.length;t<i;t++){let r=e.points[t];this.points.push(new F().fromArray(r))}return this.closed=e.closed,this.curveType=e.curveType,this.tension=e.tension,this}};function nl(e,t,i,r,a){let n=(r-t)*.5,s=(a-i)*.5,o=e*e,l=e*o;return(2*i-2*r+n+s)*l+(-3*i+3*r-2*n-s)*o+n*e+i}function uu(e,t){let i=1-e;return i*i*t}function du(e,t){return 2*(1-e)*e*t}function pu(e,t){return e*e*t}function ua(e,t,i,r){return uu(e,t)+du(e,i)+pu(e,r)}function fu(e,t){let i=1-e;return i*i*i*t}function Au(e,t){let i=1-e;return 3*i*i*e*t}function mu(e,t){return 3*(1-e)*e*e*t}function gu(e,t){return e*e*e*t}function da(e,t,i,r,a){return fu(e,t)+Au(e,i)+mu(e,r)+gu(e,a)}var yh=class extends Di{constructor(e=new _e,t=new _e,i=new _e,r=new _e){super(),this.isCubicBezierCurve=!0,this.type="CubicBezierCurve",this.v0=e,this.v1=t,this.v2=i,this.v3=r}getPoint(e,t=new _e){let i=t,r=this.v0,a=this.v1,n=this.v2,s=this.v3;return i.set(da(e,r.x,a.x,n.x,s.x),da(e,r.y,a.y,n.y,s.y)),i}copy(e){return super.copy(e),this.v0.copy(e.v0),this.v1.copy(e.v1),this.v2.copy(e.v2),this.v3.copy(e.v3),this}toJSON(){let e=super.toJSON();return e.v0=this.v0.toArray(),e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e.v3=this.v3.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v0.fromArray(e.v0),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this.v3.fromArray(e.v3),this}},vu=class extends Di{constructor(e=new F,t=new F,i=new F,r=new F){super(),this.isCubicBezierCurve3=!0,this.type="CubicBezierCurve3",this.v0=e,this.v1=t,this.v2=i,this.v3=r}getPoint(e,t=new F){let i=t,r=this.v0,a=this.v1,n=this.v2,s=this.v3;return i.set(da(e,r.x,a.x,n.x,s.x),da(e,r.y,a.y,n.y,s.y),da(e,r.z,a.z,n.z,s.z)),i}copy(e){return super.copy(e),this.v0.copy(e.v0),this.v1.copy(e.v1),this.v2.copy(e.v2),this.v3.copy(e.v3),this}toJSON(){let e=super.toJSON();return e.v0=this.v0.toArray(),e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e.v3=this.v3.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v0.fromArray(e.v0),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this.v3.fromArray(e.v3),this}},Eh=class extends Di{constructor(e=new _e,t=new _e){super(),this.isLineCurve=!0,this.type="LineCurve",this.v1=e,this.v2=t}getPoint(e,t=new _e){let i=t;return e===1?i.copy(this.v2):(i.copy(this.v2).sub(this.v1),i.multiplyScalar(e).add(this.v1)),i}getPointAt(e,t){return this.getPoint(e,t)}getTangent(e,t=new _e){return t.subVectors(this.v2,this.v1).normalize()}getTangentAt(e,t){return this.getTangent(e,t)}copy(e){return super.copy(e),this.v1.copy(e.v1),this.v2.copy(e.v2),this}toJSON(){let e=super.toJSON();return e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this}},_u=class extends Di{constructor(e=new F,t=new F){super(),this.isLineCurve3=!0,this.type="LineCurve3",this.v1=e,this.v2=t}getPoint(e,t=new F){let i=t;return e===1?i.copy(this.v2):(i.copy(this.v2).sub(this.v1),i.multiplyScalar(e).add(this.v1)),i}getPointAt(e,t){return this.getPoint(e,t)}getTangent(e,t=new F){return t.subVectors(this.v2,this.v1).normalize()}getTangentAt(e,t){return this.getTangent(e,t)}copy(e){return super.copy(e),this.v1.copy(e.v1),this.v2.copy(e.v2),this}toJSON(){let e=super.toJSON();return e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this}},Th=class extends Di{constructor(e=new _e,t=new _e,i=new _e){super(),this.isQuadraticBezierCurve=!0,this.type="QuadraticBezierCurve",this.v0=e,this.v1=t,this.v2=i}getPoint(e,t=new _e){let i=t,r=this.v0,a=this.v1,n=this.v2;return i.set(ua(e,r.x,a.x,n.x),ua(e,r.y,a.y,n.y)),i}copy(e){return super.copy(e),this.v0.copy(e.v0),this.v1.copy(e.v1),this.v2.copy(e.v2),this}toJSON(){let e=super.toJSON();return e.v0=this.v0.toArray(),e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v0.fromArray(e.v0),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this}},Mu=class extends Di{constructor(e=new F,t=new F,i=new F){super(),this.isQuadraticBezierCurve3=!0,this.type="QuadraticBezierCurve3",this.v0=e,this.v1=t,this.v2=i}getPoint(e,t=new F){let i=t,r=this.v0,a=this.v1,n=this.v2;return i.set(ua(e,r.x,a.x,n.x),ua(e,r.y,a.y,n.y),ua(e,r.z,a.z,n.z)),i}copy(e){return super.copy(e),this.v0.copy(e.v0),this.v1.copy(e.v1),this.v2.copy(e.v2),this}toJSON(){let e=super.toJSON();return e.v0=this.v0.toArray(),e.v1=this.v1.toArray(),e.v2=this.v2.toArray(),e}fromJSON(e){return super.fromJSON(e),this.v0.fromArray(e.v0),this.v1.fromArray(e.v1),this.v2.fromArray(e.v2),this}},bh=class extends Di{constructor(e=[]){super(),this.isSplineCurve=!0,this.type="SplineCurve",this.points=e}getPoint(e,t=new _e){let i=t,r=this.points,a=(r.length-1)*e,n=Math.floor(a),s=a-n,o=r[n===0?n:n-1],l=r[n],h=r[n>r.length-2?r.length-1:n+1],u=r[n>r.length-3?r.length-1:n+2];return i.set(nl(s,o.x,l.x,h.x,u.x),nl(s,o.y,l.y,h.y,u.y)),i}copy(e){super.copy(e),this.points=[];for(let t=0,i=e.points.length;t<i;t++){let r=e.points[t];this.points.push(r.clone())}return this}toJSON(){let e=super.toJSON();e.points=[];for(let t=0,i=this.points.length;t<i;t++){let r=this.points[t];e.points.push(r.toArray())}return e}fromJSON(e){super.fromJSON(e),this.points=[];for(let t=0,i=e.points.length;t<i;t++){let r=e.points[t];this.points.push(new _e().fromArray(r))}return this}},io=Object.freeze({__proto__:null,ArcCurve:hu,CatmullRomCurve3:cu,CubicBezierCurve:yh,CubicBezierCurve3:vu,EllipseCurve:So,LineCurve:Eh,LineCurve3:_u,QuadraticBezierCurve:Th,QuadraticBezierCurve3:Mu,SplineCurve:bh}),xu=class extends Di{constructor(){super(),this.type="CurvePath",this.curves=[],this.autoClose=!1}add(e){this.curves.push(e)}closePath(){let e=this.curves[0].getPoint(0),t=this.curves[this.curves.length-1].getPoint(1);if(!e.equals(t)){let i=e.isVector2===!0?"LineCurve":"LineCurve3";this.curves.push(new io[i](t,e))}return this}getPoint(e,t){let i=e*this.getLength(),r=this.getCurveLengths(),a=0;for(;a<r.length;){if(r[a]>=i){let n=r[a]-i,s=this.curves[a],o=s.getLength(),l=o===0?0:1-n/o;return s.getPointAt(l,t)}a++}return null}getLength(){let e=this.getCurveLengths();return e[e.length-1]}updateArcLengths(){this.needsUpdate=!0,this.cacheLengths=null,this.getCurveLengths()}getCurveLengths(){if(this.cacheLengths&&this.cacheLengths.length===this.curves.length)return this.cacheLengths;let e=[],t=0;for(let i=0,r=this.curves.length;i<r;i++)t+=this.curves[i].getLength(),e.push(t);return this.cacheLengths=e,e}getSpacedPoints(e=40){let t=[];for(let i=0;i<=e;i++)t.push(this.getPoint(i/e));return this.autoClose&&t.push(t[0]),t}getPoints(e=12){let t=[],i;for(let r=0,a=this.curves;r<a.length;r++){let n=a[r],s=n.isEllipseCurve?e*2:n.isLineCurve||n.isLineCurve3?1:n.isSplineCurve?e*n.points.length:e,o=n.getPoints(s);for(let l=0;l<o.length;l++){let h=o[l];i&&i.equals(h)||(t.push(h),i=h)}}return this.autoClose&&t.length>1&&!t[t.length-1].equals(t[0])&&t.push(t[0]),t}copy(e){super.copy(e),this.curves=[];for(let t=0,i=e.curves.length;t<i;t++){let r=e.curves[t];this.curves.push(r.clone())}return this.autoClose=e.autoClose,this}toJSON(){let e=super.toJSON();e.autoClose=this.autoClose,e.curves=[];for(let t=0,i=this.curves.length;t<i;t++){let r=this.curves[t];e.curves.push(r.toJSON())}return e}fromJSON(e){super.fromJSON(e),this.autoClose=e.autoClose,this.curves=[];for(let t=0,i=e.curves.length;t<i;t++){let r=e.curves[t];this.curves.push(new io[r.type]().fromJSON(r))}return this}},sl=class extends xu{constructor(e){super(),this.type="Path",this.currentPoint=new _e,e&&this.setFromPoints(e)}setFromPoints(e){this.moveTo(e[0].x,e[0].y);for(let t=1,i=e.length;t<i;t++)this.lineTo(e[t].x,e[t].y);return this}moveTo(e,t){return this.currentPoint.set(e,t),this}lineTo(e,t){let i=new Eh(this.currentPoint.clone(),new _e(e,t));return this.curves.push(i),this.currentPoint.set(e,t),this}quadraticCurveTo(e,t,i,r){let a=new Th(this.currentPoint.clone(),new _e(e,t),new _e(i,r));return this.curves.push(a),this.currentPoint.set(i,r),this}bezierCurveTo(e,t,i,r,a,n){let s=new yh(this.currentPoint.clone(),new _e(e,t),new _e(i,r),new _e(a,n));return this.curves.push(s),this.currentPoint.set(a,n),this}splineThru(e){let t=[this.currentPoint.clone()].concat(e),i=new bh(t);return this.curves.push(i),this.currentPoint.copy(e[e.length-1]),this}arc(e,t,i,r,a,n){let s=this.currentPoint.x,o=this.currentPoint.y;return this.absarc(e+s,t+o,i,r,a,n),this}absarc(e,t,i,r,a,n){return this.absellipse(e,t,i,i,r,a,n),this}ellipse(e,t,i,r,a,n,s,o){let l=this.currentPoint.x,h=this.currentPoint.y;return this.absellipse(e+l,t+h,i,r,a,n,s,o),this}absellipse(e,t,i,r,a,n,s,o){let l=new So(e,t,i,r,a,n,s,o);if(this.curves.length>0){let u=l.getPoint(0);u.equals(this.currentPoint)||this.lineTo(u.x,u.y)}this.curves.push(l);let h=l.getPoint(1);return this.currentPoint.copy(h),this}copy(e){return super.copy(e),this.currentPoint.copy(e.currentPoint),this}toJSON(){let e=super.toJSON();return e.currentPoint=this.currentPoint.toArray(),e}fromJSON(e){return super.fromJSON(e),this.currentPoint.fromArray(e.currentPoint),this}},pa=class extends sl{constructor(e){super(e),this.uuid=kr(),this.type="Shape",this.holes=[]}getPointsHoles(e){let t=[];for(let i=0,r=this.holes.length;i<r;i++)t[i]=this.holes[i].getPoints(e);return t}extractPoints(e){return{shape:this.getPoints(e),holes:this.getPointsHoles(e)}}copy(e){super.copy(e),this.holes=[];for(let t=0,i=e.holes.length;t<i;t++){let r=e.holes[t];this.holes.push(r.clone())}return this}toJSON(){let e=super.toJSON();e.uuid=this.uuid,e.holes=[];for(let t=0,i=this.holes.length;t<i;t++){let r=this.holes[t];e.holes.push(r.toJSON())}return e}fromJSON(e){super.fromJSON(e),this.uuid=e.uuid,this.holes=[];for(let t=0,i=e.holes.length;t<i;t++){let r=e.holes[t];this.holes.push(new sl().fromJSON(r))}return this}};function Su(e,t,i=2){let r=t&&t.length,a=r?t[0]*i:e.length,n=wh(e,0,a,i,!0),s=[];if(!n||n.next===n.prev)return s;let o,l,h;if(r&&(n=wu(e,t,n,i)),e.length>80*i){o=e[0],l=e[1];let u=o,p=l;for(let c=i;c<a;c+=i){let f=e[c],_=e[c+1];f<o&&(o=f),_<l&&(l=_),f>u&&(u=f),_>p&&(p=_)}h=Math.max(u-o,p-l),h=h!==0?32767/h:0}return Ma(n,s,i,o,l,h,0),s}function wh(e,t,i,r,a){let n;if(a===Ou(e,t,i,r)>0)for(let s=t;s<i;s+=r)n=ol(s/r|0,e[s],e[s+1],n);else for(let s=i-r;s>=t;s-=r)n=ol(s/r|0,e[s],e[s+1],n);return n&&Gr(n,n.next)&&(Sa(n),n=n.next),n}function dr(e,t){if(!e)return e;t||(t=e);let i=e,r;do if(r=!1,!i.steiner&&(Gr(i,i.next)||Tt(i.prev,i,i.next)===0)){if(Sa(i),i=t=i.prev,i===i.next)break;r=!0}else i=i.next;while(r||i!==t);return t}function Ma(e,t,i,r,a,n,s){if(!e)return;!s&&n&&Lu(e,r,a,n);let o=e;for(;e.prev!==e.next;){let l=e.prev,h=e.next;if(n?Eu(e,r,a,n):yu(e)){t.push(l.i,e.i,h.i),Sa(e),e=h.next,o=h.next;continue}if(e=h,e===o){s?s===1?(e=Tu(dr(e),t),Ma(e,t,i,r,a,n,2)):s===2&&bu(e,t,i,r,a,n):Ma(dr(e),t,i,r,a,n,1);break}}}function yu(e){let t=e.prev,i=e,r=e.next;if(Tt(t,i,r)>=0)return!1;let a=t.x,n=i.x,s=r.x,o=t.y,l=i.y,h=r.y,u=Math.min(a,n,s),p=Math.min(o,l,h),c=Math.max(a,n,s),f=Math.max(o,l,h),_=r.next;for(;_!==t;){if(_.x>=u&&_.x<=c&&_.y>=p&&_.y<=f&&sa(a,o,n,l,s,h,_.x,_.y)&&Tt(_.prev,_,_.next)>=0)return!1;_=_.next}return!0}function Eu(e,t,i,r){let a=e.prev,n=e,s=e.next;if(Tt(a,n,s)>=0)return!1;let o=a.x,l=n.x,h=s.x,u=a.y,p=n.y,c=s.y,f=Math.min(o,l,h),_=Math.min(u,p,c),M=Math.max(o,l,h),A=Math.max(u,p,c),d=ro(f,_,t,i,r),T=ro(M,A,t,i,r),w=e.prevZ,x=e.nextZ;for(;w&&w.z>=d&&x&&x.z<=T;){if(w.x>=f&&w.x<=M&&w.y>=_&&w.y<=A&&w!==a&&w!==s&&sa(o,u,l,p,h,c,w.x,w.y)&&Tt(w.prev,w,w.next)>=0||(w=w.prevZ,x.x>=f&&x.x<=M&&x.y>=_&&x.y<=A&&x!==a&&x!==s&&sa(o,u,l,p,h,c,x.x,x.y)&&Tt(x.prev,x,x.next)>=0))return!1;x=x.nextZ}for(;w&&w.z>=d;){if(w.x>=f&&w.x<=M&&w.y>=_&&w.y<=A&&w!==a&&w!==s&&sa(o,u,l,p,h,c,w.x,w.y)&&Tt(w.prev,w,w.next)>=0)return!1;w=w.prevZ}for(;x&&x.z<=T;){if(x.x>=f&&x.x<=M&&x.y>=_&&x.y<=A&&x!==a&&x!==s&&sa(o,u,l,p,h,c,x.x,x.y)&&Tt(x.prev,x,x.next)>=0)return!1;x=x.nextZ}return!0}function Tu(e,t){let i=e;do{let r=i.prev,a=i.next.next;!Gr(r,a)&&Rh(r,i,i.next,a)&&xa(r,a)&&xa(a,r)&&(t.push(r.i,i.i,a.i),Sa(i),Sa(i.next),i=e=a),i=i.next}while(i!==e);return dr(i)}function bu(e,t,i,r,a,n){let s=e;do{let o=s.next.next;for(;o!==s.prev;){if(s.i!==o.i&&Uu(s,o)){let l=Ph(s,o);s=dr(s,s.next),l=dr(l,l.next),Ma(s,t,i,r,a,n,0),Ma(l,t,i,r,a,n,0);return}o=o.next}s=s.next}while(s!==e)}function wu(e,t,i,r){let a=[];for(let n=0,s=t.length;n<s;n++){let o=t[n]*r,l=n<s-1?t[n+1]*r:e.length,h=wh(e,o,l,r,!1);h===h.next&&(h.steiner=!0),a.push(Nu(h))}a.sort(Cu);for(let n=0;n<a.length;n++)i=Ru(a[n],i);return i}function Cu(e,t){let i=e.x-t.x;if(i===0&&(i=e.y-t.y,i===0)){let r=(e.next.y-e.y)/(e.next.x-e.x),a=(t.next.y-t.y)/(t.next.x-t.x);i=r-a}return i}function Ru(e,t){let i=Pu(e,t);if(!i)return t;let r=Ph(i,e);return dr(r,r.next),dr(i,i.next)}function Pu(e,t){let i=t,r=e.x,a=e.y,n=-1/0,s;if(Gr(e,i))return i;do{if(Gr(e,i.next))return i.next;if(a<=i.y&&a>=i.next.y&&i.next.y!==i.y){let p=i.x+(a-i.y)*(i.next.x-i.x)/(i.next.y-i.y);if(p<=r&&p>n&&(n=p,s=i.x<i.next.x?i:i.next,p===r))return s}i=i.next}while(i!==t);if(!s)return null;let o=s,l=s.x,h=s.y,u=1/0;i=s;do{if(r>=i.x&&i.x>=l&&r!==i.x&&Ch(a<h?r:n,a,l,h,a<h?n:r,a,i.x,i.y)){let p=Math.abs(a-i.y)/(r-i.x);xa(i,e)&&(p<u||p===u&&(i.x>s.x||i.x===s.x&&Du(s,i)))&&(s=i,u=p)}i=i.next}while(i!==o);return s}function Du(e,t){return Tt(e.prev,e,t.prev)<0&&Tt(t.next,e,e.next)<0}function Lu(e,t,i,r){let a=e;do a.z===0&&(a.z=ro(a.x,a.y,t,i,r)),a.prevZ=a.prev,a.nextZ=a.next,a=a.next;while(a!==e);a.prevZ.nextZ=null,a.prevZ=null,Iu(a)}function Iu(e){let t,i=1;do{let r=e,a;e=null;let n=null;for(t=0;r;){t++;let s=r,o=0;for(let h=0;h<i&&(o++,s=s.nextZ,!!s);h++);let l=i;for(;o>0||l>0&&s;)o!==0&&(l===0||!s||r.z<=s.z)?(a=r,r=r.nextZ,o--):(a=s,s=s.nextZ,l--),n?n.nextZ=a:e=a,a.prevZ=n,n=a;r=s}n.nextZ=null,i*=2}while(t>1);return e}function ro(e,t,i,r,a){return e=(e-i)*a|0,t=(t-r)*a|0,e=(e|e<<8)&16711935,e=(e|e<<4)&252645135,e=(e|e<<2)&858993459,e=(e|e<<1)&1431655765,t=(t|t<<8)&16711935,t=(t|t<<4)&252645135,t=(t|t<<2)&858993459,t=(t|t<<1)&1431655765,e|t<<1}function Nu(e){let t=e,i=e;do(t.x<i.x||t.x===i.x&&t.y<i.y)&&(i=t),t=t.next;while(t!==e);return i}function Ch(e,t,i,r,a,n,s,o){return(a-s)*(t-o)>=(e-s)*(n-o)&&(e-s)*(r-o)>=(i-s)*(t-o)&&(i-s)*(n-o)>=(a-s)*(r-o)}function sa(e,t,i,r,a,n,s,o){return!(e===s&&t===o)&&Ch(e,t,i,r,a,n,s,o)}function Uu(e,t){return e.next.i!==t.i&&e.prev.i!==t.i&&!Bu(e,t)&&(xa(e,t)&&xa(t,e)&&Fu(e,t)&&(Tt(e.prev,e,t.prev)||Tt(e,t.prev,t))||Gr(e,t)&&Tt(e.prev,e,e.next)>0&&Tt(t.prev,t,t.next)>0)}function Tt(e,t,i){return(t.y-e.y)*(i.x-t.x)-(t.x-e.x)*(i.y-t.y)}function Gr(e,t){return e.x===t.x&&e.y===t.y}function Rh(e,t,i,r){let a=Za(Tt(e,t,i)),n=Za(Tt(e,t,r)),s=Za(Tt(i,r,e)),o=Za(Tt(i,r,t));return!!(a!==n&&s!==o||a===0&&Ja(e,i,t)||n===0&&Ja(e,r,t)||s===0&&Ja(i,e,r)||o===0&&Ja(i,t,r))}function Ja(e,t,i){return t.x<=Math.max(e.x,i.x)&&t.x>=Math.min(e.x,i.x)&&t.y<=Math.max(e.y,i.y)&&t.y>=Math.min(e.y,i.y)}function Za(e){return e>0?1:e<0?-1:0}function Bu(e,t){let i=e;do{if(i.i!==e.i&&i.next.i!==e.i&&i.i!==t.i&&i.next.i!==t.i&&Rh(i,i.next,e,t))return!0;i=i.next}while(i!==e);return!1}function xa(e,t){return Tt(e.prev,e,e.next)<0?Tt(e,t,e.next)>=0&&Tt(e,e.prev,t)>=0:Tt(e,t,e.prev)<0||Tt(e,e.next,t)<0}function Fu(e,t){let i=e,r=!1,a=(e.x+t.x)/2,n=(e.y+t.y)/2;do i.y>n!=i.next.y>n&&i.next.y!==i.y&&a<(i.next.x-i.x)*(n-i.y)/(i.next.y-i.y)+i.x&&(r=!r),i=i.next;while(i!==e);return r}function Ph(e,t){let i=ao(e.i,e.x,e.y),r=ao(t.i,t.x,t.y),a=e.next,n=t.prev;return e.next=t,t.prev=e,i.next=a,a.prev=i,r.next=i,i.prev=r,n.next=r,r.prev=n,r}function ol(e,t,i,r){let a=ao(e,t,i);return r?(a.next=r.next,a.prev=r,r.next.prev=a,r.next=a):(a.prev=a,a.next=a),a}function Sa(e){e.next.prev=e.prev,e.prev.next=e.next,e.prevZ&&(e.prevZ.nextZ=e.nextZ),e.nextZ&&(e.nextZ.prevZ=e.prevZ)}function ao(e,t,i){return{i:e,x:t,y:i,prev:null,next:null,z:0,prevZ:null,nextZ:null,steiner:!1}}function Ou(e,t,i,r){let a=0;for(let n=t,s=i-r;n<i;n+=r)a+=(e[s]-e[n])*(e[n+1]+e[s+1]),s=n;return a}var zu=class{static triangulate(e,t,i=2){return Su(e,t,i)}},Ka=class Dh{static area(t){let i=t.length,r=0;for(let a=i-1,n=0;n<i;a=n++)r+=t[a].x*t[n].y-t[n].x*t[a].y;return r*.5}static isClockWise(t){return Dh.area(t)<0}static triangulateShape(t,i){let r=[],a=[],n=[];ll(t),hl(r,t);let s=t.length;i.forEach(ll);for(let l=0;l<i.length;l++)a.push(s),s+=i[l].length,hl(r,i[l]);let o=zu.triangulate(r,a);for(let l=0;l<o.length;l+=3)n.push(o.slice(l,l+3));return n}};function ll(e){let t=e.length;t>2&&e[t-1].equals(e[0])&&e.pop()}function hl(e,t){for(let i=0;i<t.length;i++)e.push(t[i].x),e.push(t[i].y)}var An=class Lh extends Jt{constructor(t=new pa([new _e(.5,.5),new _e(-.5,.5),new _e(-.5,-.5),new _e(.5,-.5)]),i={}){super(),this.type="ExtrudeGeometry",this.parameters={shapes:t,options:i},t=Array.isArray(t)?t:[t];let r=this,a=[],n=[];for(let o=0,l=t.length;o<l;o++){let h=t[o];s(h)}this.setAttribute("position",new St(a,3)),this.setAttribute("uv",new St(n,2)),this.computeVertexNormals();function s(o){let l=[],h=i.curveSegments!==void 0?i.curveSegments:12,u=i.steps!==void 0?i.steps:1,p=i.depth!==void 0?i.depth:1,c=i.bevelEnabled!==void 0?i.bevelEnabled:!0,f=i.bevelThickness!==void 0?i.bevelThickness:.2,_=i.bevelSize!==void 0?i.bevelSize:f-.1,M=i.bevelOffset!==void 0?i.bevelOffset:0,A=i.bevelSegments!==void 0?i.bevelSegments:3,d=i.extrudePath,T=i.UVGenerator!==void 0?i.UVGenerator:Hu,w,x=!1,E,b,C,m;if(d){w=d.getSpacedPoints(u),x=!0,c=!1;let ie=d.isCatmullRomCurve3?d.closed:!1;E=d.computeFrenetFrames(u,ie),b=new F,C=new F,m=new F}c||(A=0,f=0,_=0,M=0);let S=o.extractPoints(h),z=S.shape,L=S.holes;if(!Ka.isClockWise(z)){z=z.reverse();for(let ie=0,$=L.length;ie<$;ie++){let ce=L[ie];Ka.isClockWise(ce)&&(L[ie]=ce.reverse())}}function I(ie){let $=10000000000000001e-36,ce=ie[0];for(let Me=1;Me<=ie.length;Me++){let be=Me%ie.length,De=ie[be],Ge=De.x-ce.x,Oe=De.y-ce.y,je=Ge*Ge+Oe*Oe,P=Math.max(Math.abs(De.x),Math.abs(De.y),Math.abs(ce.x),Math.abs(ce.y)),ft=$*P*P;if(je<=ft){ie.splice(be,1),Me--;continue}ce=De}}I(z),L.forEach(I);let Q=L.length,D=z;for(let ie=0;ie<Q;ie++){let $=L[ie];z=z.concat($)}function O(ie,$,ce){return $||Xe("ExtrudeGeometry: vec does not exist"),ie.clone().addScaledVector($,ce)}let Z=z.length;function k(ie,$,ce){let Me,be,De,Ge=ie.x-$.x,Oe=ie.y-$.y,je=ce.x-ie.x,P=ce.y-ie.y,ft=Ge*Ge+Oe*Oe,tt=Ge*P-Oe*je;if(Math.abs(tt)>Number.EPSILON){let it=Math.sqrt(ft),y=Math.sqrt(je*je+P*P),g=$.x-Oe/it,N=$.y+Ge/it,W=ce.x-P/y,te=ce.y+je/y,K=((W-g)*P-(te-N)*je)/(Ge*P-Oe*je);Me=g+Ge*K-ie.x,be=N+Oe*K-ie.y;let Ae=Me*Me+be*be;if(Ae<=2)return new _e(Me,be);De=Math.sqrt(Ae/2)}else{let it=!1;Ge>Number.EPSILON?je>Number.EPSILON&&(it=!0):Ge<-Number.EPSILON?je<-Number.EPSILON&&(it=!0):Math.sign(Oe)===Math.sign(P)&&(it=!0),it?(Me=-Oe,be=Ge,De=Math.sqrt(ft)):(Me=Ge,be=Oe,De=Math.sqrt(ft/2))}return new _e(Me/De,be/De)}let de=[];for(let ie=0,$=D.length,ce=$-1,Me=ie+1;ie<$;ie++,ce++,Me++)ce===$&&(ce=0),Me===$&&(Me=0),de[ie]=k(D[ie],D[ce],D[Me]);let X=[],q,re=de.concat();for(let ie=0,$=Q;ie<$;ie++){let ce=L[ie];q=[];for(let Me=0,be=ce.length,De=be-1,Ge=Me+1;Me<be;Me++,De++,Ge++)De===be&&(De=0),Ge===be&&(Ge=0),q[Me]=k(ce[Me],ce[De],ce[Ge]);X.push(q),re=re.concat(q)}let ke;if(A===0)ke=Ka.triangulateShape(D,L);else{let ie=[],$=[];for(let ce=0;ce<A;ce++){let Me=ce/A,be=f*Math.cos(Me*Math.PI/2),De=_*Math.sin(Me*Math.PI/2)+M;for(let Ge=0,Oe=D.length;Ge<Oe;Ge++){let je=O(D[Ge],de[Ge],De);J(je.x,je.y,-be),Me===0&&ie.push(je)}for(let Ge=0,Oe=Q;Ge<Oe;Ge++){let je=L[Ge];q=X[Ge];let P=[];for(let ft=0,tt=je.length;ft<tt;ft++){let it=O(je[ft],q[ft],De);J(it.x,it.y,-be),Me===0&&P.push(it)}Me===0&&$.push(P)}}ke=Ka.triangulateShape(ie,$)}let Ne=ke.length,mt=_+M;for(let ie=0;ie<Z;ie++){let $=c?O(z[ie],re[ie],mt):z[ie];x?(C.copy(E.normals[0]).multiplyScalar($.x),b.copy(E.binormals[0]).multiplyScalar($.y),m.copy(w[0]).add(C).add(b),J(m.x,m.y,m.z)):J($.x,$.y,0)}for(let ie=1;ie<=u;ie++)for(let $=0;$<Z;$++){let ce=c?O(z[$],re[$],mt):z[$];x?(C.copy(E.normals[ie]).multiplyScalar(ce.x),b.copy(E.binormals[ie]).multiplyScalar(ce.y),m.copy(w[ie]).add(C).add(b),J(m.x,m.y,m.z)):J(ce.x,ce.y,p/u*ie)}for(let ie=A-1;ie>=0;ie--){let $=ie/A,ce=f*Math.cos($*Math.PI/2),Me=_*Math.sin($*Math.PI/2)+M;for(let be=0,De=D.length;be<De;be++){let Ge=O(D[be],de[be],Me);J(Ge.x,Ge.y,p+ce)}for(let be=0,De=L.length;be<De;be++){let Ge=L[be];q=X[be];for(let Oe=0,je=Ge.length;Oe<je;Oe++){let P=O(Ge[Oe],q[Oe],Me);x?J(P.x,P.y+w[u-1].y,w[u-1].x+ce):J(P.x,P.y,p+ce)}}}Ye(),j();function Ye(){let ie=a.length/3;if(c){let $=0,ce=Z*$;for(let Me=0;Me<Ne;Me++){let be=ke[Me];Te(be[2]+ce,be[1]+ce,be[0]+ce)}$=u+A*2,ce=Z*$;for(let Me=0;Me<Ne;Me++){let be=ke[Me];Te(be[0]+ce,be[1]+ce,be[2]+ce)}}else{for(let $=0;$<Ne;$++){let ce=ke[$];Te(ce[2],ce[1],ce[0])}for(let $=0;$<Ne;$++){let ce=ke[$];Te(ce[0]+Z*u,ce[1]+Z*u,ce[2]+Z*u)}}r.addGroup(ie,a.length/3-ie,0)}function j(){let ie=a.length/3,$=0;ae(D,$),$+=D.length;for(let ce=0,Me=L.length;ce<Me;ce++){let be=L[ce];ae(be,$),$+=be.length}r.addGroup(ie,a.length/3-ie,1)}function ae(ie,$){let ce=ie.length;for(;--ce>=0;){let Me=ce,be=ce-1;be<0&&(be=ie.length-1);for(let De=0,Ge=u+A*2;De<Ge;De++){let Oe=Z*De,je=Z*(De+1),P=$+Me+Oe,ft=$+be+Oe,tt=$+be+je,it=$+Me+je;Fe(P,ft,tt,it)}}}function J(ie,$,ce){l.push(ie),l.push($),l.push(ce)}function Te(ie,$,ce){ge(ie),ge($),ge(ce);let Me=a.length/3,be=T.generateTopUV(r,a,Me-3,Me-2,Me-1);$e(be[0]),$e(be[1]),$e(be[2])}function Fe(ie,$,ce,Me){ge(ie),ge($),ge(Me),ge($),ge(ce),ge(Me);let be=a.length/3,De=T.generateSideWallUV(r,a,be-6,be-3,be-2,be-1);$e(De[0]),$e(De[1]),$e(De[3]),$e(De[1]),$e(De[2]),$e(De[3])}function ge(ie){a.push(l[ie*3+0]),a.push(l[ie*3+1]),a.push(l[ie*3+2])}function $e(ie){n.push(ie.x),n.push(ie.y)}}}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}toJSON(){let t=super.toJSON(),i=this.parameters.shapes,r=this.parameters.options;return Gu(i,r,t)}static fromJSON(t,i){let r=[];for(let n=0,s=t.shapes.length;n<s;n++){let o=i[t.shapes[n]];r.push(o)}let a=t.options.extrudePath;return a!==void 0&&(t.options.extrudePath=new io[a.type]().fromJSON(a)),new Lh(r,t.options)}},Hu={generateTopUV:function(e,t,i,r,a){let n=t[i*3],s=t[i*3+1],o=t[r*3],l=t[r*3+1],h=t[a*3],u=t[a*3+1];return[new _e(n,s),new _e(o,l),new _e(h,u)]},generateSideWallUV:function(e,t,i,r,a,n){let s=t[i*3],o=t[i*3+1],l=t[i*3+2],h=t[r*3],u=t[r*3+1],p=t[r*3+2],c=t[a*3],f=t[a*3+1],_=t[a*3+2],M=t[n*3],A=t[n*3+1],d=t[n*3+2];return Math.abs(o-u)<Math.abs(s-h)?[new _e(s,1-l),new _e(h,1-p),new _e(c,1-_),new _e(M,1-d)]:[new _e(o,1-l),new _e(u,1-p),new _e(f,1-_),new _e(A,1-d)]}};function Gu(e,t,i){if(i.shapes=[],Array.isArray(e))for(let r=0,a=e.length;r<a;r++){let n=e[r];i.shapes.push(n.uuid)}else i.shapes.push(e.uuid);return i.options=Object.assign({},t),t.extrudePath!==void 0&&(i.options.extrudePath=t.extrudePath.toJSON()),i}var Vu=class Ih extends Jt{constructor(t=[new _e(0,-.5),new _e(.5,0),new _e(0,.5)],i=12,r=0,a=Math.PI*2){super(),this.type="LatheGeometry",this.parameters={points:t,segments:i,phiStart:r,phiLength:a},i=Math.floor(i),a=nt(a,0,Math.PI*2);let n=[],s=[],o=[],l=[],h=[],u=1/i,p=new F,c=new _e,f=new F,_=new F,M=new F,A=0,d=0;for(let T=0;T<=t.length-1;T++)switch(T){case 0:A=t[T+1].x-t[T].x,d=t[T+1].y-t[T].y,f.x=d*1,f.y=-A,f.z=d*0,M.copy(f),f.normalize(),l.push(f.x,f.y,f.z);break;case t.length-1:l.push(M.x,M.y,M.z);break;default:A=t[T+1].x-t[T].x,d=t[T+1].y-t[T].y,f.x=d*1,f.y=-A,f.z=d*0,_.copy(f),f.x+=M.x,f.y+=M.y,f.z+=M.z,f.normalize(),l.push(f.x,f.y,f.z),M.copy(_)}for(let T=0;T<=i;T++){let w=r+T*u*a,x=Math.sin(w),E=Math.cos(w);for(let b=0;b<=t.length-1;b++){p.x=t[b].x*x,p.y=t[b].y,p.z=t[b].x*E,s.push(p.x,p.y,p.z),c.x=T/i,c.y=b/(t.length-1),o.push(c.x,c.y);let C=l[3*b+0]*x,m=l[3*b+1],S=l[3*b+0]*E;h.push(C,m,S)}}for(let T=0;T<i;T++)for(let w=0;w<t.length-1;w++){let x=w+T*t.length,E=x,b=x+t.length,C=x+t.length+1,m=x+1;n.push(E,b,m),n.push(C,m,b)}this.setIndex(n),this.setAttribute("position",new St(s,3)),this.setAttribute("uv",new St(o,2)),this.setAttribute("normal",new St(h,3))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Ih(t.points,t.segments,t.phiStart,t.phiLength)}},En=class Nh extends Jt{constructor(t=1,i=1,r=1,a=1){super(),this.type="PlaneGeometry",this.parameters={width:t,height:i,widthSegments:r,heightSegments:a};let n=t/2,s=i/2,o=Math.floor(r),l=Math.floor(a),h=o+1,u=l+1,p=t/o,c=i/l,f=[],_=[],M=[],A=[];for(let d=0;d<u;d++){let T=d*c-s;for(let w=0;w<h;w++){let x=w*p-n;_.push(x,-T,0),M.push(0,0,1),A.push(w/o),A.push(1-d/l)}}for(let d=0;d<l;d++)for(let T=0;T<o;T++){let w=T+h*d,x=T+h*(d+1),E=T+1+h*(d+1),b=T+1+h*d;f.push(w,x,b),f.push(x,E,b)}this.setIndex(f),this.setAttribute("position",new St(_,3)),this.setAttribute("normal",new St(M,3)),this.setAttribute("uv",new St(A,2))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Nh(t.width,t.height,t.widthSegments,t.heightSegments)}},$a=class Uh extends Jt{constructor(t=1,i=32,r=16,a=0,n=Math.PI*2,s=0,o=Math.PI){super(),this.type="SphereGeometry",this.parameters={radius:t,widthSegments:i,heightSegments:r,phiStart:a,phiLength:n,thetaStart:s,thetaLength:o},i=Math.max(3,Math.floor(i)),r=Math.max(2,Math.floor(r));let l=Math.min(s+o,Math.PI),h=0,u=[],p=new F,c=new F,f=[],_=[],M=[],A=[];for(let d=0;d<=r;d++){let T=[],w=d/r,x=s+w*o,E=t*Math.cos(x),b=Math.sqrt(t*t-E*E),C=0;d===0&&s===0?C=.5/i:d===r&&l===Math.PI&&(C=-.5/i);for(let m=0;m<=i;m++){let S=m/i,z=a+S*n;p.x=-b*Math.cos(z),p.y=E,p.z=b*Math.sin(z),_.push(p.x,p.y,p.z),c.copy(p).normalize(),M.push(c.x,c.y,c.z),A.push(S+C,1-w),T.push(h++)}u.push(T)}for(let d=0;d<r;d++)for(let T=0;T<i;T++){let w=u[d][T+1],x=u[d][T],E=u[d+1][T],b=u[d+1][T+1];(d!==0||s>0)&&f.push(w,x,b),(d!==r-1||l<Math.PI)&&f.push(x,E,b)}this.setIndex(f),this.setAttribute("position",new St(_,3)),this.setAttribute("normal",new St(M,3)),this.setAttribute("uv",new St(A,2))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Uh(t.radius,t.widthSegments,t.heightSegments,t.phiStart,t.phiLength,t.thetaStart,t.thetaLength)}},ku=class Bh extends Jt{constructor(t=1,i=.4,r=12,a=48,n=Math.PI*2,s=0,o=Math.PI*2){super(),this.type="TorusGeometry",this.parameters={radius:t,tube:i,radialSegments:r,tubularSegments:a,arc:n,thetaStart:s,thetaLength:o},r=Math.floor(r),a=Math.floor(a);let l=[],h=[],u=[],p=[],c=new F,f=new F,_=new F;for(let M=0;M<=r;M++){let A=s+M/r*o;for(let d=0;d<=a;d++){let T=d/a*n;f.x=(t+i*Math.cos(A))*Math.cos(T),f.y=(t+i*Math.cos(A))*Math.sin(T),f.z=i*Math.sin(A),h.push(f.x,f.y,f.z),c.x=t*Math.cos(T),c.y=t*Math.sin(T),_.subVectors(f,c).normalize(),u.push(_.x,_.y,_.z),p.push(d/a),p.push(M/r)}}for(let M=1;M<=r;M++)for(let A=1;A<=a;A++){let d=(a+1)*M+A-1,T=(a+1)*(M-1)+A-1,w=(a+1)*(M-1)+A,x=(a+1)*M+A;l.push(d,T,x),l.push(T,w,x)}this.setIndex(l),this.setAttribute("position",new St(h,3)),this.setAttribute("normal",new St(u,3)),this.setAttribute("uv",new St(p,2))}copy(t){return super.copy(t),this.parameters=Object.assign({},t.parameters),this}static fromJSON(t){return new Bh(t.radius,t.tube,t.radialSegments,t.tubularSegments,t.arc,t.thetaStart,t.thetaLength)}};function Vr(e){let t={};for(let i in e){t[i]={};for(let r in e[i]){let a=e[i][r];if(cl(a))a.isRenderTargetTexture?(Qe("UniformsUtils: Textures of render targets cannot be cloned via cloneUniforms() or mergeUniforms()."),t[i][r]=null):t[i][r]=a.clone();else if(Array.isArray(a))if(cl(a[0])){let n=[];for(let s=0,o=a.length;s<o;s++)n[s]=a[s].clone();t[i][r]=n}else t[i][r]=a.slice();else t[i][r]=a}}return t}function Qt(e){let t={};for(let i=0;i<e.length;i++){let r=Vr(e[i]);for(let a in r)t[a]=r[a]}return t}function cl(e){return e&&(e.isColor||e.isMatrix3||e.isMatrix4||e.isVector2||e.isVector3||e.isVector4||e.isTexture||e.isQuaternion)}function Wu(e){let t=[];for(let i=0;i<e.length;i++)t.push(e[i].clone());return t}function Fh(e){let t=e.getRenderTarget();return t===null?e.outputColorSpace:t.isXRRenderTarget===!0?t.texture.colorSpace:dt.workingColorSpace}var Qu={clone:Vr,merge:Qt},Xu=`void main() {
	gl_Position = projectionMatrix * modelViewMatrix * vec4( position, 1.0 );
}`,ju=`void main() {
	gl_FragColor = vec4( 1.0, 0.0, 0.0, 1.0 );
}`,Pi=class extends Ea{constructor(e){super(),this.isShaderMaterial=!0,this.type="ShaderMaterial",this.defines={},this.uniforms={},this.uniformsGroups=[],this.vertexShader=Xu,this.fragmentShader=ju,this.linewidth=1,this.wireframe=!1,this.wireframeLinewidth=1,this.fog=!1,this.lights=!1,this.clipping=!1,this.forceSinglePass=!0,this.extensions={clipCullDistance:!1,multiDraw:!1},this.defaultAttributeValues={color:[1,1,1],uv:[0,0],uv1:[0,0]},this.index0AttributeName=void 0,this.uniformsNeedUpdate=!1,this.glslVersion=null,e!==void 0&&this.setValues(e)}copy(e){return super.copy(e),this.fragmentShader=e.fragmentShader,this.vertexShader=e.vertexShader,this.uniforms=Vr(e.uniforms),this.uniformsGroups=Wu(e.uniformsGroups),this.defines=Object.assign({},e.defines),this.wireframe=e.wireframe,this.wireframeLinewidth=e.wireframeLinewidth,this.fog=e.fog,this.lights=e.lights,this.clipping=e.clipping,this.extensions=Object.assign({},e.extensions),this.glslVersion=e.glslVersion,this.defaultAttributeValues=Object.assign({},e.defaultAttributeValues),this.index0AttributeName=e.index0AttributeName,this.uniformsNeedUpdate=e.uniformsNeedUpdate,this}toJSON(e){let t=super.toJSON(e);t.glslVersion=this.glslVersion,t.uniforms={};for(let r in this.uniforms){let a=this.uniforms[r].value;a&&a.isTexture?t.uniforms[r]={type:"t",value:a.toJSON(e).uuid}:a&&a.isColor?t.uniforms[r]={type:"c",value:a.getHex()}:a&&a.isVector2?t.uniforms[r]={type:"v2",value:a.toArray()}:a&&a.isVector3?t.uniforms[r]={type:"v3",value:a.toArray()}:a&&a.isVector4?t.uniforms[r]={type:"v4",value:a.toArray()}:a&&a.isMatrix3?t.uniforms[r]={type:"m3",value:a.toArray()}:a&&a.isMatrix4?t.uniforms[r]={type:"m4",value:a.toArray()}:t.uniforms[r]={value:a}}Object.keys(this.defines).length>0&&(t.defines=this.defines),t.vertexShader=this.vertexShader,t.fragmentShader=this.fragmentShader,t.lights=this.lights,t.clipping=this.clipping;let i={};for(let r in this.extensions)this.extensions[r]===!0&&(i[r]=!0);return Object.keys(i).length>0&&(t.extensions=i),t}fromJSON(e,t){if(super.fromJSON(e,t),e.uniforms!==void 0)for(let i in e.uniforms){let r=e.uniforms[i];switch(this.uniforms[i]={},r.type){case"t":this.uniforms[i].value=t[r.value]||null;break;case"c":this.uniforms[i].value=new Ke().setHex(r.value);break;case"v2":this.uniforms[i].value=new _e().fromArray(r.value);break;case"v3":this.uniforms[i].value=new F().fromArray(r.value);break;case"v4":this.uniforms[i].value=new Dt().fromArray(r.value);break;case"m3":this.uniforms[i].value=new et().fromArray(r.value);break;case"m4":this.uniforms[i].value=new xt().fromArray(r.value);break;default:this.uniforms[i].value=r.value}}if(e.defines!==void 0&&(this.defines=e.defines),e.vertexShader!==void 0&&(this.vertexShader=e.vertexShader),e.fragmentShader!==void 0&&(this.fragmentShader=e.fragmentShader),e.glslVersion!==void 0&&(this.glslVersion=e.glslVersion),e.extensions!==void 0)for(let i in e.extensions)this.extensions[i]=e.extensions[i];return e.lights!==void 0&&(this.lights=e.lights),e.clipping!==void 0&&(this.clipping=e.clipping),this}},Yu=class extends Pi{constructor(e){super(e),this.isRawShaderMaterial=!0,this.type="RawShaderMaterial"}},qu=class extends Ea{constructor(e){super(),this.isMeshStandardMaterial=!0,this.type="MeshStandardMaterial",this.defines={STANDARD:""},this.color=new Ke(16777215),this.roughness=1,this.metalness=0,this.map=null,this.lightMap=null,this.lightMapIntensity=1,this.aoMap=null,this.aoMapIntensity=1,this.emissive=new Ke(0),this.emissiveIntensity=1,this.emissiveMap=null,this.bumpMap=null,this.bumpScale=1,this.normalMap=null,this.normalMapType=$s,this.normalScale=new _e(1,1),this.displacementMap=null,this.displacementScale=1,this.displacementBias=0,this.roughnessMap=null,this.metalnessMap=null,this.alphaMap=null,this.envMap=null,this.envMapRotation=new Hr,this.envMapIntensity=1,this.wireframe=!1,this.wireframeLinewidth=1,this.wireframeLinecap="round",this.wireframeLinejoin="round",this.flatShading=!1,this.fog=!0,this.setValues(e)}copy(e){return super.copy(e),this.defines={STANDARD:""},this.color.copy(e.color),this.roughness=e.roughness,this.metalness=e.metalness,this.map=e.map,this.lightMap=e.lightMap,this.lightMapIntensity=e.lightMapIntensity,this.aoMap=e.aoMap,this.aoMapIntensity=e.aoMapIntensity,this.emissive.copy(e.emissive),this.emissiveMap=e.emissiveMap,this.emissiveIntensity=e.emissiveIntensity,this.bumpMap=e.bumpMap,this.bumpScale=e.bumpScale,this.normalMap=e.normalMap,this.normalMapType=e.normalMapType,this.normalScale.copy(e.normalScale),this.displacementMap=e.displacementMap,this.displacementScale=e.displacementScale,this.displacementBias=e.displacementBias,this.roughnessMap=e.roughnessMap,this.metalnessMap=e.metalnessMap,this.alphaMap=e.alphaMap,this.envMap=e.envMap,this.envMapRotation.copy(e.envMapRotation),this.envMapIntensity=e.envMapIntensity,this.wireframe=e.wireframe,this.wireframeLinewidth=e.wireframeLinewidth,this.wireframeLinecap=e.wireframeLinecap,this.wireframeLinejoin=e.wireframeLinejoin,this.flatShading=e.flatShading,this.fog=e.fog,this}},ir=class extends qu{constructor(e){super(),this.isMeshPhysicalMaterial=!0,this.defines={STANDARD:"",PHYSICAL:""},this.type="MeshPhysicalMaterial",this.anisotropyRotation=0,this.anisotropyMap=null,this.clearcoatMap=null,this.clearcoatRoughness=0,this.clearcoatRoughnessMap=null,this.clearcoatNormalScale=new _e(1,1),this.clearcoatNormalMap=null,this.ior=1.5,Object.defineProperty(this,"reflectivity",{get:function(){return nt(2.5*(this.ior-1)/(this.ior+1),0,1)},set:function(t){this.ior=(1+.4*t)/(1-.4*t)}}),this.iridescenceMap=null,this.iridescenceIOR=1.3,this.iridescenceThicknessRange=[100,400],this.iridescenceThicknessMap=null,this.sheenColor=new Ke(0),this.sheenColorMap=null,this.sheenRoughness=1,this.sheenRoughnessMap=null,this.transmissionMap=null,this.thickness=0,this.thicknessMap=null,this.attenuationDistance=1/0,this.attenuationColor=new Ke(1,1,1),this.specularIntensity=1,this.specularIntensityMap=null,this.specularColor=new Ke(1,1,1),this.specularColorMap=null,this._anisotropy=0,this._clearcoat=0,this._dispersion=0,this._iridescence=0,this._retroreflectivity=0,this._sheen=0,this._transmission=0,this.setValues(e)}get anisotropy(){return this._anisotropy}set anisotropy(e){this._anisotropy>0!=e>0&&this.version++,this._anisotropy=e}get clearcoat(){return this._clearcoat}set clearcoat(e){this._clearcoat>0!=e>0&&this.version++,this._clearcoat=e}get iridescence(){return this._iridescence}set iridescence(e){this._iridescence>0!=e>0&&this.version++,this._iridescence=e}get dispersion(){return this._dispersion}set dispersion(e){this._dispersion>0!=e>0&&this.version++,this._dispersion=e}get retroreflectivity(){return this._retroreflectivity}set retroreflectivity(e){this._retroreflectivity>0!=e>0&&this.version++,this._retroreflectivity=e}get sheen(){return this._sheen}set sheen(e){this._sheen>0!=e>0&&this.version++,this._sheen=e}get transmission(){return this._transmission}set transmission(e){this._transmission>0!=e>0&&this.version++,this._transmission=e}copy(e){return super.copy(e),this.defines={STANDARD:"",PHYSICAL:""},this.anisotropy=e.anisotropy,this.anisotropyRotation=e.anisotropyRotation,this.anisotropyMap=e.anisotropyMap,this.clearcoat=e.clearcoat,this.clearcoatMap=e.clearcoatMap,this.clearcoatRoughness=e.clearcoatRoughness,this.clearcoatRoughnessMap=e.clearcoatRoughnessMap,this.clearcoatNormalMap=e.clearcoatNormalMap,this.clearcoatNormalScale.copy(e.clearcoatNormalScale),this.dispersion=e.dispersion,this.ior=e.ior,this.iridescence=e.iridescence,this.iridescenceMap=e.iridescenceMap,this.iridescenceIOR=e.iridescenceIOR,this.iridescenceThicknessRange=[...e.iridescenceThicknessRange],this.iridescenceThicknessMap=e.iridescenceThicknessMap,this.retroreflectivity=e.retroreflectivity,this.sheen=e.sheen,this.sheenColor.copy(e.sheenColor),this.sheenColorMap=e.sheenColorMap,this.sheenRoughness=e.sheenRoughness,this.sheenRoughnessMap=e.sheenRoughnessMap,this.transmission=e.transmission,this.transmissionMap=e.transmissionMap,this.thickness=e.thickness,this.thicknessMap=e.thicknessMap,this.attenuationDistance=e.attenuationDistance,this.attenuationColor.copy(e.attenuationColor),this.specularIntensity=e.specularIntensity,this.specularIntensityMap=e.specularIntensityMap,this.specularColor.copy(e.specularColor),this.specularColorMap=e.specularColorMap,this}},Ju=class extends Ea{constructor(e){super(),this.isMeshDepthMaterial=!0,this.type="MeshDepthMaterial",this.depthPacking=Sc,this.map=null,this.alphaMap=null,this.displacementMap=null,this.displacementScale=1,this.displacementBias=0,this.wireframe=!1,this.wireframeLinewidth=1,this.setValues(e)}copy(e){return super.copy(e),this.depthPacking=e.depthPacking,this.map=e.map,this.alphaMap=e.alphaMap,this.displacementMap=e.displacementMap,this.displacementScale=e.displacementScale,this.displacementBias=e.displacementBias,this.wireframe=e.wireframe,this.wireframeLinewidth=e.wireframeLinewidth,this}},Zu=class extends Ea{constructor(e){super(),this.isMeshDistanceMaterial=!0,this.type="MeshDistanceMaterial",this.map=null,this.alphaMap=null,this.displacementMap=null,this.displacementScale=1,this.displacementBias=0,this.setValues(e)}copy(e){return super.copy(e),this.map=e.map,this.alphaMap=e.alphaMap,this.displacementMap=e.displacementMap,this.displacementScale=e.displacementScale,this.displacementBias=e.displacementBias,this}};function Cr(e,t){return!e||e.constructor===t?e:typeof t.BYTES_PER_ELEMENT=="number"?new t(e):Array.prototype.slice.call(e)}function ns(e){return e!==void 0&&e.inTangents!==void 0&&e.outTangents!==void 0}var ba=class{constructor(e,t,i,r){this.parameterPositions=e,this._cachedIndex=0,this.resultBuffer=r!==void 0?r:new t.constructor(i),this.sampleValues=t,this.valueSize=i,this.settings=null,this.DefaultSettings_={}}evaluate(e){let t=this.parameterPositions,i=this._cachedIndex,r=t[i],a=t[i-1];i:{e:{let n;t:{r:if(!(e<r)){for(let s=i+2;;){if(r===void 0){if(e<a)break r;return i=t.length,this._cachedIndex=i,this.copySampleValue_(i-1)}if(i===s)break;if(a=r,r=t[++i],e<r)break e}n=t.length;break t}if(!(e>=a)){let s=t[1];e<s&&(i=2,a=s);for(let o=i-2;;){if(a===void 0)return this._cachedIndex=0,this.copySampleValue_(0);if(i===o)break;if(r=a,a=t[--i-1],e>=a)break e}n=i,i=0;break t}break i}for(;i<n;){let s=i+n>>>1;e<t[s]?n=s:i=s+1}if(r=t[i],a=t[i-1],a===void 0)return this._cachedIndex=0,this.copySampleValue_(0);if(r===void 0)return i=t.length,this._cachedIndex=i,this.copySampleValue_(i-1)}this._cachedIndex=i,this.intervalChanged_(i,a,r)}return this.interpolate_(i,a,e,r)}getSettings_(){return this.settings||this.DefaultSettings_}copySampleValue_(e){let t=this.resultBuffer,i=this.sampleValues,r=this.valueSize,a=e*r;for(let n=0;n!==r;++n)t[n]=i[a+n];return t}interpolate_(){throw new Error("THREE.Interpolant: Call to abstract method.")}intervalChanged_(){}},Ku=class extends ba{constructor(e,t,i,r){super(e,t,i,r),this._weightPrev=-0,this._offsetPrev=-0,this._weightNext=-0,this._offsetNext=-0,this.DefaultSettings_={endingStart:Io,endingEnd:Io}}intervalChanged_(e,t,i){let r=this.parameterPositions,a=e-2,n=e+1,s=r[a],o=r[n];if(s===void 0)switch(this.getSettings_().endingStart){case No:a=e,s=2*t-i;break;case Uo:a=r.length-2,s=t+r[a]-r[a+1];break;default:a=e,s=i}if(o===void 0)switch(this.getSettings_().endingEnd){case No:n=e,o=2*i-t;break;case Uo:n=1,o=i+r[1]-r[0];break;default:n=e-1,o=t}let l=(i-t)*.5,h=this.valueSize;this._weightPrev=l/(t-s),this._weightNext=l/(o-i),this._offsetPrev=a*h,this._offsetNext=n*h}interpolate_(e,t,i,r){let a=this.resultBuffer,n=this.sampleValues,s=this.valueSize,o=e*s,l=o-s,h=this._offsetPrev,u=this._offsetNext,p=this._weightPrev,c=this._weightNext,f=(i-t)/(r-t),_=f*f,M=_*f,A=-p*M+2*p*_-p*f,d=(1+p)*M+(-1.5-2*p)*_+(-.5+p)*f+1,T=(-1-c)*M+(1.5+c)*_+.5*f,w=c*M-c*_;for(let x=0;x!==s;++x)a[x]=A*n[h+x]+d*n[l+x]+T*n[o+x]+w*n[u+x];return a}},$u=class extends ba{constructor(e,t,i,r){super(e,t,i,r)}interpolate_(e,t,i,r){let a=this.resultBuffer,n=this.sampleValues,s=this.valueSize,o=e*s,l=o-s,h=(i-t)/(r-t),u=1-h;for(let p=0;p!==s;++p)a[p]=n[l+p]*u+n[o+p]*h;return a}},ed=class extends ba{constructor(e,t,i,r){super(e,t,i,r)}interpolate_(e){return this.copySampleValue_(e-1)}},td=class extends ba{interpolate_(e,t,i,r){let a=this.resultBuffer,n=this.sampleValues,s=this.valueSize,o=e*s,l=o-s,h=this.inTangents,u=this.outTangents;if(!h||!u){let f=(i-t)/(r-t),_=1-f;for(let M=0;M!==s;++M)a[M]=n[l+M]*_+n[o+M]*f;return a}let p=s*2,c=e-1;for(let f=0;f!==s;++f){let _=n[l+f],M=n[o+f],A=c*p+f*2,d=u[A],T=u[A+1],w=e*p+f*2,x=h[w],E=h[w+1],b=rd(i,t,d,x,r);a[f]=Oh(b,_,T,E,M)}return a}};function Oh(e,t,i,r,a){let n=1-e;return n*n*n*t+3*n*n*e*i+3*n*e*e*r+e*e*e*a}function id(e,t,i,r,a){let n=1-e;return 3*n*n*(i-t)+6*n*e*(r-i)+3*e*e*(a-r)}function rd(e,t,i,r,a){let n=(e-t)/(a-t);for(let s=0;s<8;s++){let o=Oh(n,t,i,r,a)-e;if(Math.abs(o)<1e-10)break;let l=id(n,t,i,r,a);if(Math.abs(l)<1e-10)break;n=Math.max(0,Math.min(1,n-o/l))}return n}var Li=class{constructor(e,t,i,r){if(e===void 0)throw new Error("THREE.KeyframeTrack: track name is undefined");if(t===void 0||t.length===0)throw new Error("THREE.KeyframeTrack: no keyframes in track named "+e);this.name=e,this.times=Cr(t,this.TimeBufferType),this.values=Cr(i,this.ValueBufferType),this.setInterpolation(r||this.DefaultInterpolation)}static toJSON(e){let t=e.constructor,i;if(t.toJSON!==this.toJSON)i=t.toJSON(e);else{i={name:e.name,times:Cr(e.times,Array),values:Cr(e.values,Array)};let r=e.getInterpolation();r!==e.DefaultInterpolation&&(i.interpolation=r),ns(e.settings)&&(i.settings={inTangents:Cr(e.settings.inTangents,Array),outTangents:Cr(e.settings.outTangents,Array)})}return i.type=e.ValueTypeName,i}InterpolantFactoryMethodDiscrete(e){return new ed(this.times,this.values,this.getValueSize(),e)}InterpolantFactoryMethodLinear(e){return new $u(this.times,this.values,this.getValueSize(),e)}InterpolantFactoryMethodSmooth(e){return new Ku(this.times,this.values,this.getValueSize(),e)}InterpolantFactoryMethodBezier(e){let t=new td(this.times,this.values,this.getValueSize(),e);return this.settings&&(t.inTangents=this.settings.inTangents,t.outTangents=this.settings.outTangents),t}setInterpolation(e){let t;switch(e){case _n:t=this.InterpolantFactoryMethodDiscrete;break;case Ks:t=this.InterpolantFactoryMethodLinear;break;case Dn:t=this.InterpolantFactoryMethodSmooth;break;case Lo:t=this.InterpolantFactoryMethodBezier;break}if(t===void 0){let i="unsupported interpolation for "+this.ValueTypeName+" keyframe track named "+this.name;if(this.createInterpolant===void 0)if(e!==this.DefaultInterpolation)this.setInterpolation(this.DefaultInterpolation);else throw new Error(i);return Qe("KeyframeTrack:",i),this}return this.createInterpolant=t,this}getInterpolation(){switch(this.createInterpolant){case this.InterpolantFactoryMethodDiscrete:return _n;case this.InterpolantFactoryMethodLinear:return Ks;case this.InterpolantFactoryMethodSmooth:return Dn;case this.InterpolantFactoryMethodBezier:return Lo}}getValueSize(){return this.values.length/this.times.length}shift(e){if(e!==0){let t=this.times;for(let i=0,r=t.length;i!==r;++i)t[i]+=e}return this}scale(e){if(e!==1){let t=this.times;for(let i=0,r=t.length;i!==r;++i)t[i]*=e;ns(this.settings)&&(ul(this.settings.inTangents,e),ul(this.settings.outTangents,e))}return this}trim(e,t){let i=this.times,r=i.length,a=0,n=r-1;for(;a!==r&&i[a]<e;)++a;for(;n!==-1&&i[n]>t;)--n;if(++n,a!==0||n!==r){a>=n&&(n=Math.max(n,1),a=n-1);let s=this.getValueSize();this.times=i.slice(a,n),this.values=this.values.slice(a*s,n*s)}return this}validate(){let e=!0,t=this.getValueSize();t-Math.floor(t)!==0&&(Xe("KeyframeTrack: Invalid value size in track.",this),e=!1);let i=this.times,r=this.values,a=i.length;a===0&&(Xe("KeyframeTrack: Track is empty.",this),e=!1);let n=null;for(let s=0;s!==a;s++){let o=i[s];if(typeof o=="number"&&isNaN(o)){Xe("KeyframeTrack: Time is not a valid number.",this,s,o),e=!1;break}if(n!==null&&n>o){Xe("KeyframeTrack: Out of order keys.",this,s,o,n),e=!1;break}n=o}if(r!==void 0&&Ic(r))for(let s=0,o=r.length;s!==o;++s){let l=r[s];if(isNaN(l)){Xe("KeyframeTrack: Value is not a valid number.",this,s,l),e=!1;break}}return e}optimize(){let e=this.times.slice(),t=this.values.slice(),i=this.getValueSize(),r=this.getInterpolation()===Dn,a=e.length-1,n=1;for(let s=1;s<a;++s){let o=!1,l=e[s],h=e[s+1];if(l!==h&&(s!==1||l!==e[0]))if(r)o=!0;else{let u=s*i,p=u-i,c=u+i;for(let f=0;f!==i;++f){let _=t[u+f];if(_!==t[p+f]||_!==t[c+f]){o=!0;break}}}if(o){if(s!==n){e[n]=e[s];let u=s*i,p=n*i;for(let c=0;c!==i;++c)t[p+c]=t[u+c]}++n}}if(a>0){e[n]=e[a];for(let s=a*i,o=n*i,l=0;l!==i;++l)t[o+l]=t[s+l];++n}return n!==e.length?(this.times=e.slice(0,n),this.values=t.slice(0,n*i)):(this.times=e,this.values=t),this}clone(){let e=this.times.slice(),t=this.values.slice(),i=this.constructor,r=new i(this.name,e,t);return r.createInterpolant=this.createInterpolant,ns(this.settings)&&(r.settings={inTangents:this.settings.inTangents.slice(),outTangents:this.settings.outTangents.slice()}),r}};function ul(e,t){for(let i=0,r=e.length;i!==r;i+=2)e[i]*=t}Li.prototype.ValueTypeName="";Li.prototype.TimeBufferType=Float32Array;Li.prototype.ValueBufferType=Float32Array;Li.prototype.DefaultInterpolation=Ks;var wa=class extends Li{constructor(e,t,i){super(e,t,i)}};wa.prototype.ValueTypeName="bool";wa.prototype.ValueBufferType=Array;wa.prototype.DefaultInterpolation=_n;wa.prototype.InterpolantFactoryMethodLinear=void 0;wa.prototype.InterpolantFactoryMethodSmooth=void 0;var ad=class extends Li{constructor(e,t,i,r){super(e,t,i,r)}};ad.prototype.ValueTypeName="color";var nd=class extends Li{constructor(e,t,i,r){super(e,t,i,r)}};nd.prototype.ValueTypeName="number";var sd=class extends ba{constructor(e,t,i,r){super(e,t,i,r)}interpolate_(e,t,i,r){let a=this.resultBuffer,n=this.sampleValues,s=this.valueSize,o=(i-t)/(r-t),l=e*s;for(let h=l+s;l!==h;l+=4)bi.slerpFlat(a,0,n,l-s,n,l,o);return a}},zh=class extends Li{constructor(e,t,i,r){super(e,t,i,r)}InterpolantFactoryMethodLinear(e){return new sd(this.times,this.values,this.getValueSize(),e)}};zh.prototype.ValueTypeName="quaternion";zh.prototype.InterpolantFactoryMethodSmooth=void 0;var Ca=class extends Li{constructor(e,t,i){super(e,t,i)}};Ca.prototype.ValueTypeName="string";Ca.prototype.ValueBufferType=Array;Ca.prototype.DefaultInterpolation=_n;Ca.prototype.InterpolantFactoryMethodLinear=void 0;Ca.prototype.InterpolantFactoryMethodSmooth=void 0;var od=class extends Li{constructor(e,t,i,r){super(e,t,i,r)}};od.prototype.ValueTypeName="vector";var ld=class{constructor(e,t,i){let r=this,a=!1,n=0,s=0,o,l=[];this.onStart=void 0,this.onLoad=e,this.onProgress=t,this.onError=i,this._abortController=null,this.itemStart=function(h){s++,a===!1&&r.onStart!==void 0&&r.onStart(h,n,s),a=!0},this.itemEnd=function(h){n++,r.onProgress!==void 0&&r.onProgress(h,n,s),n===s&&(a=!1,r.onLoad!==void 0&&r.onLoad())},this.itemError=function(h){r.onError!==void 0&&r.onError(h)},this.resolveURL=function(h){return h=h.normalize("NFC"),o?o(h):h},this.setURLModifier=function(h){return o=h,this},this.addHandler=function(h,u){return l.push(h,u),this},this.removeHandler=function(h){let u=l.indexOf(h);return u!==-1&&l.splice(u,2),this},this.getHandler=function(h){for(let u=0,p=l.length;u<p;u+=2){let c=l[u],f=l[u+1];if(c.global&&(c.lastIndex=0),c.test(h))return f}return null},this.abort=function(){return this.abortController.abort(),this._abortController=null,this}}get abortController(){return this._abortController||(this._abortController=new AbortController),this._abortController}},hd=new ld,cd=class{constructor(e){this.manager=e!==void 0?e:hd,this.crossOrigin="anonymous",this.withCredentials=!1,this.path="",this.resourcePath="",this.requestHeader={},typeof __THREE_DEVTOOLS__<"u"&&__THREE_DEVTOOLS__.dispatchEvent(new CustomEvent("observe",{detail:this}))}load(){}loadAsync(e,t){let i=this;return new Promise(function(r,a){i.load(e,r,t,a)})}parse(){}setCrossOrigin(e){return this.crossOrigin=e,this}setWithCredentials(e){return this.withCredentials=e,this}setPath(e){return this.path=e,this}setResourcePath(e){return this.resourcePath=e,this}setRequestHeader(e){return this.requestHeader=e,this}abort(){return this}};cd.DEFAULT_MATERIAL_NAME="__DEFAULT";var Hh=class extends oi{constructor(e,t=1){super(),this.isLight=!0,this.type="Light",this.color=new Ke(e),this.intensity=t}copy(e,t){return super.copy(e,t),this.color.copy(e.color),this.intensity=e.intensity,this}toJSON(e){let t=super.toJSON(e);return t.object.color=this.color.getHex(),t.object.intensity=this.intensity,t}},ss=new xt,dl=new F,pl=new F,ud=class{constructor(e){this.camera=e,this.intensity=1,this.bias=0,this.biasNode=null,this.normalBias=0,this.radius=1,this.blurSamples=8,this.mapSize=new _e(512,512),this.mapType=ri,this.map=null,this.mapPass=null,this.matrix=new xt,this.autoUpdate=!0,this.needsUpdate=!1,this._frustum=new xo,this._frameExtents=new _e(1,1),this._viewportCount=1,this._viewports=[new Dt(0,0,1,1)]}getViewportCount(){return this._viewportCount}getCamera(){return this.camera}getFrustum(){return this._frustum}updateMatrices(e){let t=this.camera;dl.setFromMatrixPosition(e.matrixWorld),t.position.copy(dl),pl.setFromMatrixPosition(e.target.matrixWorld),t.lookAt(pl),t.updateMatrixWorld(),this._updateMatrix(t,this.matrix,this._frustum)}_updateMatrix(e,t,i,r){ss.multiplyMatrices(e.projectionMatrix,e.matrixWorldInverse),i.setFromProjectionMatrix(ss,e.coordinateSystem,e.reversedDepth);let a=this._frameExtents,n=r?r.z/a.x:1,s=r?r.w/a.y:1,o=r?r.x/a.x:0,l=r?r.y/a.y:0;e.coordinateSystem===ga||e.reversedDepth?t.set(.5*n,0,0,.5*n+o,0,.5*s,0,.5*s+l,0,0,1,0,0,0,0,1):t.set(.5*n,0,0,.5*n+o,0,.5*s,0,.5*s+l,0,0,.5,.5,0,0,0,1),t.multiply(ss)}getViewport(e){return this._viewports[e]}getFrameExtents(){return this._frameExtents}dispose(){this.map&&this.map.dispose(),this.mapPass&&this.mapPass.dispose()}copy(e){return this.camera=e.camera.clone(),this.intensity=e.intensity,this.bias=e.bias,this.radius=e.radius,this.autoUpdate=e.autoUpdate,this.needsUpdate=e.needsUpdate,this.normalBias=e.normalBias,this.blurSamples=e.blurSamples,this.mapSize.copy(e.mapSize),this.biasNode=e.biasNode,this}clone(){return new this.constructor().copy(this)}toJSON(){let e={};return e.intensity=this.intensity,e.bias=this.bias,e.normalBias=this.normalBias,e.radius=this.radius,e.blurSamples=this.blurSamples,e.mapSize=this.mapSize.toArray(),e.camera=this.camera.toJSON(!1).object,delete e.camera.matrix,e}},en=new F,tn=new bi,Mi=new F,Gh=class extends oi{constructor(){super(),this.isCamera=!0,this.type="Camera",this.matrixWorldInverse=new xt,this.projectionMatrix=new xt,this.projectionMatrixInverse=new xt,this.coordinateSystem=Ti,this._reversedDepth=!1}get reversedDepth(){return this._reversedDepth}copy(e,t){return super.copy(e,t),this.matrixWorldInverse.copy(e.matrixWorldInverse),this.projectionMatrix.copy(e.projectionMatrix),this.projectionMatrixInverse.copy(e.projectionMatrixInverse),this.coordinateSystem=e.coordinateSystem,this}getWorldDirection(e){return super.getWorldDirection(e).negate()}updateMatrixWorld(e){super.updateMatrixWorld(e),this.matrixWorld.decompose(en,tn,Mi),Mi.x===1&&Mi.y===1&&Mi.z===1?this.matrixWorldInverse.copy(this.matrixWorld).invert():this.matrixWorldInverse.compose(en,tn,Mi.set(1,1,1)).invert()}updateWorldMatrix(e,t,i=!1){super.updateWorldMatrix(e,t,i),this.matrixWorld.decompose(en,tn,Mi),Mi.x===1&&Mi.y===1&&Mi.z===1?this.matrixWorldInverse.copy(this.matrixWorld).invert():this.matrixWorldInverse.compose(en,tn,Mi.set(1,1,1)).invert()}clone(){return new this.constructor().copy(this)}},qi=new F,fl=new _e,Al=new _e,ii=class extends Gh{constructor(e=50,t=1,i=.1,r=2e3){super(),this.isPerspectiveCamera=!0,this.type="PerspectiveCamera",this.fov=e,this.zoom=1,this.near=i,this.far=r,this.focus=10,this.aspect=t,this.view=null,this.filmGauge=35,this.filmOffset=0,this.updateProjectionMatrix()}copy(e,t){return super.copy(e,t),this.fov=e.fov,this.zoom=e.zoom,this.near=e.near,this.far=e.far,this.focus=e.focus,this.aspect=e.aspect,this.view=e.view===null?null:Object.assign({},e.view),this.filmGauge=e.filmGauge,this.filmOffset=e.filmOffset,this}setFocalLength(e){let t=.5*this.getFilmHeight()/e;this.fov=eo*2*Math.atan(t),this.updateProjectionMatrix()}getFocalLength(){let e=Math.tan(Nn*.5*this.fov);return .5*this.getFilmHeight()/e}getEffectiveFOV(){return eo*2*Math.atan(Math.tan(Nn*.5*this.fov)/this.zoom)}getFilmWidth(){return this.filmGauge*Math.min(this.aspect,1)}getFilmHeight(){return this.filmGauge/Math.max(this.aspect,1)}getViewBounds(e,t,i){qi.set(-1,-1,.5).applyMatrix4(this.projectionMatrixInverse),t.set(qi.x,qi.y).multiplyScalar(-e/qi.z),qi.set(1,1,.5).applyMatrix4(this.projectionMatrixInverse),i.set(qi.x,qi.y).multiplyScalar(-e/qi.z)}getViewSize(e,t){return this.getViewBounds(e,fl,Al),t.subVectors(Al,fl)}setViewOffset(e,t,i,r,a,n){this.aspect=e/t,this.view===null&&(this.view={enabled:!0,fullWidth:1,fullHeight:1,offsetX:0,offsetY:0,width:1,height:1}),this.view.enabled=!0,this.view.fullWidth=e,this.view.fullHeight=t,this.view.offsetX=i,this.view.offsetY=r,this.view.width=a,this.view.height=n,this.updateProjectionMatrix()}clearViewOffset(){this.view!==null&&(this.view.enabled=!1),this.updateProjectionMatrix()}updateProjectionMatrix(){let e=this.near,t=e*Math.tan(Nn*.5*this.fov)/this.zoom,i=2*t,r=this.aspect*i,a=-.5*r,n=this.view;if(this.view!==null&&this.view.enabled){let o=n.fullWidth,l=n.fullHeight;a+=n.offsetX*r/o,t-=n.offsetY*i/l,r*=n.width/o,i*=n.height/l}let s=this.filmOffset;s!==0&&(a+=e*s/this.getFilmWidth()),this.projectionMatrix.makePerspective(a,a+r,t,t-i,e,this.far,this.coordinateSystem,this.reversedDepth),this.projectionMatrixInverse.copy(this.projectionMatrix).invert()}toJSON(e){let t=super.toJSON(e);return t.object.fov=this.fov,t.object.zoom=this.zoom,t.object.near=this.near,t.object.far=this.far,t.object.focus=this.focus,t.object.aspect=this.aspect,this.view!==null&&(t.object.view=Object.assign({},this.view)),t.object.filmGauge=this.filmGauge,t.object.filmOffset=this.filmOffset,t}},Eo=class extends Gh{constructor(e=-1,t=1,i=1,r=-1,a=.1,n=2e3){super(),this.isOrthographicCamera=!0,this.type="OrthographicCamera",this.zoom=1,this.view=null,this.left=e,this.right=t,this.top=i,this.bottom=r,this.near=a,this.far=n,this.updateProjectionMatrix()}copy(e,t){return super.copy(e,t),this.left=e.left,this.right=e.right,this.top=e.top,this.bottom=e.bottom,this.near=e.near,this.far=e.far,this.zoom=e.zoom,this.view=e.view===null?null:Object.assign({},e.view),this}setViewOffset(e,t,i,r,a,n){this.view===null&&(this.view={enabled:!0,fullWidth:1,fullHeight:1,offsetX:0,offsetY:0,width:1,height:1}),this.view.enabled=!0,this.view.fullWidth=e,this.view.fullHeight=t,this.view.offsetX=i,this.view.offsetY=r,this.view.width=a,this.view.height=n,this.updateProjectionMatrix()}clearViewOffset(){this.view!==null&&(this.view.enabled=!1),this.updateProjectionMatrix()}updateProjectionMatrix(){let e=(this.right-this.left)/(2*this.zoom),t=(this.top-this.bottom)/(2*this.zoom),i=(this.right+this.left)/2,r=(this.top+this.bottom)/2,a=i-e,n=i+e,s=r+t,o=r-t;if(this.view!==null&&this.view.enabled){let l=(this.right-this.left)/this.view.fullWidth/this.zoom,h=(this.top-this.bottom)/this.view.fullHeight/this.zoom;a+=l*this.view.offsetX,n=a+l*this.view.width,s-=h*this.view.offsetY,o=s-h*this.view.height}this.projectionMatrix.makeOrthographic(a,n,s,o,this.near,this.far,this.coordinateSystem,this.reversedDepth),this.projectionMatrixInverse.copy(this.projectionMatrix).invert()}toJSON(e){let t=super.toJSON(e);return t.object.zoom=this.zoom,t.object.left=this.left,t.object.right=this.right,t.object.top=this.top,t.object.bottom=this.bottom,t.object.near=this.near,t.object.far=this.far,this.view!==null&&(t.object.view=Object.assign({},this.view)),t}},dd=class extends ud{constructor(){super(new Eo(-5,5,5,-5,.5,500)),this.isDirectionalLightShadow=!0}},pd=class extends Hh{constructor(e,t){super(e,t),this.isDirectionalLight=!0,this.type="DirectionalLight",this.position.copy(oi.DEFAULT_UP),this.updateMatrix(),this.target=new oi,this.shadow=new dd}dispose(){super.dispose(),this.shadow.dispose()}copy(e){return super.copy(e),this.target=e.target.clone(),this.shadow=e.shadow.clone(),this}toJSON(e){let t=super.toJSON(e);return t.object.shadow=this.shadow.toJSON(),t.object.target=this.target.uuid,t}},fd=class extends Hh{constructor(e,t){super(e,t),this.isAmbientLight=!0,this.type="AmbientLight"}},Rr=-90,Pr=1,Ad=class extends oi{constructor(e,t,i){super(),this.type="CubeCamera",this.renderTarget=i,this.coordinateSystem=null,this.activeMipmapLevel=0;let r=new ii(Rr,Pr,e,t);r.layers=this.layers,this.add(r);let a=new ii(Rr,Pr,e,t);a.layers=this.layers,this.add(a);let n=new ii(Rr,Pr,e,t);n.layers=this.layers,this.add(n);let s=new ii(Rr,Pr,e,t);s.layers=this.layers,this.add(s);let o=new ii(Rr,Pr,e,t);o.layers=this.layers,this.add(o);let l=new ii(Rr,Pr,e,t);l.layers=this.layers,this.add(l)}updateCoordinateSystem(){let e=this.coordinateSystem,t=this.children.concat(),[i,r,a,n,s,o]=t;for(let l of t)this.remove(l);if(e===Ti)i.up.set(0,1,0),i.lookAt(1,0,0),r.up.set(0,1,0),r.lookAt(-1,0,0),a.up.set(0,0,-1),a.lookAt(0,1,0),n.up.set(0,0,1),n.lookAt(0,-1,0),s.up.set(0,1,0),s.lookAt(0,0,1),o.up.set(0,1,0),o.lookAt(0,0,-1);else if(e===ga)i.up.set(0,-1,0),i.lookAt(-1,0,0),r.up.set(0,-1,0),r.lookAt(1,0,0),a.up.set(0,0,1),a.lookAt(0,1,0),n.up.set(0,0,-1),n.lookAt(0,-1,0),s.up.set(0,-1,0),s.lookAt(0,0,1),o.up.set(0,-1,0),o.lookAt(0,0,-1);else throw new Error("THREE.CubeCamera.updateCoordinateSystem(): Invalid coordinate system: "+e);for(let l of t)this.add(l),l.updateMatrixWorld()}update(e,t){this.parent===null&&this.updateMatrixWorld();let{renderTarget:i,activeMipmapLevel:r}=this;this.coordinateSystem!==e.coordinateSystem&&(this.coordinateSystem=e.coordinateSystem,this.updateCoordinateSystem());let[a,n,s,o,l,h]=this.children,u=e.getRenderTarget(),p=e.getActiveCubeFace(),c=e.getActiveMipmapLevel(),f=e.xr.enabled;e.xr.enabled=!1;let _=i.texture.generateMipmaps;i.texture.generateMipmaps=!1;let M=!1;e.isWebGLRenderer===!0?M=e.state.buffers.depth.getReversed():M=e.reversedDepthBuffer,e.setRenderTarget(i,0,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,a),e.setRenderTarget(i,1,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,n),e.setRenderTarget(i,2,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,s),e.setRenderTarget(i,3,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,o),e.setRenderTarget(i,4,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,l),i.texture.generateMipmaps=_,e.setRenderTarget(i,5,r),M&&e.autoClear===!1&&e.clearDepth(),e.render(t,h),e.setRenderTarget(u,p,c),e.xr.enabled=f,i.texture.needsPMREMUpdate=!0}},md=class extends ii{constructor(e=[]){super(),this.isArrayCamera=!0,this.isMultiViewCamera=!1,this.cameras=e}},To="\\[\\]\\.:\\/",gd=new RegExp("["+To+"]","g"),bo="[^"+To+"]",vd="[^"+To.replace("\\.","")+"]",_d=/((?:WC+[\/:])*)/.source.replace("WC",bo),Md=/(WCOD+)?/.source.replace("WCOD",vd),xd=/(?:\.(WC+)(?:\[(.+)\])?)?/.source.replace("WC",bo),Sd=/\.(WC+)(?:\[(.+)\])?/.source.replace("WC",bo),yd=new RegExp("^"+_d+Md+xd+Sd+"$"),Ed=["material","materials","bones","map"],Td=class{constructor(e,t,i){let r=i||wt.parseTrackName(t);this._targetGroup=e,this._bindings=e.subscribe_(t,r)}getValue(e,t){this.bind();let i=this._targetGroup.nCachedObjects_,r=this._bindings[i];r!==void 0&&r.getValue(e,t)}setValue(e,t){let i=this._bindings;for(let r=this._targetGroup.nCachedObjects_,a=i.length;r!==a;++r)i[r].setValue(e,t)}bind(){let e=this._bindings;for(let t=this._targetGroup.nCachedObjects_,i=e.length;t!==i;++t)e[t].bind()}unbind(){let e=this._bindings;for(let t=this._targetGroup.nCachedObjects_,i=e.length;t!==i;++t)e[t].unbind()}},wt=class Nr{constructor(t,i,r){this.path=i,this.parsedPath=r||Nr.parseTrackName(i),this.node=Nr.findNode(t,this.parsedPath.nodeName),this.rootNode=t,this.getValue=this._getValue_unbound,this.setValue=this._setValue_unbound}static create(t,i,r){return t&&t.isAnimationObjectGroup?new Nr.Composite(t,i,r):new Nr(t,i,r)}static sanitizeNodeName(t){return t.replace(/\s/g,"_").replace(gd,"")}static parseTrackName(t){let i=yd.exec(t);if(i===null)throw new Error("THREE.PropertyBinding: Cannot parse trackName: "+t);let r={nodeName:i[2],objectName:i[3],objectIndex:i[4],propertyName:i[5],propertyIndex:i[6]},a=r.nodeName&&r.nodeName.lastIndexOf(".");if(a!==void 0&&a!==-1){let n=r.nodeName.substring(a+1);Ed.indexOf(n)!==-1&&(r.nodeName=r.nodeName.substring(0,a),r.objectName=n)}if(r.propertyName===null||r.propertyName.length===0)throw new Error("THREE.PropertyBinding: can not parse propertyName from trackName: "+t);return r}static findNode(t,i){if(i===void 0||i===""||i==="."||i===-1||i===t.name||i===t.uuid)return t;if(t.skeleton){let r=t.skeleton.getBoneByName(i);if(r!==void 0)return r}if(t.children){let r=function(n){for(let s=0;s<n.length;s++){let o=n[s];if(o.name===i||o.uuid===i)return o;let l=r(o.children);if(l)return l}return null},a=r(t.children);if(a)return a}return null}_getValue_unavailable(){}_setValue_unavailable(){}_getValue_direct(t,i){t[i]=this.targetObject[this.propertyName]}_getValue_array(t,i){let r=this.resolvedProperty;for(let a=0,n=r.length;a!==n;++a)t[i++]=r[a]}_getValue_arrayElement(t,i){t[i]=this.resolvedProperty[this.propertyIndex]}_getValue_toArray(t,i){this.resolvedProperty.toArray(t,i)}_setValue_direct(t,i){this.targetObject[this.propertyName]=t[i]}_setValue_direct_setNeedsUpdate(t,i){this.targetObject[this.propertyName]=t[i],this.targetObject.needsUpdate=!0}_setValue_direct_setMatrixWorldNeedsUpdate(t,i){this.targetObject[this.propertyName]=t[i],this.targetObject.matrixWorldNeedsUpdate=!0}_setValue_array(t,i){let r=this.resolvedProperty;for(let a=0,n=r.length;a!==n;++a)r[a]=t[i++]}_setValue_array_setNeedsUpdate(t,i){let r=this.resolvedProperty;for(let a=0,n=r.length;a!==n;++a)r[a]=t[i++];this.targetObject.needsUpdate=!0}_setValue_array_setMatrixWorldNeedsUpdate(t,i){let r=this.resolvedProperty;for(let a=0,n=r.length;a!==n;++a)r[a]=t[i++];this.targetObject.matrixWorldNeedsUpdate=!0}_setValue_arrayElement(t,i){this.resolvedProperty[this.propertyIndex]=t[i]}_setValue_arrayElement_setNeedsUpdate(t,i){this.resolvedProperty[this.propertyIndex]=t[i],this.targetObject.needsUpdate=!0}_setValue_arrayElement_setMatrixWorldNeedsUpdate(t,i){this.resolvedProperty[this.propertyIndex]=t[i],this.targetObject.matrixWorldNeedsUpdate=!0}_setValue_fromArray(t,i){this.resolvedProperty.fromArray(t,i)}_setValue_fromArray_setNeedsUpdate(t,i){this.resolvedProperty.fromArray(t,i),this.targetObject.needsUpdate=!0}_setValue_fromArray_setMatrixWorldNeedsUpdate(t,i){this.resolvedProperty.fromArray(t,i),this.targetObject.matrixWorldNeedsUpdate=!0}_getValue_unbound(t,i){this.bind(),this.getValue(t,i)}_setValue_unbound(t,i){this.bind(),this.setValue(t,i)}bind(){let t=this.node,i=this.parsedPath,r=i.objectName,a=i.propertyName,n=i.propertyIndex;if(t||(t=Nr.findNode(this.rootNode,i.nodeName),this.node=t),this.getValue=this._getValue_unavailable,this.setValue=this._setValue_unavailable,!t){Qe("PropertyBinding: No target node found for track: "+this.path+".");return}if(r){let h=i.objectIndex;switch(r){case"materials":if(!t.material){Xe("PropertyBinding: Can not bind to material as node does not have a material.",this);return}if(!t.material.materials){Xe("PropertyBinding: Can not bind to material.materials as node.material does not have a materials array.",this);return}t=t.material.materials;break;case"bones":if(!t.skeleton){Xe("PropertyBinding: Can not bind to bones as node does not have a skeleton.",this);return}t=t.skeleton.bones;for(let u=0;u<t.length;u++)if(t[u].name===h){h=u;break}break;case"map":if("map"in t){t=t.map;break}if(!t.material){Xe("PropertyBinding: Can not bind to material as node does not have a material.",this);return}if(!t.material.map){Xe("PropertyBinding: Can not bind to material.map as node.material does not have a map.",this);return}t=t.material.map;break;default:if(t[r]===void 0){Xe("PropertyBinding: Can not bind to objectName of node undefined.",this);return}t=t[r]}if(h!==void 0){if(t[h]===void 0){Xe("PropertyBinding: Trying to bind to objectIndex of objectName, but is undefined.",this,t);return}t=t[h]}}let s=t[a];if(s===void 0){let h=i.nodeName;Xe("PropertyBinding: Trying to update property for track: "+h+"."+a+" but it wasn't found.",t);return}let o=this.Versioning.None;this.targetObject=t,t.isMaterial===!0?o=this.Versioning.NeedsUpdate:t.isObject3D===!0&&(o=this.Versioning.MatrixWorldNeedsUpdate);let l=this.BindingType.Direct;if(n!==void 0){if(a==="morphTargetInfluences"){if(!t.geometry){Xe("PropertyBinding: Can not bind to morphTargetInfluences because node does not have a geometry.",this);return}if(!t.geometry.morphAttributes){Xe("PropertyBinding: Can not bind to morphTargetInfluences because node does not have a geometry.morphAttributes.",this);return}t.morphTargetDictionary[n]!==void 0&&(n=t.morphTargetDictionary[n])}l=this.BindingType.ArrayElement,this.resolvedProperty=s,this.propertyIndex=n}else s.fromArray!==void 0&&s.toArray!==void 0?(l=this.BindingType.HasFromToArray,this.resolvedProperty=s):Array.isArray(s)?(l=this.BindingType.EntireArray,this.resolvedProperty=s):this.propertyName=a;this.getValue=this.GetterByBindingType[l],this.setValue=this.SetterByBindingTypeAndVersioning[l][o]}unbind(){this.node=null,this.getValue=this._getValue_unbound,this.setValue=this._setValue_unbound}};wt.Composite=Td;wt.prototype.BindingType={Direct:0,EntireArray:1,ArrayElement:2,HasFromToArray:3};wt.prototype.Versioning={None:0,NeedsUpdate:1,MatrixWorldNeedsUpdate:2};wt.prototype.GetterByBindingType=[wt.prototype._getValue_direct,wt.prototype._getValue_array,wt.prototype._getValue_arrayElement,wt.prototype._getValue_toArray];wt.prototype.SetterByBindingTypeAndVersioning=[[wt.prototype._setValue_direct,wt.prototype._setValue_direct_setNeedsUpdate,wt.prototype._setValue_direct_setMatrixWorldNeedsUpdate],[wt.prototype._setValue_array,wt.prototype._setValue_array_setNeedsUpdate,wt.prototype._setValue_array_setMatrixWorldNeedsUpdate],[wt.prototype._setValue_arrayElement,wt.prototype._setValue_arrayElement_setNeedsUpdate,wt.prototype._setValue_arrayElement_setMatrixWorldNeedsUpdate],[wt.prototype._setValue_fromArray,wt.prototype._setValue_fromArray_setNeedsUpdate,wt.prototype._setValue_fromArray_setMatrixWorldNeedsUpdate]];var Ug=new Float32Array(1),bd=class{constructor(t,i,r,a){this.elements=[1,0,0,1],t!==void 0&&this.set(t,i,r,a)}identity(){return this.set(1,0,0,1),this}fromArray(t,i=0){for(let r=0;r<4;r++)this.elements[r]=t[r+i];return this}set(t,i,r,a){let n=this.elements;return n[0]=t,n[2]=i,n[1]=r,n[3]=a,this}};bd.prototype.isMatrix2=!0;function ml(e,t,i,r){let a=wd(r);switch(i){case eh:return e*t;case fo:return e*t/a.components*a.byteLength;case Ao:return e*t/a.components*a.byteLength;case ur:return e*t*2/a.components*a.byteLength;case mo:return e*t*2/a.components*a.byteLength;case th:return e*t*3/a.components*a.byteLength;case mi:return e*t*4/a.components*a.byteLength;case go:return e*t*4/a.components*a.byteLength;case hn:case cn:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*8;case un:case dn:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*16;case ys:case Ts:return Math.max(e,16)*Math.max(t,8)/4;case Ss:case Es:return Math.max(e,8)*Math.max(t,8)/2;case bs:case ws:case Rs:case Ps:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*8;case Cs:case gn:case Ds:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*16;case Ls:return Math.floor((e+3)/4)*Math.floor((t+3)/4)*16;case Is:return Math.floor((e+4)/5)*Math.floor((t+3)/4)*16;case Ns:return Math.floor((e+4)/5)*Math.floor((t+4)/5)*16;case Us:return Math.floor((e+5)/6)*Math.floor((t+4)/5)*16;case Bs:return Math.floor((e+5)/6)*Math.floor((t+5)/6)*16;case Fs:return Math.floor((e+7)/8)*Math.floor((t+4)/5)*16;case Os:return Math.floor((e+7)/8)*Math.floor((t+5)/6)*16;case zs:return Math.floor((e+7)/8)*Math.floor((t+7)/8)*16;case Hs:return Math.floor((e+9)/10)*Math.floor((t+4)/5)*16;case Gs:return Math.floor((e+9)/10)*Math.floor((t+5)/6)*16;case Vs:return Math.floor((e+9)/10)*Math.floor((t+7)/8)*16;case ks:return Math.floor((e+9)/10)*Math.floor((t+9)/10)*16;case Ws:return Math.floor((e+11)/12)*Math.floor((t+9)/10)*16;case Qs:return Math.floor((e+11)/12)*Math.floor((t+11)/12)*16;case Xs:case js:case Ys:return Math.ceil(e/4)*Math.ceil(t/4)*16;case qs:case Js:return Math.ceil(e/4)*Math.ceil(t/4)*8;case vn:case Zs:return Math.ceil(e/4)*Math.ceil(t/4)*16}throw new Error(`Unable to determine texture byte length for ${i} format.`)}function wd(e){switch(e){case ri:case Jl:return{byteLength:1,components:1};case Aa:case Zl:case Ri:return{byteLength:2,components:1};case uo:case po:return{byteLength:2,components:4};case Ci:case co:case Ai:return{byteLength:4,components:1};case Kl:case $l:return{byteLength:4,components:3}}throw new Error(`THREE.TextureUtils: Unknown texture type ${e}.`)}typeof __THREE_DEVTOOLS__<"u"&&__THREE_DEVTOOLS__.dispatchEvent(new CustomEvent("register",{detail:{revision:"186"}}));typeof window<"u"&&(window.__THREE__?Qe("WARNING: Multiple instances of Three.js being imported."):window.__THREE__="186");function Vh(){let e=null,t=!1,i=null,r=null;function a(n,s){r=e.requestAnimationFrame(a),i(n,s)}return{start:function(){t!==!0&&i!==null&&e!==null&&(r=e.requestAnimationFrame(a),t=!0)},stop:function(){e!==null&&e.cancelAnimationFrame(r),t=!1},setAnimationLoop:function(n){i=n},setContext:function(n){e=n}}}function Cd(e){let t=new WeakMap;function i(o,l){let h=o.array,u=o.usage,p=h.byteLength,c=e.createBuffer();e.bindBuffer(l,c),e.bufferData(l,h,u),o.onUploadCallback();let f;if(h instanceof Float32Array)f=e.FLOAT;else if(typeof Float16Array<"u"&&h instanceof Float16Array)f=e.HALF_FLOAT;else if(h instanceof Uint16Array)o.isFloat16BufferAttribute?f=e.HALF_FLOAT:f=e.UNSIGNED_SHORT;else if(h instanceof Int16Array)f=e.SHORT;else if(h instanceof Uint32Array)f=e.UNSIGNED_INT;else if(h instanceof Int32Array)f=e.INT;else if(h instanceof Int8Array)f=e.BYTE;else if(h instanceof Uint8Array)f=e.UNSIGNED_BYTE;else if(h instanceof Uint8ClampedArray)f=e.UNSIGNED_BYTE;else throw new Error("THREE.WebGLAttributes: Unsupported buffer data format: "+h);return{buffer:c,type:f,bytesPerElement:h.BYTES_PER_ELEMENT,version:o.version,size:p}}function r(o,l,h){let u=l.array,p=l.updateRanges;if(e.bindBuffer(h,o),p.length===0)e.bufferSubData(h,0,u);else{p.sort((f,_)=>f.start-_.start);let c=0;for(let f=1;f<p.length;f++){let _=p[c],M=p[f];M.start<=_.start+_.count+1?_.count=Math.max(_.count,M.start+M.count-_.start):(++c,p[c]=M)}p.length=c+1;for(let f=0,_=p.length;f<_;f++){let M=p[f];e.bufferSubData(h,M.start*u.BYTES_PER_ELEMENT,u,M.start,M.count)}l.clearUpdateRanges()}l.onUploadCallback()}function a(o){return o.isInterleavedBufferAttribute&&(o=o.data),t.get(o)}function n(o){o.isInterleavedBufferAttribute&&(o=o.data);let l=t.get(o);l&&(e.deleteBuffer(l.buffer),t.delete(o))}function s(o,l){if(o.isInterleavedBufferAttribute&&(o=o.data),o.isGLBufferAttribute){let u=t.get(o);(!u||u.version<o.version)&&t.set(o,{buffer:o.buffer,type:o.type,bytesPerElement:o.elementSize,version:o.version});return}let h=t.get(o);if(h===void 0)t.set(o,i(o,l));else if(h.version<o.version){if(h.size!==o.array.byteLength)throw new Error("THREE.WebGLAttributes: The size of the buffer attribute's array buffer does not match the original size. Resizing buffer attributes is not supported.");r(h.buffer,o,l),h.version=o.version}}return{get:a,remove:n,update:s}}var Rd=`#ifdef USE_ALPHAHASH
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
#endif`,Ld=`#ifdef USE_ALPHAMAP
	uniform sampler2D alphaMap;
#endif`,Id=`#ifdef USE_ALPHATEST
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
#endif`,zd=`vec3 transformed = vec3( position );
#ifdef USE_ALPHAHASH
	vPosition = vec3( position );
#endif`,Hd=`vec3 objectNormal = vec3( normal );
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
#endif`,qd=`#if defined( USE_COLOR ) || defined( USE_COLOR_ALPHA )
	varying vec4 vColor;
#endif`,Jd=`#if defined( USE_COLOR ) || defined( USE_COLOR_ALPHA ) || defined( USE_INSTANCING_COLOR ) || defined( USE_BATCHING_COLOR )
	varying vec4 vColor;
#endif`,Zd=`#if defined( USE_COLOR ) || defined( USE_COLOR_ALPHA ) || defined( USE_INSTANCING_COLOR ) || defined( USE_BATCHING_COLOR )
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
#endif`,Kd=`#define PI 3.141592653589793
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
#endif`,fp=`#ifdef USE_FOG
	#ifdef FOG_EXP2
		float fogFactor = 1.0 - exp( - fogDensity * fogDensity * vFogDepth * vFogDepth );
	#else
		float fogFactor = smoothstep( fogNear, fogFar, vFogDepth );
	#endif
	gl_FragColor.rgb = mix( gl_FragColor.rgb, fogColor, fogFactor );
#endif`,Ap=`#ifdef USE_FOG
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
material.specularStrength = specularStrength;`,Tp=`varying vec3 vViewPosition;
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
#define RE_IndirectDiffuse		RE_IndirectDiffuse_BlinnPhong`,bp=`PhysicalMaterial material;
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
#endif`,wp=`uniform sampler2D dfgLUT;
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
#endif`,Lp=`#if defined( USE_LOGARITHMIC_DEPTH_BUFFER )
	gl_FragDepth = vIsPerspective == 0.0 ? gl_FragCoord.z : log2( vFragDepth ) * logDepthBufFC * 0.5;
#endif`,Ip=`#if defined( USE_LOGARITHMIC_DEPTH_BUFFER )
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
#endif`,zp=`#if defined( USE_POINTS_UV )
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
#endif`,Hp=`float metalnessFactor = metalness;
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
#endif`,qp=`#ifndef FLAT_SHADED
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
#endif`,Zp=`#ifndef FLAT_SHADED
	vNormal = normalize( transformedNormal );
	#ifdef USE_TANGENT
		vTangent = normalize( transformedTangent );
		vBitangent = normalize( cross( vNormal, vTangent ) * tangent.w );
		#ifdef FLIP_SIDED
			vBitangent = - vBitangent;
		#endif
	#endif
#endif`,Kp=`#ifdef USE_NORMALMAP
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
#endif`,ef=`#ifdef USE_CLEARCOAT_NORMALMAP
	vec3 clearcoatMapN = texture2D( clearcoatNormalMap, vClearcoatNormalMapUv ).xyz * 2.0 - 1.0;
	clearcoatMapN.xy *= clearcoatNormalScale;
	clearcoatNormal = normalize( tbn2 * clearcoatMapN );
#endif`,tf=`#ifdef USE_CLEARCOATMAP
	uniform sampler2D clearcoatMap;
#endif
#ifdef USE_CLEARCOAT_NORMALMAP
	uniform sampler2D clearcoatNormalMap;
	uniform vec2 clearcoatNormalScale;
#endif
#ifdef USE_CLEARCOAT_ROUGHNESSMAP
	uniform sampler2D clearcoatRoughnessMap;
#endif`,rf=`#ifdef USE_IRIDESCENCEMAP
	uniform sampler2D iridescenceMap;
#endif
#ifdef USE_IRIDESCENCE_THICKNESSMAP
	uniform sampler2D iridescenceThicknessMap;
#endif`,af=`#ifdef OPAQUE
diffuseColor.a = 1.0;
#endif
#ifdef USE_TRANSMISSION
diffuseColor.a *= material.transmissionAlpha;
#endif
gl_FragColor = vec4( outgoingLight, diffuseColor.a );`,nf=`vec3 packNormalToRGB( const in vec3 normal ) {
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
}`,sf=`#ifdef PREMULTIPLIED_ALPHA
	gl_FragColor.rgb *= gl_FragColor.a;
#endif`,of=`vec4 mvPosition = vec4( transformed, 1.0 );
#ifdef USE_BATCHING
	mvPosition = batchingMatrix * mvPosition;
#endif
#ifdef USE_INSTANCING
	mvPosition = instanceMatrix * mvPosition;
#endif
mvPosition = modelViewMatrix * mvPosition;
gl_Position = projectionMatrix * mvPosition;`,lf=`#ifdef DITHERING
	gl_FragColor.rgb = dithering( gl_FragColor.rgb );
#endif`,hf=`#ifdef DITHERING
	vec3 dithering( vec3 color ) {
		float grid_position = rand( gl_FragCoord.xy );
		vec3 dither_shift_RGB = vec3( 0.25 / 255.0, -0.25 / 255.0, 0.25 / 255.0 );
		dither_shift_RGB = mix( 2.0 * dither_shift_RGB, -2.0 * dither_shift_RGB, grid_position );
		return color + dither_shift_RGB;
	}
#endif`,cf=`float roughnessFactor = roughness;
#ifdef USE_ROUGHNESSMAP
	vec4 texelRoughness = texture2D( roughnessMap, vRoughnessMapUv );
	roughnessFactor *= texelRoughness.g;
#endif`,uf=`#ifdef USE_ROUGHNESSMAP
	uniform sampler2D roughnessMap;
#endif`,df=`#if NUM_SPOT_LIGHT_COORDS > 0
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
#endif`,pf=`#if NUM_SPOT_LIGHT_COORDS > 0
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
#endif`,ff=`#if ( defined( USE_SHADOWMAP ) && ( NUM_DIR_LIGHT_SHADOWS > 0 || NUM_SUN_LIGHT_SHADOWS > 0 || NUM_POINT_LIGHT_SHADOWS > 0 ) ) || ( NUM_SPOT_LIGHT_COORDS > 0 )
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
#endif`,Af=`float getShadowMask() {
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
}`,mf=`#ifdef USE_SKINNING
	mat4 boneMatX = getBoneMatrix( skinIndex.x );
	mat4 boneMatY = getBoneMatrix( skinIndex.y );
	mat4 boneMatZ = getBoneMatrix( skinIndex.z );
	mat4 boneMatW = getBoneMatrix( skinIndex.w );
#endif`,gf=`#ifdef USE_SKINNING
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
#endif`,vf=`#ifdef USE_SKINNING
	vec4 skinVertex = bindMatrix * vec4( transformed, 1.0 );
	vec4 skinned = vec4( 0.0 );
	skinned += boneMatX * skinVertex * skinWeight.x;
	skinned += boneMatY * skinVertex * skinWeight.y;
	skinned += boneMatZ * skinVertex * skinWeight.z;
	skinned += boneMatW * skinVertex * skinWeight.w;
	transformed = ( bindMatrixInverse * skinned ).xyz;
#endif`,_f=`#ifdef USE_SKINNING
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
#endif`,Mf=`float specularStrength;
#ifdef USE_SPECULARMAP
	vec4 texelSpecular = texture2D( specularMap, vSpecularMapUv );
	specularStrength = texelSpecular.r;
#else
	specularStrength = 1.0;
#endif`,xf=`#ifdef USE_SPECULARMAP
	uniform sampler2D specularMap;
#endif`,Sf=`#if defined( TONE_MAPPING )
	gl_FragColor.rgb = toneMapping( gl_FragColor.rgb );
#endif`,yf=`#ifndef saturate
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
vec3 CustomToneMapping( vec3 color ) { return color; }`,Ef=`#ifdef USE_TRANSMISSION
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
#endif`,Tf=`#ifdef USE_TRANSMISSION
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
#endif`,bf=`#if defined( USE_UV ) || defined( USE_ANISOTROPY )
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
#endif`,wf=`#if defined( USE_UV ) || defined( USE_ANISOTROPY )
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
#endif`,Cf=`#if defined( USE_UV ) || defined( USE_ANISOTROPY )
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
#endif`,Rf=`#if defined( USE_ENVMAP ) || defined( DISTANCE ) || defined ( USE_SHADOWMAP ) || defined ( USE_TRANSMISSION ) || NUM_SPOT_LIGHT_COORDS > 0
	vec4 worldPosition = vec4( transformed, 1.0 );
	#ifdef USE_BATCHING
		worldPosition = batchingMatrix * worldPosition;
	#endif
	#ifdef USE_INSTANCING
		worldPosition = instanceMatrix * worldPosition;
	#endif
	worldPosition = modelMatrix * worldPosition;
#endif`,Pf=`varying vec2 vUv;
uniform mat3 uvTransform;
void main() {
	vUv = ( uvTransform * vec3( uv, 1 ) ).xy;
	gl_Position = vec4( position.xy, 1.0, 1.0 );
}`,Df=`uniform sampler2D t2D;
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
}`,Lf=`varying vec3 vWorldDirection;
#include <common>
void main() {
	vWorldDirection = transformDirection( position, modelMatrix );
	#include <begin_vertex>
	#include <project_vertex>
	gl_Position.z = gl_Position.w;
}`,If=`#ifdef ENVMAP_TYPE_CUBE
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
}`,Nf=`varying vec3 vWorldDirection;
#include <common>
void main() {
	vWorldDirection = transformDirection( position, modelMatrix );
	#include <begin_vertex>
	#include <project_vertex>
	gl_Position.z = gl_Position.w;
}`,Uf=`uniform samplerCube tCube;
uniform float tFlip;
uniform float opacity;
varying vec3 vWorldDirection;
void main() {
	vec4 texColor = textureCube( tCube, vec3( tFlip * vWorldDirection.x, vWorldDirection.yz ) );
	gl_FragColor = texColor;
	gl_FragColor.a *= opacity;
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
}`,Bf=`#include <common>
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
}`,Ff=`#if DEPTH_PACKING == 3200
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
}`,Of=`#define DISTANCE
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
}`,zf=`#define DISTANCE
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
}`,Hf=`varying vec3 vWorldDirection;
#include <common>
void main() {
	vWorldDirection = transformDirection( position, modelMatrix );
	#include <begin_vertex>
	#include <project_vertex>
}`,Gf=`uniform sampler2D tEquirect;
varying vec3 vWorldDirection;
#include <common>
void main() {
	vec3 direction = normalize( vWorldDirection );
	vec2 sampleUV = equirectUv( direction );
	gl_FragColor = texture2D( tEquirect, sampleUV );
	#include <tonemapping_fragment>
	#include <colorspace_fragment>
}`,Vf=`uniform float scale;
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
}`,kf=`uniform vec3 diffuse;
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
}`,Wf=`#include <common>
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
}`,Qf=`uniform vec3 diffuse;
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
}`,Xf=`#define LAMBERT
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
}`,jf=`#define LAMBERT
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
}`,Yf=`#define MATCAP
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
}`,qf=`#define MATCAP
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
}`,Jf=`#define NORMAL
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
}`,Zf=`#define NORMAL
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
}`,Kf=`#define PHONG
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
}`,$f=`#define PHONG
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
}`,eA=`#define STANDARD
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
}`,tA=`#define STANDARD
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
}`,iA=`#define TOON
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
}`,rA=`#define TOON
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
}`,aA=`uniform float size;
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
}`,nA=`uniform vec3 diffuse;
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
}`,sA=`#include <common>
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
}`,oA=`uniform vec3 color;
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
}`,lA=`uniform float rotation;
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
}`,hA=`uniform vec3 diffuse;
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
}`,rt={alphahash_fragment:Rd,alphahash_pars_fragment:Pd,alphamap_fragment:Dd,alphamap_pars_fragment:Ld,alphatest_fragment:Id,alphatest_pars_fragment:Nd,aomap_fragment:Ud,aomap_pars_fragment:Bd,batching_pars_vertex:Fd,batching_vertex:Od,begin_vertex:zd,beginnormal_vertex:Hd,bsdfs:Gd,iridescence_fragment:Vd,bumpmap_pars_fragment:kd,clipping_planes_fragment:Wd,clipping_planes_pars_fragment:Qd,clipping_planes_pars_vertex:Xd,clipping_planes_vertex:jd,color_fragment:Yd,color_pars_fragment:qd,color_pars_vertex:Jd,color_vertex:Zd,common:Kd,cube_uv_reflection_fragment:$d,defaultnormal_vertex:ep,displacementmap_pars_vertex:tp,displacementmap_vertex:ip,emissivemap_fragment:rp,emissivemap_pars_fragment:ap,colorspace_fragment:np,colorspace_pars_fragment:sp,envmap_fragment:op,envmap_common_pars_fragment:lp,envmap_pars_fragment:hp,envmap_pars_vertex:cp,envmap_physical_pars_fragment:xp,envmap_vertex:up,fog_vertex:dp,fog_pars_vertex:pp,fog_fragment:fp,fog_pars_fragment:Ap,gradientmap_pars_fragment:mp,lightmap_pars_fragment:gp,lights_lambert_fragment:vp,lights_lambert_pars_fragment:_p,lights_pars_begin:Mp,lights_toon_fragment:Sp,lights_toon_pars_fragment:yp,lights_phong_fragment:Ep,lights_phong_pars_fragment:Tp,lights_physical_fragment:bp,lights_physical_pars_fragment:wp,lights_fragment_begin:Cp,lights_fragment_maps:Rp,lights_fragment_end:Pp,lightprobes_pars_fragment:Dp,logdepthbuf_fragment:Lp,logdepthbuf_pars_fragment:Ip,logdepthbuf_pars_vertex:Np,logdepthbuf_vertex:Up,map_fragment:Bp,map_pars_fragment:Fp,map_particle_fragment:Op,map_particle_pars_fragment:zp,metalnessmap_fragment:Hp,metalnessmap_pars_fragment:Gp,morphinstance_vertex:Vp,morphcolor_vertex:kp,morphnormal_vertex:Wp,morphtarget_pars_vertex:Qp,morphtarget_vertex:Xp,normal_fragment_begin:jp,normal_fragment_maps:Yp,normal_pars_fragment:qp,normal_pars_vertex:Jp,normal_vertex:Zp,normalmap_pars_fragment:Kp,clearcoat_normal_fragment_begin:$p,clearcoat_normal_fragment_maps:ef,clearcoat_pars_fragment:tf,iridescence_pars_fragment:rf,opaque_fragment:af,packing:nf,premultiplied_alpha_fragment:sf,project_vertex:of,dithering_fragment:lf,dithering_pars_fragment:hf,roughnessmap_fragment:cf,roughnessmap_pars_fragment:uf,shadowmap_pars_fragment:df,shadowmap_pars_vertex:pf,shadowmap_vertex:ff,shadowmask_pars_fragment:Af,skinbase_vertex:mf,skinning_pars_vertex:gf,skinning_vertex:vf,skinnormal_vertex:_f,specularmap_fragment:Mf,specularmap_pars_fragment:xf,tonemapping_fragment:Sf,tonemapping_pars_fragment:yf,transmission_fragment:Ef,transmission_pars_fragment:Tf,uv_pars_fragment:bf,uv_pars_vertex:wf,uv_vertex:Cf,worldpos_vertex:Rf,background_vert:Pf,background_frag:Df,backgroundCube_vert:Lf,backgroundCube_frag:If,cube_vert:Nf,cube_frag:Uf,depth_vert:Bf,depth_frag:Ff,distance_vert:Of,distance_frag:zf,equirect_vert:Hf,equirect_frag:Gf,linedashed_vert:Vf,linedashed_frag:kf,meshbasic_vert:Wf,meshbasic_frag:Qf,meshlambert_vert:Xf,meshlambert_frag:jf,meshmatcap_vert:Yf,meshmatcap_frag:qf,meshnormal_vert:Jf,meshnormal_frag:Zf,meshphong_vert:Kf,meshphong_frag:$f,meshphysical_vert:eA,meshphysical_frag:tA,meshtoon_vert:iA,meshtoon_frag:rA,points_vert:aA,points_frag:nA,shadow_vert:sA,shadow_frag:oA,sprite_vert:lA,sprite_frag:hA},Re={common:{diffuse:{value:new Ke(16777215)},opacity:{value:1},map:{value:null},mapTransform:{value:new et},alphaMap:{value:null},alphaMapTransform:{value:new et},alphaTest:{value:0}},specularmap:{specularMap:{value:null},specularMapTransform:{value:new et}},envmap:{envMap:{value:null},envMapRotation:{value:new et},reflectivity:{value:1},ior:{value:1.5},refractionRatio:{value:.98},dfgLUT:{value:null}},aomap:{aoMap:{value:null},aoMapIntensity:{value:1},aoMapTransform:{value:new et}},lightmap:{lightMap:{value:null},lightMapIntensity:{value:1},lightMapTransform:{value:new et}},bumpmap:{bumpMap:{value:null},bumpMapTransform:{value:new et},bumpScale:{value:1}},normalmap:{normalMap:{value:null},normalMapTransform:{value:new et},normalScale:{value:new _e(1,1)}},displacementmap:{displacementMap:{value:null},displacementMapTransform:{value:new et},displacementScale:{value:1},displacementBias:{value:0}},emissivemap:{emissiveMap:{value:null},emissiveMapTransform:{value:new et}},metalnessmap:{metalnessMap:{value:null},metalnessMapTransform:{value:new et}},roughnessmap:{roughnessMap:{value:null},roughnessMapTransform:{value:new et}},gradientmap:{gradientMap:{value:null}},fog:{fogDensity:{value:25e-5},fogNear:{value:1},fogFar:{value:2e3},fogColor:{value:new Ke(16777215)}},lights:{ambientLightColor:{value:[]},lightProbe:{value:[]},sunLights:{value:[],properties:{direction:{},color:{}}},sunLightShadows:{value:[],properties:{shadowIntensity:1,shadowBias:{},shadowNormalBias:{},shadowRadius:{},shadowMapSize:{}}},sunShadowMatrix:{value:[]},sunShadowCascade:{value:[]},directionalLights:{value:[],properties:{direction:{},color:{}}},directionalLightShadows:{value:[],properties:{shadowIntensity:1,shadowBias:{},shadowNormalBias:{},shadowRadius:{},shadowMapSize:{}}},directionalShadowMatrix:{value:[]},spotLights:{value:[],properties:{color:{},position:{},direction:{},distance:{},coneCos:{},penumbraCos:{},decay:{}}},spotLightShadows:{value:[],properties:{shadowIntensity:1,shadowBias:{},shadowNormalBias:{},shadowRadius:{},shadowMapSize:{}}},spotLightMap:{value:[]},spotLightMatrix:{value:[]},pointLights:{value:[],properties:{color:{},position:{},decay:{},distance:{}}},pointLightShadows:{value:[],properties:{shadowIntensity:1,shadowBias:{},shadowNormalBias:{},shadowRadius:{},shadowMapSize:{},shadowCameraNear:{},shadowCameraFar:{}}},pointShadowMatrix:{value:[]},hemisphereLights:{value:[],properties:{direction:{},skyColor:{},groundColor:{}}},rectAreaLights:{value:[],properties:{color:{},position:{},width:{},height:{}}},ltc_1:{value:null},ltc_2:{value:null},probesSH:{value:null},probesMin:{value:new F},probesMax:{value:new F},probesResolution:{value:new F}},points:{diffuse:{value:new Ke(16777215)},opacity:{value:1},size:{value:1},scale:{value:1},map:{value:null},alphaMap:{value:null},alphaMapTransform:{value:new et},alphaTest:{value:0},uvTransform:{value:new et}},sprite:{diffuse:{value:new Ke(16777215)},opacity:{value:1},center:{value:new _e(.5,.5)},rotation:{value:0},map:{value:null},mapTransform:{value:new et},alphaMap:{value:null},alphaMapTransform:{value:new et},alphaTest:{value:0}}},Ei={basic:{uniforms:Qt([Re.common,Re.specularmap,Re.envmap,Re.aomap,Re.lightmap,Re.fog]),vertexShader:rt.meshbasic_vert,fragmentShader:rt.meshbasic_frag},lambert:{uniforms:Qt([Re.common,Re.specularmap,Re.envmap,Re.aomap,Re.lightmap,Re.emissivemap,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.fog,Re.lights,{emissive:{value:new Ke(0)},envMapIntensity:{value:1}}]),vertexShader:rt.meshlambert_vert,fragmentShader:rt.meshlambert_frag},phong:{uniforms:Qt([Re.common,Re.specularmap,Re.envmap,Re.aomap,Re.lightmap,Re.emissivemap,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.fog,Re.lights,{emissive:{value:new Ke(0)},specular:{value:new Ke(1118481)},shininess:{value:30},envMapIntensity:{value:1}}]),vertexShader:rt.meshphong_vert,fragmentShader:rt.meshphong_frag},standard:{uniforms:Qt([Re.common,Re.envmap,Re.aomap,Re.lightmap,Re.emissivemap,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.roughnessmap,Re.metalnessmap,Re.fog,Re.lights,{emissive:{value:new Ke(0)},roughness:{value:1},metalness:{value:0},envMapIntensity:{value:1}}]),vertexShader:rt.meshphysical_vert,fragmentShader:rt.meshphysical_frag},toon:{uniforms:Qt([Re.common,Re.aomap,Re.lightmap,Re.emissivemap,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.gradientmap,Re.fog,Re.lights,{emissive:{value:new Ke(0)}}]),vertexShader:rt.meshtoon_vert,fragmentShader:rt.meshtoon_frag},matcap:{uniforms:Qt([Re.common,Re.bumpmap,Re.normalmap,Re.displacementmap,Re.fog,{matcap:{value:null}}]),vertexShader:rt.meshmatcap_vert,fragmentShader:rt.meshmatcap_frag},points:{uniforms:Qt([Re.points,Re.fog]),vertexShader:rt.points_vert,fragmentShader:rt.points_frag},dashed:{uniforms:Qt([Re.common,Re.fog,{scale:{value:1},dashSize:{value:1},totalSize:{value:2}}]),vertexShader:rt.linedashed_vert,fragmentShader:rt.linedashed_frag},depth:{uniforms:Qt([Re.common,Re.displacementmap]),vertexShader:rt.depth_vert,fragmentShader:rt.depth_frag},normal:{uniforms:Qt([Re.common,Re.bumpmap,Re.normalmap,Re.displacementmap,{opacity:{value:1}}]),vertexShader:rt.meshnormal_vert,fragmentShader:rt.meshnormal_frag},sprite:{uniforms:Qt([Re.sprite,Re.fog]),vertexShader:rt.sprite_vert,fragmentShader:rt.sprite_frag},background:{uniforms:{uvTransform:{value:new et},t2D:{value:null},backgroundIntensity:{value:1}},vertexShader:rt.background_vert,fragmentShader:rt.background_frag},backgroundCube:{uniforms:{envMap:{value:null},backgroundBlurriness:{value:0},backgroundIntensity:{value:1},backgroundRotation:{value:new et}},vertexShader:rt.backgroundCube_vert,fragmentShader:rt.backgroundCube_frag},cube:{uniforms:{tCube:{value:null},tFlip:{value:-1},opacity:{value:1}},vertexShader:rt.cube_vert,fragmentShader:rt.cube_frag},equirect:{uniforms:{tEquirect:{value:null}},vertexShader:rt.equirect_vert,fragmentShader:rt.equirect_frag},distance:{uniforms:Qt([Re.common,Re.displacementmap,{referencePosition:{value:new F},nearDistance:{value:1},farDistance:{value:1e3}}]),vertexShader:rt.distance_vert,fragmentShader:rt.distance_frag},shadow:{uniforms:Qt([Re.lights,Re.fog,{color:{value:new Ke(0)},opacity:{value:1}}]),vertexShader:rt.shadow_vert,fragmentShader:rt.shadow_frag}};Ei.physical={uniforms:Qt([Ei.standard.uniforms,{clearcoat:{value:0},clearcoatMap:{value:null},clearcoatMapTransform:{value:new et},clearcoatNormalMap:{value:null},clearcoatNormalMapTransform:{value:new et},clearcoatNormalScale:{value:new _e(1,1)},clearcoatRoughness:{value:0},clearcoatRoughnessMap:{value:null},clearcoatRoughnessMapTransform:{value:new et},dispersion:{value:0},retroreflectivity:{value:0},iridescence:{value:0},iridescenceMap:{value:null},iridescenceMapTransform:{value:new et},iridescenceIOR:{value:1.3},iridescenceThicknessMinimum:{value:100},iridescenceThicknessMaximum:{value:400},iridescenceThicknessMap:{value:null},iridescenceThicknessMapTransform:{value:new et},sheen:{value:0},sheenColor:{value:new Ke(0)},sheenColorMap:{value:null},sheenColorMapTransform:{value:new et},sheenRoughness:{value:1},sheenRoughnessMap:{value:null},sheenRoughnessMapTransform:{value:new et},transmission:{value:0},transmissionMap:{value:null},transmissionMapTransform:{value:new et},transmissionSamplerSize:{value:new _e},transmissionSamplerMap:{value:null},thickness:{value:0},thicknessMap:{value:null},thicknessMapTransform:{value:new et},attenuationDistance:{value:0},attenuationColor:{value:new Ke(0)},specularColor:{value:new Ke(1,1,1)},specularColorMap:{value:null},specularColorMapTransform:{value:new et},specularIntensity:{value:1},specularIntensityMap:{value:null},specularIntensityMapTransform:{value:new et},anisotropyVector:{value:new _e},anisotropyMap:{value:null},anisotropyMapTransform:{value:new et}}]),vertexShader:rt.meshphysical_vert,fragmentShader:rt.meshphysical_frag};var rn={r:0,b:0,g:0},cA=new xt,kh=new et;kh.set(-1,0,0,0,1,0,0,0,1);function uA(e,t,i,r,a,n){let s=new Ke(0),o=a===!0?0:1,l,h,u=null,p=0,c=null;function f(T){let w=T.isScene===!0?T.background:null;if(w&&w.isTexture){let x=T.backgroundBlurriness>0;w=t.get(w,x)}return w}function _(T){let w=!1,x=f(T);x===null?A(s,o):x&&x.isColor&&(A(x,1),w=!0);let E=e.xr.getEnvironmentBlendMode();E==="additive"?i.buffers.color.setClear(0,0,0,1,n):E==="alpha-blend"&&i.buffers.color.setClear(0,0,0,0,n),(e.autoClear||w)&&(i.buffers.depth.setTest(!0),i.buffers.depth.setMask(!0),i.buffers.color.setMask(!0),e.clear(e.autoClearColor,e.autoClearDepth,e.autoClearStencil))}function M(T,w){let x=f(w);x&&(x.isCubeTexture||x.mapping===Tn)?(h===void 0&&(h=new It(new Ta(1,1,1),new Pi({name:"BackgroundCubeMaterial",uniforms:Vr(Ei.backgroundCube.uniforms),vertexShader:Ei.backgroundCube.vertexShader,fragmentShader:Ei.backgroundCube.fragmentShader,side:Xt,depthTest:!1,depthWrite:!1,fog:!1,allowOverride:!1})),h.geometry.deleteAttribute("normal"),h.geometry.deleteAttribute("uv"),h.onBeforeRender=function(E,b,C){this.matrixWorld.copyPosition(C.matrixWorld)},Object.defineProperty(h.material,"envMap",{get:function(){return this.uniforms.envMap.value}}),r.update(h)),h.material.uniforms.envMap.value=x,h.material.uniforms.backgroundBlurriness.value=w.backgroundBlurriness,h.material.uniforms.backgroundIntensity.value=w.backgroundIntensity,h.material.uniforms.backgroundRotation.value.setFromMatrix4(cA.makeRotationFromEuler(w.backgroundRotation)).transpose(),x.isCubeTexture&&x.isRenderTargetTexture===!1&&h.material.uniforms.backgroundRotation.value.premultiply(kh),h.material.toneMapped=dt.getTransfer(x.colorSpace)!==_t,(u!==x||p!==x.version||c!==e.toneMapping)&&(h.material.needsUpdate=!0,u=x,p=x.version,c=e.toneMapping),h.layers.enableAll(),T.unshift(h,h.geometry,h.material,0,0,null)):x&&x.isTexture&&(l===void 0&&(l=new It(new En(2,2),new Pi({name:"BackgroundMaterial",uniforms:Vr(Ei.background.uniforms),vertexShader:Ei.background.vertexShader,fragmentShader:Ei.background.fragmentShader,side:hr,depthTest:!1,depthWrite:!1,fog:!1,allowOverride:!1})),l.geometry.deleteAttribute("normal"),Object.defineProperty(l.material,"map",{get:function(){return this.uniforms.t2D.value}}),r.update(l)),l.material.uniforms.t2D.value=x,l.material.uniforms.backgroundIntensity.value=w.backgroundIntensity,l.material.toneMapped=dt.getTransfer(x.colorSpace)!==_t,x.matrixAutoUpdate===!0&&x.updateMatrix(),l.material.uniforms.uvTransform.value.copy(x.matrix),(u!==x||p!==x.version||c!==e.toneMapping)&&(l.material.needsUpdate=!0,u=x,p=x.version,c=e.toneMapping),l.layers.enableAll(),T.unshift(l,l.geometry,l.material,0,0,null))}function A(T,w){T.getRGB(rn,Fh(e)),i.buffers.color.setClear(rn.r,rn.g,rn.b,w,n)}function d(){h!==void 0&&(h.geometry.dispose(),h.material.dispose(),h=void 0),l!==void 0&&(l.geometry.dispose(),l.material.dispose(),l=void 0)}return{getClearColor:function(){return s},setClearColor:function(T,w=1){s.set(T),o=w,A(s,o)},getClearAlpha:function(){return o},setClearAlpha:function(T){o=T,A(s,o)},render:_,addToRenderList:M,dispose:d}}function dA(e,t){let i=e.getParameter(e.MAX_VERTEX_ATTRIBS),r={},a=c(null),n=a,s=!1;function o(L,I,Q,D,O){let Z=!1,k=p(L,D,Q,I);n!==k&&(n=k,h(n.object)),Z=f(L,D,Q,O),Z&&_(L,D,Q,O),O!==null&&t.update(O,e.ELEMENT_ARRAY_BUFFER),(Z||s)&&(s=!1,x(L,I,Q,D),O!==null&&e.bindBuffer(e.ELEMENT_ARRAY_BUFFER,t.get(O).buffer))}function l(){return e.createVertexArray()}function h(L){return e.bindVertexArray(L)}function u(L){return e.deleteVertexArray(L)}function p(L,I,Q,D){let O=D.wireframe===!0,Z=r[I.id];Z===void 0&&(Z={},r[I.id]=Z);let k=L.isInstancedMesh===!0?L.id:0,de=Z[k];de===void 0&&(de={},Z[k]=de);let X=de[Q.id];X===void 0&&(X={},de[Q.id]=X);let q=X[O];return q===void 0&&(q=c(l()),X[O]=q),q}function c(L){let I=[],Q=[],D=[];for(let O=0;O<i;O++)I[O]=0,Q[O]=0,D[O]=0;return{geometry:null,program:null,wireframe:!1,newAttributes:I,enabledAttributes:Q,attributeDivisors:D,object:L,attributes:{},index:null}}function f(L,I,Q,D){let O=n.attributes,Z=I.attributes,k=0,de=Q.getAttributes();for(let X in de)if(de[X].location>=0){let q=O[X],re=Z[X];if(re===void 0&&(X==="instanceMatrix"&&L.instanceMatrix&&(re=L.instanceMatrix),X==="instanceColor"&&L.instanceColor&&(re=L.instanceColor)),q===void 0||q.attribute!==re||re&&q.data!==re.data)return!0;k++}return n.attributesNum!==k||n.index!==D}function _(L,I,Q,D){let O={},Z=I.attributes,k=0,de=Q.getAttributes();for(let X in de)if(de[X].location>=0){let q=Z[X];q===void 0&&(X==="instanceMatrix"&&L.instanceMatrix&&(q=L.instanceMatrix),X==="instanceColor"&&L.instanceColor&&(q=L.instanceColor));let re={};re.attribute=q,q&&q.data&&(re.data=q.data),O[X]=re,k++}n.attributes=O,n.attributesNum=k,n.index=D}function M(){let L=n.newAttributes;for(let I=0,Q=L.length;I<Q;I++)L[I]=0}function A(L){d(L,0)}function d(L,I){let Q=n.newAttributes,D=n.enabledAttributes,O=n.attributeDivisors;Q[L]=1,D[L]===0&&(e.enableVertexAttribArray(L),D[L]=1),O[L]!==I&&(e.vertexAttribDivisor(L,I),O[L]=I)}function T(){let L=n.newAttributes,I=n.enabledAttributes;for(let Q=0,D=I.length;Q<D;Q++)I[Q]!==L[Q]&&(e.disableVertexAttribArray(Q),I[Q]=0)}function w(L,I,Q,D,O,Z,k){k===!0?e.vertexAttribIPointer(L,I,Q,O,Z):e.vertexAttribPointer(L,I,Q,D,O,Z)}function x(L,I,Q,D){M();let O=D.attributes,Z=Q.getAttributes(),k=I.defaultAttributeValues;for(let de in Z){let X=Z[de];if(X.location>=0){let q=O[de];if(q===void 0&&(de==="instanceMatrix"&&L.instanceMatrix&&(q=L.instanceMatrix),de==="instanceColor"&&L.instanceColor&&(q=L.instanceColor)),q!==void 0){let re=q.normalized,ke=q.itemSize,Ne=t.get(q);if(Ne===void 0)continue;let mt=Ne.buffer,Ye=Ne.type,j=Ne.bytesPerElement,ae=Ye===e.INT||Ye===e.UNSIGNED_INT||q.gpuType===co;if(q.isInterleavedBufferAttribute){let J=q.data,Te=J.stride,Fe=q.offset;if(J.isInstancedInterleavedBuffer){for(let ge=0;ge<X.locationSize;ge++)d(X.location+ge,J.meshPerAttribute);L.isInstancedMesh!==!0&&D._maxInstanceCount===void 0&&(D._maxInstanceCount=J.meshPerAttribute*J.count)}else for(let ge=0;ge<X.locationSize;ge++)A(X.location+ge);e.bindBuffer(e.ARRAY_BUFFER,mt);for(let ge=0;ge<X.locationSize;ge++)w(X.location+ge,ke/X.locationSize,Ye,re,Te*j,(Fe+ke/X.locationSize*ge)*j,ae)}else{if(q.isInstancedBufferAttribute){for(let J=0;J<X.locationSize;J++)d(X.location+J,q.meshPerAttribute);L.isInstancedMesh!==!0&&D._maxInstanceCount===void 0&&(D._maxInstanceCount=q.meshPerAttribute*q.count)}else for(let J=0;J<X.locationSize;J++)A(X.location+J);e.bindBuffer(e.ARRAY_BUFFER,mt);for(let J=0;J<X.locationSize;J++)w(X.location+J,ke/X.locationSize,Ye,re,ke*j,ke/X.locationSize*J*j,ae)}}else if(k!==void 0){let re=k[de];if(re!==void 0)switch(re.length){case 2:e.vertexAttrib2fv(X.location,re);break;case 3:e.vertexAttrib3fv(X.location,re);break;case 4:e.vertexAttrib4fv(X.location,re);break;default:e.vertexAttrib1fv(X.location,re)}}}}T()}function E(){S();for(let L in r){let I=r[L];for(let Q in I){let D=I[Q];for(let O in D){let Z=D[O];for(let k in Z)u(Z[k].object),delete Z[k];delete D[O]}}delete r[L]}}function b(L){if(r[L.id]===void 0)return;let I=r[L.id];for(let Q in I){let D=I[Q];for(let O in D){let Z=D[O];for(let k in Z)u(Z[k].object),delete Z[k];delete D[O]}}delete r[L.id]}function C(L){for(let I in r){let Q=r[I];for(let D in Q){let O=Q[D];if(O[L.id]===void 0)continue;let Z=O[L.id];for(let k in Z)u(Z[k].object),delete Z[k];delete O[L.id]}}}function m(L){for(let I in r){let Q=r[I],D=L.isInstancedMesh===!0?L.id:0,O=Q[D];if(O!==void 0){for(let Z in O){let k=O[Z];for(let de in k)u(k[de].object),delete k[de];delete O[Z]}delete Q[D],Object.keys(Q).length===0&&delete r[I]}}}function S(){z(),s=!0,n!==a&&(n=a,h(n.object))}function z(){a.geometry=null,a.program=null,a.wireframe=!1}return{setup:o,reset:S,resetDefaultState:z,dispose:E,releaseStatesOfGeometry:b,releaseStatesOfObject:m,releaseStatesOfProgram:C,initAttributes:M,enableAttribute:A,disableUnusedAttributes:T}}function pA(e,t,i){let r;function a(l){r=l}function n(l,h){e.drawArrays(r,l,h),i.update(h,r,1)}function s(l,h,u){u!==0&&(e.drawArraysInstanced(r,l,h,u),i.update(h,r,u))}function o(l,h,u){if(u===0)return;t.get("WEBGL_multi_draw").multiDrawArraysWEBGL(r,l,0,h,0,u);let p=0;for(let c=0;c<u;c++)p+=h[c];i.update(p,r,1)}this.setMode=a,this.render=n,this.renderInstances=s,this.renderMultiDraw=o}function fA(e,t,i,r){let a;function n(){if(a!==void 0)return a;if(t.has("EXT_texture_filter_anisotropic")===!0){let C=t.get("EXT_texture_filter_anisotropic");a=e.getParameter(C.MAX_TEXTURE_MAX_ANISOTROPY_EXT)}else a=0;return a}function s(C){return!(C!==mi&&r.convert(C)!==e.getParameter(e.IMPLEMENTATION_COLOR_READ_FORMAT))}function o(C){let m=C===Ri&&(t.has("EXT_color_buffer_half_float")||t.has("EXT_color_buffer_float"));return!(C!==ri&&C!==Ai&&!m&&r.convert(C)!==e.getParameter(e.IMPLEMENTATION_COLOR_READ_TYPE))}function l(C){if(C==="highp"){if(e.getShaderPrecisionFormat(e.VERTEX_SHADER,e.HIGH_FLOAT).precision>0&&e.getShaderPrecisionFormat(e.FRAGMENT_SHADER,e.HIGH_FLOAT).precision>0)return"highp";C="mediump"}return C==="mediump"&&e.getShaderPrecisionFormat(e.VERTEX_SHADER,e.MEDIUM_FLOAT).precision>0&&e.getShaderPrecisionFormat(e.FRAGMENT_SHADER,e.MEDIUM_FLOAT).precision>0?"mediump":"lowp"}let h=i.precision!==void 0?i.precision:"highp",u=l(h);u!==h&&(Qe("WebGLRenderer:",h,"not supported, using",u,"instead."),h=u);let p=i.logarithmicDepthBuffer===!0,c=i.reversedDepthBuffer===!0&&t.has("EXT_clip_control");i.reversedDepthBuffer===!0&&c===!1&&Qe("WebGLRenderer: Unable to use reversed depth buffer due to missing EXT_clip_control extension. Fallback to default depth buffer.");let f=e.getParameter(e.MAX_TEXTURE_IMAGE_UNITS),_=e.getParameter(e.MAX_VERTEX_TEXTURE_IMAGE_UNITS),M=e.getParameter(e.MAX_TEXTURE_SIZE),A=e.getParameter(e.MAX_CUBE_MAP_TEXTURE_SIZE),d=e.getParameter(e.MAX_VERTEX_ATTRIBS),T=e.getParameter(e.MAX_VERTEX_UNIFORM_VECTORS),w=e.getParameter(e.MAX_VARYING_VECTORS),x=e.getParameter(e.MAX_FRAGMENT_UNIFORM_VECTORS),E=e.getParameter(e.MAX_SAMPLES),b=e.getParameter(e.SAMPLES);return{isWebGL2:!0,getMaxAnisotropy:n,getMaxPrecision:l,textureFormatReadable:s,textureTypeReadable:o,precision:h,logarithmicDepthBuffer:p,reversedDepthBuffer:c,maxTextures:f,maxVertexTextures:_,maxTextureSize:M,maxCubemapSize:A,maxAttributes:d,maxVertexUniforms:T,maxVaryings:w,maxFragmentUniforms:x,maxSamples:E,samples:b}}function AA(e){let t=this,i=null,r=0,a=!1,n=!1,s=new Ji,o=new et,l={value:null,needsUpdate:!1};this.uniform=l,this.numPlanes=0,this.numIntersection=0,this.init=function(p,c){let f=p.length!==0||c||r!==0||a;return a=c,r=p.length,f},this.beginShadows=function(){n=!0,u(null)},this.endShadows=function(){n=!1},this.setGlobalState=function(p,c){i=u(p,c,0)},this.setState=function(p,c,f){let _=p.clippingPlanes,M=p.clipIntersection,A=p.clipShadows,d=e.get(p);if(!a||_===null||_.length===0||n&&!A)n?u(null):h();else{let T=n?0:r,w=T*4,x=d.clippingState||null;l.value=x,x=u(_,c,w,f);for(let E=0;E!==w;++E)x[E]=i[E];d.clippingState=x,this.numIntersection=M?this.numPlanes:0,this.numPlanes+=T}};function h(){l.value!==i&&(l.value=i,l.needsUpdate=r>0),t.numPlanes=r,t.numIntersection=0}function u(p,c,f,_){let M=p!==null?p.length:0,A=null;if(M!==0){if(A=l.value,_!==!0||A===null){let d=f+M*4,T=c.matrixWorldInverse;o.getNormalMatrix(T),(A===null||A.length<d)&&(A=new Float32Array(d));for(let w=0,x=f;w!==M;++w,x+=4)s.copy(p[w]).applyMatrix4(T,o),s.normal.toArray(A,x),A[x+3]=s.constant}l.value=A,l.needsUpdate=!0}return t.numPlanes=M,t.numIntersection=0,A}}var Ur=4,mA=6,gA=20,vA=256,ta=new Eo,gl=new Ke,os=null,ls=0,hs=0,cs=!1,_A=new F,rr=new F,no=class{constructor(e){this._renderer=e,this._pingPongRenderTarget=null,this._lodMax=0,this._cubeSize=0,this._sizeLods=[],this._lodMeshes=[],this._backgroundBox=null,this._cubemapMaterial=null,this._equirectMaterial=null,this._blurMaterial=null,this._ggxMaterial=null}fromScene(e,t=0,i=.1,r=100,a={}){let{size:n=256,position:s=_A}=a;os=this._renderer.getRenderTarget(),ls=this._renderer.getActiveCubeFace(),hs=this._renderer.getActiveMipmapLevel(),cs=this._renderer.xr.enabled,this._renderer.xr.enabled=!1,this._setSize(n);let o=this._allocateTargets();return o.depthBuffer=!0,this._sceneToCubeUV(e,i,r,o,s),t>0&&this._blur(o,0,0,t),this._applyPMREM(o),this._cleanup(o),o}fromEquirectangular(e,t=null){return this._fromTexture(e,t)}fromCubemap(e,t=null){return this._fromTexture(e,t)}compileCubemapShader(){this._cubemapMaterial===null&&(this._cubemapMaterial=Ml(),this._compileMaterial(this._cubemapMaterial))}compileEquirectangularShader(){this._equirectMaterial===null&&(this._equirectMaterial=_l(),this._compileMaterial(this._equirectMaterial))}dispose(){this._dispose(),this._cubemapMaterial!==null&&this._cubemapMaterial.dispose(),this._equirectMaterial!==null&&this._equirectMaterial.dispose(),this._backgroundBox!==null&&(this._backgroundBox.geometry.dispose(),this._backgroundBox.material.dispose())}_setSize(e){this._lodMax=Math.floor(Math.log2(e)),this._cubeSize=Math.pow(2,this._lodMax)}_dispose(){this._blurMaterial!==null&&this._blurMaterial.dispose(),this._ggxMaterial!==null&&this._ggxMaterial.dispose(),this._pingPongRenderTarget!==null&&this._pingPongRenderTarget.dispose();for(let e=0;e<this._lodMeshes.length;e++)this._lodMeshes[e].geometry.dispose()}_cleanup(e){this._renderer.setRenderTarget(os,ls,hs),this._renderer.xr.enabled=cs,e.scissorTest=!1,Dr(e,0,0,e.width,e.height)}_fromTexture(e,t){e.mapping===cr||e.mapping===Or?this._setSize(e.image.length===0?16:e.image[0].width||e.image[0].image.width):this._setSize(e.image.width/4),os=this._renderer.getRenderTarget(),ls=this._renderer.getActiveCubeFace(),hs=this._renderer.getActiveMipmapLevel(),cs=this._renderer.xr.enabled,this._renderer.xr.enabled=!1;let i=t||this._allocateTargets();return this._textureToCubeUV(e,i),this._applyPMREM(i),this._cleanup(i),i}_allocateTargets(){let e=3*Math.max(this._cubeSize,112),t=4*this._cubeSize,i={magFilter:Ht,minFilter:Ht,generateMipmaps:!1,type:Ri,format:mi,colorSpace:Mn,depthBuffer:!1},r=vl(e,t,i);if(this._pingPongRenderTarget===null||this._pingPongRenderTarget.width!==e||this._pingPongRenderTarget.height!==t){this._pingPongRenderTarget!==null&&this._dispose(),this._pingPongRenderTarget=vl(e,t,i);let{_lodMax:a}=this;({lodMeshes:this._lodMeshes,sizeLods:this._sizeLods}=MA(a)),this._blurMaterial=SA(a,e,t),this._ggxMaterial=xA(a,e,t)}return r}_compileMaterial(e){let t=new It(new Jt,e);this._renderer.compile(t,ta)}_sceneToCubeUV(e,t,i,r,a){let n=new ii(90,1,t,i),s=[1,-1,1,1,1,1],o=[1,1,1,-1,-1,-1],l=this._renderer,h=l.autoClear,u=l.toneMapping;l.getClearColor(gl),l.toneMapping=gi,l.autoClear=!1,l.state.buffers.depth.getReversed()&&(l.setRenderTarget(r),l.clearDepth(),l.setRenderTarget(null)),this._backgroundBox===null&&(this._backgroundBox=new It(new Ta,new va({name:"PMREM.Background",side:Xt,depthWrite:!1,depthTest:!1})));let p=this._backgroundBox,c=p.material,f=!1,_=e.background;_?_.isColor&&(c.color.copy(_),e.background=null,f=!0):(c.color.copy(gl),f=!0);for(let M=0;M<6;M++){let A=M%3;A===0?(n.up.set(0,s[M],0),n.position.set(a.x,a.y,a.z),n.lookAt(a.x+o[M],a.y,a.z)):A===1?(n.up.set(0,0,s[M]),n.position.set(a.x,a.y,a.z),n.lookAt(a.x,a.y+o[M],a.z)):(n.up.set(0,s[M],0),n.position.set(a.x,a.y,a.z),n.lookAt(a.x,a.y,a.z+o[M]));let d=this._cubeSize;Dr(r,A*d,M>2?d:0,d,d),l.setRenderTarget(r),f&&l.render(p,n),l.render(e,n)}l.toneMapping=u,l.autoClear=h,e.background=_}_textureToCubeUV(e,t){let i=this._renderer,r=e.mapping===cr||e.mapping===Or;r?(this._cubemapMaterial===null&&(this._cubemapMaterial=Ml()),this._cubemapMaterial.uniforms.flipEnvMap.value=e.isRenderTargetTexture===!1?-1:1):this._equirectMaterial===null&&(this._equirectMaterial=_l());let a=r?this._cubemapMaterial:this._equirectMaterial,n=this._lodMeshes[0];n.material=a;let s=a.uniforms;s.envMap.value=e;let o=this._cubeSize;Dr(t,0,0,3*o,2*o),i.setRenderTarget(t),i.render(n,ta)}_applyPMREM(e){let t=this._renderer,i=t.autoClear;t.autoClear=!1;let r=this._lodMeshes.length;for(let a=1;a<r;a++)this._applyGGXFilter(e,a-1,a);t.autoClear=i}_applyGGXFilter(e,t,i){let r=this._renderer,a=this._pingPongRenderTarget,n=this._ggxMaterial,s=this._lodMeshes[i];s.material=n;let o=n.uniforms,l=i/(this._lodMeshes.length-1),h=t/(this._lodMeshes.length-1),u=Math.sqrt(l*l-h*h),p=l*1.25,c=u*p,{_lodMax:f}=this,_=this._sizeLods[i],M=3*_*(i>f-Ur?i-f+Ur:0),A=4*(this._cubeSize-_);o.envMap.value=e.texture,o.roughness.value=c,o.mipInt.value=f-t,Dr(a,M,A,3*_,2*_),r.setRenderTarget(a),r.render(s,ta),o.envMap.value=a.texture,o.roughness.value=0,o.mipInt.value=f-i,Dr(e,M,A,3*_,2*_),r.setRenderTarget(e),r.render(s,ta)}_blur(e,t,i,r){let a=this._pingPongRenderTarget,n=Math.min(r,Math.PI)/Math.SQRT2;this._blurPass(e,a,t,i,n),this._blurPass(a,e,i,i,n)}_blurPass(e,t,i,r,a){let n=this._renderer,s=this._blurMaterial,o=this._lodMeshes[r];o.material=s;let l=s.uniforms;l.envMap.value=e.texture,l.sigma.value=a,l.mipInt.value=this._lodMax-i;let h=this._sizeLods[r],u=3*h*(r>this._lodMax-Ur?r-this._lodMax+Ur:0),p=4*(this._cubeSize-h);Dr(t,u,p,3*h,2*h),n.setRenderTarget(t),n.render(o,ta)}};function MA(e){let t=[],i=[],r=e,a=e-Ur+1+mA;for(let n=0;n<a;n++){let s=Math.pow(2,r);t.push(s);let o=1/(s-2),l=-o,h=1+o,u=[l,l,h,l,h,h,l,l,h,h,l,h],p=6,c=6,f=3,_=new Float32Array(f*c*p),M=new Float32Array(f*c*p);for(let d=0;d<p;d++){let T=d%3*2/3-1,w=d>2?0:-1,x=[T,w,0,T+2/3,w,0,T+2/3,w+1,0,T,w,0,T+2/3,w+1,0,T,w+1,0];_.set(x,f*c*d);for(let E=0;E<c;E++){let b=u[E*2]*2-1,C=u[E*2+1]*2-1;d===0?rr.set(1,C,b):d===1?rr.set(-b,1,-C):d===2?rr.set(-b,C,1):d===3?rr.set(-1,C,-b):d===4?rr.set(-b,-1,C):rr.set(b,C,-1),rr.toArray(M,(d*c+E)*f)}}let A=new Jt;A.setAttribute("position",new wi(_,f)),A.setAttribute("outputDirection",new wi(M,f)),i.push(new It(A,null)),r>Ur&&r--}return{lodMeshes:i,sizeLods:t}}function vl(e,t,i){let r=new vi(e,t,i);return r.texture.mapping=Tn,r.texture.name="PMREM.cubeUv",r.scissorTest=!0,r}function Dr(e,t,i,r,a){e.viewport.set(t,i,r,a),e.scissor.set(t,i,r,a)}function xA(e,t,i){return new Pi({name:"PMREMGGXConvolution",defines:{GGX_SAMPLES:vA,CUBEUV_TEXEL_WIDTH:1/t,CUBEUV_TEXEL_HEIGHT:1/i,CUBEUV_MAX_MIP:`${e}.0`},uniforms:{envMap:{value:null},roughness:{value:0},mipInt:{value:0}},vertexShader:bn(),fragmentShader:`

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
		`,blending:Gi,depthTest:!1,depthWrite:!1})}function SA(e,t,i){return new Pi({name:"SphericalGaussianBlur",defines:{SAMPLES:gA,CUBEUV_TEXEL_WIDTH:1/t,CUBEUV_TEXEL_HEIGHT:1/i,CUBEUV_MAX_MIP:`${e}.0`},uniforms:{envMap:{value:null},sigma:{value:0},mipInt:{value:0}},vertexShader:bn(),fragmentShader:`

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
		`,blending:Gi,depthTest:!1,depthWrite:!1})}function _l(){return new Pi({name:"EquirectangularToCubeUV",uniforms:{envMap:{value:null}},vertexShader:bn(),fragmentShader:`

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
		`,blending:Gi,depthTest:!1,depthWrite:!1})}function Ml(){return new Pi({name:"CubemapToCubeUV",uniforms:{envMap:{value:null},flipEnvMap:{value:-1}},vertexShader:bn(),fragmentShader:`

			precision mediump float;
			precision mediump int;

			uniform float flipEnvMap;

			varying vec3 vOutputDirection;

			uniform samplerCube envMap;

			void main() {

				gl_FragColor = textureCube( envMap, vec3( flipEnvMap * vOutputDirection.x, vOutputDirection.yz ) );

			}
		`,blending:Gi,depthTest:!1,depthWrite:!1})}function bn(){return`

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
			`},r=new Ta(5,5,5),a=new Pi({name:"CubemapFromEquirect",uniforms:Vr(i.uniforms),vertexShader:i.vertexShader,fragmentShader:i.fragmentShader,side:Xt,blending:Gi});a.uniforms.tEquirect.value=t;let n=new It(r,a),s=t.minFilter;return t.minFilter===or&&(t.minFilter=Ht),new Ad(1,10,this).update(e,n),t.minFilter=s,n.geometry.dispose(),n.material.dispose(),this}clear(e,t=!0,i=!0,r=!0){let a=e.getRenderTarget();for(let n=0;n<6;n++)e.setRenderTarget(this,n),e.clear(t,i,r);e.setRenderTarget(a)}};function yA(e){let t=new WeakMap,i=new WeakMap,r=null;function a(c,f=!1){return c==null?null:f?s(c):n(c)}function n(c){if(c&&c.isTexture){let f=c.mapping;if(f===Cn||f===Rn)if(t.has(c)){let _=t.get(c).texture;return o(_,c.mapping)}else{let _=c.image;if(_&&_.height>0){let M=new Wh(_.height);return M.fromEquirectangularTexture(e,c),t.set(c,M),c.addEventListener("dispose",h),o(M.texture,c.mapping)}else return null}}return c}function s(c){if(c&&c.isTexture){let f=c.mapping,_=f===Cn||f===Rn,M=f===cr||f===Or;if(_||M){let A=i.get(c),d=A!==void 0?A.texture.pmremVersion:0;if(c.isRenderTargetTexture&&c.pmremVersion!==d)return r===null&&(r=new no(e)),A=_?r.fromEquirectangular(c,A):r.fromCubemap(c,A),A.texture.pmremVersion=c.pmremVersion,i.set(c,A),A.texture;if(A!==void 0)return A.texture;{let T=c.image;return _&&T&&T.height>0||M&&T&&l(T)?(r===null&&(r=new no(e)),A=_?r.fromEquirectangular(c):r.fromCubemap(c),A.texture.pmremVersion=c.pmremVersion,i.set(c,A),c.addEventListener("dispose",u),A.texture):null}}}return c}function o(c,f){return f===Cn?c.mapping=cr:f===Rn&&(c.mapping=Or),c}function l(c){let f=0,_=6;for(let M=0;M<_;M++)c[M]!==void 0&&f++;return f===_}function h(c){let f=c.target;f.removeEventListener("dispose",h);let _=t.get(f);_!==void 0&&(t.delete(f),_.dispose())}function u(c){let f=c.target;f.removeEventListener("dispose",u);let _=i.get(f);_!==void 0&&(i.delete(f),_.dispose())}function p(){t=new WeakMap,i=new WeakMap,r!==null&&(r.dispose(),r=null)}return{get:a,dispose:p}}function EA(e){let t={};function i(r){if(t[r]!==void 0)return t[r];let a=e.getExtension(r);return t[r]=a,a}return{has:function(r){return i(r)!==null},init:function(){i("EXT_color_buffer_float"),i("WEBGL_clip_cull_distance"),i("OES_texture_float_linear"),i("EXT_color_buffer_half_float"),i("WEBGL_multisampled_render_to_texture"),i("WEBGL_render_shared_exponent")},get:function(r){let a=i(r);return a===null&&Br("WebGLRenderer: "+r+" extension not supported."),a}}}function TA(e,t,i,r){let a={},n=new WeakMap;function s(p){let c=p.target;c.index!==null&&t.remove(c.index);for(let _ in c.attributes)t.remove(c.attributes[_]);c.removeEventListener("dispose",s),delete a[c.id];let f=n.get(c);f&&(t.remove(f),n.delete(c)),r.releaseStatesOfGeometry(c),c.isInstancedBufferGeometry===!0&&delete c._maxInstanceCount,i.memory.geometries--}function o(p,c){return a[c.id]===!0||(c.addEventListener("dispose",s),a[c.id]=!0,i.memory.geometries++),c}function l(p){let c=p.attributes;for(let f in c)t.update(c[f],e.ARRAY_BUFFER)}function h(p){let c=[],f=p.index,_=p.attributes.position,M=0;if(_===void 0)return;if(f!==null){let T=f.array;M=f.version;for(let w=0,x=T.length;w<x;w+=3){let E=T[w+0],b=T[w+1],C=T[w+2];c.push(E,b,b,C,C,E)}}else{let T=_.array;M=_.version;for(let w=0,x=T.length/3-1;w<x;w+=3){let E=w+0,b=w+1,C=w+2;c.push(E,b,b,C,C,E)}}let A=new(_.count>=65535?fh:ph)(c,1);A.version=M;let d=n.get(p);d&&t.remove(d),n.set(p,A)}function u(p){let c=n.get(p);if(c){let f=p.index;f!==null&&c.version<f.version&&h(p)}else h(p);return n.get(p)}return{get:o,update:l,getWireframeAttribute:u}}function bA(e,t,i){let r;function a(p){r=p}let n,s;function o(p){n=p.type,s=p.bytesPerElement}function l(p,c){e.drawElements(r,c,n,p*s),i.update(c,r,1)}function h(p,c,f){f!==0&&(e.drawElementsInstanced(r,c,n,p*s,f),i.update(c,r,f))}function u(p,c,f){if(f===0)return;t.get("WEBGL_multi_draw").multiDrawElementsWEBGL(r,c,0,n,p,0,f);let _=0;for(let M=0;M<f;M++)_+=c[M];i.update(_,r,1)}this.setMode=a,this.setIndex=o,this.render=l,this.renderInstances=h,this.renderMultiDraw=u}function wA(e){let t={geometries:0,textures:0},i={frame:0,calls:0,triangles:0,points:0,lines:0};function r(n,s,o){switch(i.calls++,s){case e.TRIANGLES:i.triangles+=o*(n/3);break;case e.LINES:i.lines+=o*(n/2);break;case e.LINE_STRIP:i.lines+=o*(n-1);break;case e.LINE_LOOP:i.lines+=o*n;break;case e.POINTS:i.points+=o*n;break;default:Xe("WebGLInfo: Unknown draw mode:",s);break}}function a(){i.calls=0,i.triangles=0,i.points=0,i.lines=0}return{memory:t,render:i,programs:null,autoReset:!0,reset:a,update:r}}function CA(e,t,i){let r=new WeakMap,a=new Dt;function n(s,o,l){let h=s.morphTargetInfluences,u=o.morphAttributes.position||o.morphAttributes.normal||o.morphAttributes.color,p=u!==void 0?u.length:0,c=r.get(o);if(c===void 0||c.count!==p){let f=function(){m.dispose(),r.delete(o),o.removeEventListener("dispose",f)};c!==void 0&&c.texture.dispose();let _=o.morphAttributes.position!==void 0,M=o.morphAttributes.normal!==void 0,A=o.morphAttributes.color!==void 0,d=o.morphAttributes.position||[],T=o.morphAttributes.normal||[],w=o.morphAttributes.color||[],x=0;_===!0&&(x=1),M===!0&&(x=2),A===!0&&(x=3);let E=o.attributes.position.count*x,b=1;E>t.maxTextureSize&&(b=Math.ceil(E/t.maxTextureSize),E=t.maxTextureSize);let C=new Float32Array(E*b*4*p),m=new oh(C,E,b,p);m.type=Ai,m.needsUpdate=!0;let S=x*4;for(let z=0;z<p;z++){let L=d[z],I=T[z],Q=w[z],D=E*b*4*z;for(let O=0;O<L.count;O++){let Z=O*S;_===!0&&(a.fromBufferAttribute(L,O),C[D+Z+0]=a.x,C[D+Z+1]=a.y,C[D+Z+2]=a.z,C[D+Z+3]=0),M===!0&&(a.fromBufferAttribute(I,O),C[D+Z+4]=a.x,C[D+Z+5]=a.y,C[D+Z+6]=a.z,C[D+Z+7]=0),A===!0&&(a.fromBufferAttribute(Q,O),C[D+Z+8]=a.x,C[D+Z+9]=a.y,C[D+Z+10]=a.z,C[D+Z+11]=Q.itemSize===4?a.w:1)}}c={count:p,texture:m,size:new _e(E,b)},r.set(o,c),o.addEventListener("dispose",f)}if(s.isInstancedMesh===!0&&s.morphTexture!==null)l.getUniforms().setValue(e,"morphTexture",s.morphTexture,i);else{let f=0;for(let M=0;M<h.length;M++)f+=h[M];let _=o.morphTargetsRelative?1:1-f;l.getUniforms().setValue(e,"morphTargetBaseInfluence",_),l.getUniforms().setValue(e,"morphTargetInfluences",h)}l.getUniforms().setValue(e,"morphTargetsTexture",c.texture,i),l.getUniforms().setValue(e,"morphTargetsTextureSize",c.size)}return{update:n}}function RA(e,t,i,r,a){let n=new WeakMap;function s(h){let u=a.render.frame,p=h.geometry,c=t.get(h,p);if(n.get(c)!==u&&(t.update(c),n.set(c,u)),h.isInstancedMesh&&(h.hasEventListener("dispose",l)===!1&&h.addEventListener("dispose",l),n.get(h)!==u&&(i.update(h.instanceMatrix,e.ARRAY_BUFFER),h.instanceColor!==null&&i.update(h.instanceColor,e.ARRAY_BUFFER),n.set(h,u))),h.isSkinnedMesh){let f=h.skeleton;n.get(f)!==u&&(f.update(),n.set(f,u))}return c}function o(){n=new WeakMap}function l(h){let u=h.target;u.removeEventListener("dispose",l),r.releaseStatesOfObject(u),i.remove(u.instanceMatrix),u.instanceColor!==null&&i.remove(u.instanceColor)}return{update:s,dispose:o}}var PA={[kl]:"LINEAR_TONE_MAPPING",[Wl]:"REINHARD_TONE_MAPPING",[Ql]:"CINEON_TONE_MAPPING",[Xl]:"ACES_FILMIC_TONE_MAPPING",[Yl]:"AGX_TONE_MAPPING",[ho]:"NEUTRAL_TONE_MAPPING",[jl]:"CUSTOM_TONE_MAPPING"};function DA(e,t,i,r,a,n){let s=new vi(t,i,{type:e,depthBuffer:a,stencilBuffer:n,samples:r?4:0,storeMultisampledDepthBuffer:!1,storeMultisampledStencilBuffer:!1,resolveDepthBuffer:!1,resolveStencilBuffer:!1}),o=null,l=null,h=new Jt;h.setAttribute("position",new St([-1,3,0,-1,-1,0,3,-1,0],3)),h.setAttribute("uv",new St([0,2,0,0,2,0],2));let u=new Yu({uniforms:{tDiffuse:{value:null}},vertexShader:`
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
			}`,depthTest:!1,depthWrite:!1}),p=new It(h,u),c=new Eo(-1,1,1,-1,0,1),f=null,_=null,M=!1,A,d=null,T=[],w=!1;this.setSize=function(x,E){s.setSize(x,E),o!==null&&o.setSize(x,E),l!==null&&l.setSize(x,E);for(let b=0;b<T.length;b++){let C=T[b];C.setSize&&C.setSize(x,E)}},this.setEffects=function(x){T=x,w=T.length>0&&T[0].isRenderPass===!0;let E=s.width,b=s.height;T.length>0&&o===null&&(o=new vi(E,b,{type:Ri,depthBuffer:!1,stencilBuffer:!1}),l=new vi(E,b,{type:Ri,depthBuffer:!1,stencilBuffer:!1}));for(let C=0;C<T.length;C++){let m=T[C];m.setSize&&m.setSize(E,b)}},this.begin=function(x,E){if(M||x.toneMapping===gi&&T.length===0)return!1;if(d=E,E!==null){let b=E.width,C=E.height;(s.width!==b||s.height!==C)&&this.setSize(b,C)}return w===!1&&x.setRenderTarget(s),A=x.toneMapping,x.toneMapping=gi,!0},this.hasRenderPass=function(){return w},this.end=function(x,E){x.toneMapping=A,M=!0;let b=s,C=o;for(let m=0;m<T.length;m++){let S=T[m];S.enabled!==!1&&(S.render(x,C,b,E),S.needsSwap!==!1&&(b=C,C=C===o?l:o))}if(f!==x.outputColorSpace||_!==x.toneMapping){f=x.outputColorSpace,_=x.toneMapping,u.defines={},dt.getTransfer(f)===_t&&(u.defines.SRGB_TRANSFER="");let m=PA[_];m&&(u.defines[m]=""),u.needsUpdate=!0}u.uniforms.tDiffuse.value=b.texture,x.setRenderTarget(d),x.render(p,c),d=null,M=!1},this.isCompositing=function(){return M},this.dispose=function(){s.dispose(),o!==null&&o.dispose(),l!==null&&l.dispose(),h.dispose(),u.dispose()}}var Qh=new li,so=new _a(1,1),Xh=new oh,jh=new kc,Yh=new vh,xl=[],Sl=[],yl=new Float32Array(16),El=new Float32Array(9),Tl=new Float32Array(4);function Wr(e,t,i){let r=e[0];if(r<=0||r>0)return e;let a=t*i,n=xl[a];if(n===void 0&&(n=new Float32Array(a),xl[a]=n),t!==0){r.toArray(n,0);for(let s=1,o=0;s!==t;++s)o+=i,e[s].toArray(n,o)}return n}function Nt(e,t){if(e.length!==t.length)return!1;for(let i=0,r=e.length;i<r;i++)if(e[i]!==t[i])return!1;return!0}function Ut(e,t){for(let i=0,r=t.length;i<r;i++)e[i]=t[i]}function wn(e,t){let i=Sl[t];i===void 0&&(i=new Int32Array(t),Sl[t]=i);for(let r=0;r!==t;++r)i[r]=e.allocateTextureUnit();return i}function LA(e,t){let i=this.cache;i[0]!==t&&(e.uniform1f(this.addr,t),i[0]=t)}function IA(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y)&&(e.uniform2f(this.addr,t.x,t.y),i[0]=t.x,i[1]=t.y);else{if(Nt(i,t))return;e.uniform2fv(this.addr,t),Ut(i,t)}}function NA(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z)&&(e.uniform3f(this.addr,t.x,t.y,t.z),i[0]=t.x,i[1]=t.y,i[2]=t.z);else if(t.r!==void 0)(i[0]!==t.r||i[1]!==t.g||i[2]!==t.b)&&(e.uniform3f(this.addr,t.r,t.g,t.b),i[0]=t.r,i[1]=t.g,i[2]=t.b);else{if(Nt(i,t))return;e.uniform3fv(this.addr,t),Ut(i,t)}}function UA(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z||i[3]!==t.w)&&(e.uniform4f(this.addr,t.x,t.y,t.z,t.w),i[0]=t.x,i[1]=t.y,i[2]=t.z,i[3]=t.w);else{if(Nt(i,t))return;e.uniform4fv(this.addr,t),Ut(i,t)}}function BA(e,t){let i=this.cache,r=t.elements;if(r===void 0){if(Nt(i,t))return;e.uniformMatrix2fv(this.addr,!1,t),Ut(i,t)}else{if(Nt(i,r))return;Tl.set(r),e.uniformMatrix2fv(this.addr,!1,Tl),Ut(i,r)}}function FA(e,t){let i=this.cache,r=t.elements;if(r===void 0){if(Nt(i,t))return;e.uniformMatrix3fv(this.addr,!1,t),Ut(i,t)}else{if(Nt(i,r))return;El.set(r),e.uniformMatrix3fv(this.addr,!1,El),Ut(i,r)}}function OA(e,t){let i=this.cache,r=t.elements;if(r===void 0){if(Nt(i,t))return;e.uniformMatrix4fv(this.addr,!1,t),Ut(i,t)}else{if(Nt(i,r))return;yl.set(r),e.uniformMatrix4fv(this.addr,!1,yl),Ut(i,r)}}function zA(e,t){let i=this.cache;i[0]!==t&&(e.uniform1i(this.addr,t),i[0]=t)}function HA(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y)&&(e.uniform2i(this.addr,t.x,t.y),i[0]=t.x,i[1]=t.y);else{if(Nt(i,t))return;e.uniform2iv(this.addr,t),Ut(i,t)}}function GA(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z)&&(e.uniform3i(this.addr,t.x,t.y,t.z),i[0]=t.x,i[1]=t.y,i[2]=t.z);else{if(Nt(i,t))return;e.uniform3iv(this.addr,t),Ut(i,t)}}function VA(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z||i[3]!==t.w)&&(e.uniform4i(this.addr,t.x,t.y,t.z,t.w),i[0]=t.x,i[1]=t.y,i[2]=t.z,i[3]=t.w);else{if(Nt(i,t))return;e.uniform4iv(this.addr,t),Ut(i,t)}}function kA(e,t){let i=this.cache;i[0]!==t&&(e.uniform1ui(this.addr,t),i[0]=t)}function WA(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y)&&(e.uniform2ui(this.addr,t.x,t.y),i[0]=t.x,i[1]=t.y);else{if(Nt(i,t))return;e.uniform2uiv(this.addr,t),Ut(i,t)}}function QA(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z)&&(e.uniform3ui(this.addr,t.x,t.y,t.z),i[0]=t.x,i[1]=t.y,i[2]=t.z);else{if(Nt(i,t))return;e.uniform3uiv(this.addr,t),Ut(i,t)}}function XA(e,t){let i=this.cache;if(t.x!==void 0)(i[0]!==t.x||i[1]!==t.y||i[2]!==t.z||i[3]!==t.w)&&(e.uniform4ui(this.addr,t.x,t.y,t.z,t.w),i[0]=t.x,i[1]=t.y,i[2]=t.z,i[3]=t.w);else{if(Nt(i,t))return;e.uniform4uiv(this.addr,t),Ut(i,t)}}function jA(e,t,i){let r=this.cache,a=i.allocateTextureUnit();r[0]!==a&&(e.uniform1i(this.addr,a),r[0]=a);let n;this.type===e.SAMPLER_2D_SHADOW?(so.compareFunction=i.isReversedDepthBuffer()?_o:vo,n=so):n=Qh,i.setTexture2D(t||n,a)}function YA(e,t,i){let r=this.cache,a=i.allocateTextureUnit();r[0]!==a&&(e.uniform1i(this.addr,a),r[0]=a),i.setTexture3D(t||jh,a)}function qA(e,t,i){let r=this.cache,a=i.allocateTextureUnit();r[0]!==a&&(e.uniform1i(this.addr,a),r[0]=a),i.setTextureCube(t||Yh,a)}function JA(e,t,i){let r=this.cache,a=i.allocateTextureUnit();r[0]!==a&&(e.uniform1i(this.addr,a),r[0]=a),i.setTexture2DArray(t||Xh,a)}function ZA(e){switch(e){case 5126:return LA;case 35664:return IA;case 35665:return NA;case 35666:return UA;case 35674:return BA;case 35675:return FA;case 35676:return OA;case 5124:case 35670:return zA;case 35667:case 35671:return HA;case 35668:case 35672:return GA;case 35669:case 35673:return VA;case 5125:return kA;case 36294:return WA;case 36295:return QA;case 36296:return XA;case 35678:case 36198:case 36298:case 36306:case 35682:return jA;case 35679:case 36299:case 36307:return YA;case 35680:case 36300:case 36308:case 36293:return qA;case 36289:case 36303:case 36311:case 36292:return JA}}function KA(e,t){e.uniform1fv(this.addr,t)}function $A(e,t){let i=Wr(t,this.size,2);e.uniform2fv(this.addr,i)}function em(e,t){let i=Wr(t,this.size,3);e.uniform3fv(this.addr,i)}function tm(e,t){let i=Wr(t,this.size,4);e.uniform4fv(this.addr,i)}function im(e,t){let i=Wr(t,this.size,4);e.uniformMatrix2fv(this.addr,!1,i)}function rm(e,t){let i=Wr(t,this.size,9);e.uniformMatrix3fv(this.addr,!1,i)}function am(e,t){let i=Wr(t,this.size,16);e.uniformMatrix4fv(this.addr,!1,i)}function nm(e,t){e.uniform1iv(this.addr,t)}function sm(e,t){e.uniform2iv(this.addr,t)}function om(e,t){e.uniform3iv(this.addr,t)}function lm(e,t){e.uniform4iv(this.addr,t)}function hm(e,t){e.uniform1uiv(this.addr,t)}function cm(e,t){e.uniform2uiv(this.addr,t)}function um(e,t){e.uniform3uiv(this.addr,t)}function dm(e,t){e.uniform4uiv(this.addr,t)}function pm(e,t,i){let r=this.cache,a=t.length,n=wn(i,a);Nt(r,n)||(e.uniform1iv(this.addr,n),Ut(r,n));let s;this.type===e.SAMPLER_2D_SHADOW?s=so:s=Qh;for(let o=0;o!==a;++o)i.setTexture2D(t[o]||s,n[o])}function fm(e,t,i){let r=this.cache,a=t.length,n=wn(i,a);Nt(r,n)||(e.uniform1iv(this.addr,n),Ut(r,n));for(let s=0;s!==a;++s)i.setTexture3D(t[s]||jh,n[s])}function Am(e,t,i){let r=this.cache,a=t.length,n=wn(i,a);Nt(r,n)||(e.uniform1iv(this.addr,n),Ut(r,n));for(let s=0;s!==a;++s)i.setTextureCube(t[s]||Yh,n[s])}function mm(e,t,i){let r=this.cache,a=t.length,n=wn(i,a);Nt(r,n)||(e.uniform1iv(this.addr,n),Ut(r,n));for(let s=0;s!==a;++s)i.setTexture2DArray(t[s]||Xh,n[s])}function gm(e){switch(e){case 5126:return KA;case 35664:return $A;case 35665:return em;case 35666:return tm;case 35674:return im;case 35675:return rm;case 35676:return am;case 5124:case 35670:return nm;case 35667:case 35671:return sm;case 35668:case 35672:return om;case 35669:case 35673:return lm;case 5125:return hm;case 36294:return cm;case 36295:return um;case 36296:return dm;case 35678:case 36198:case 36298:case 36306:case 35682:return pm;case 35679:case 36299:case 36307:return fm;case 35680:case 36300:case 36308:case 36293:return Am;case 36289:case 36303:case 36311:case 36292:return mm}}var vm=class{constructor(e,t,i){this.id=e,this.addr=i,this.cache=[],this.type=t.type,this.setValue=ZA(t.type)}},_m=class{constructor(e,t,i){this.id=e,this.addr=i,this.cache=[],this.type=t.type,this.size=t.size,this.setValue=gm(t.type)}},Mm=class{constructor(e){this.id=e,this.seq=[],this.map={}}setValue(e,t,i){let r=this.seq;for(let a=0,n=r.length;a!==n;++a){let s=r[a];s.setValue(e,t[s.id],i)}}},us=/(\w+)(\])?(\[|\.)?/g;function bl(e,t){e.seq.push(t),e.map[t.id]=t}function xm(e,t,i){let r=e.name,a=r.length;for(us.lastIndex=0;;){let n=us.exec(r),s=us.lastIndex,o=n[1],l=n[2]==="]",h=n[3];if(l&&(o=o|0),h===void 0||h==="["&&s+2===a){bl(i,h===void 0?new vm(o,e,t):new _m(o,e,t));break}else{let u=i.map[o];u===void 0&&(u=new Mm(o),bl(i,u)),i=u}}}var mn=class{constructor(e,t){this.seq=[],this.map={};let i=e.getProgramParameter(t,e.ACTIVE_UNIFORMS);for(let n=0;n<i;++n){let s=e.getActiveUniform(t,n),o=e.getUniformLocation(t,s.name);xm(s,o,this)}let r=[],a=[];for(let n of this.seq)n.type===e.SAMPLER_2D_SHADOW||n.type===e.SAMPLER_CUBE_SHADOW||n.type===e.SAMPLER_2D_ARRAY_SHADOW?r.push(n):a.push(n);r.length>0&&(this.seq=r.concat(a))}setValue(e,t,i,r){let a=this.map[t];a!==void 0&&a.setValue(e,i,r)}setOptional(e,t,i){let r=t[i];r!==void 0&&this.setValue(e,i,r)}static upload(e,t,i,r){for(let a=0,n=t.length;a!==n;++a){let s=t[a],o=i[s.id];o.needsUpdate!==!1&&s.setValue(e,o.value,r)}}static seqWithValue(e,t){let i=[];for(let r=0,a=e.length;r!==a;++r){let n=e[r];n.id in t&&i.push(n)}return i}};function wl(e,t,i){let r=e.createShader(t);return e.shaderSource(r,i),e.compileShader(r),r}var Sm=37297,ym=0;function Em(e,t){let i=e.split(`
`),r=[],a=Math.max(t-6,0),n=Math.min(t+6,i.length);for(let s=a;s<n;s++){let o=s+1;r.push(`${o===t?">":" "} ${o}: ${i[s]}`)}return r.join(`
`)}var Cl=new et;function Tm(e){dt._getMatrix(Cl,dt.workingColorSpace,e);let t=`mat3( ${Cl.elements.map(i=>i.toFixed(4))} )`;switch(dt.getTransfer(e)){case xn:return[t,"LinearTransferOETF"];case _t:return[t,"sRGBTransferOETF"];default:return Qe("WebGLProgram: Unsupported color space: ",e),[t,"LinearTransferOETF"]}}function Rl(e,t,i){let r=e.getShaderParameter(t,e.COMPILE_STATUS),a=(e.getShaderInfoLog(t)||"").trim();if(r&&a==="")return"";let n=/ERROR: 0:(\d+)/.exec(a);if(n){let s=parseInt(n[1]);return i.toUpperCase()+`

`+a+`

`+Em(e.getShaderSource(t),s)}else return a}function bm(e,t){let i=Tm(t);return[`vec4 ${e}( vec4 value ) {`,`	return ${i[1]}( vec4( value.rgb * ${i[0]}, value.a ) );`,"}"].join(`
`)}var wm={[kl]:"Linear",[Wl]:"Reinhard",[Ql]:"Cineon",[Xl]:"ACESFilmic",[Yl]:"AgX",[ho]:"Neutral",[jl]:"Custom"};function Cm(e,t){let i=wm[t];return i===void 0?(Qe("WebGLProgram: Unsupported toneMapping:",t),"vec3 "+e+"( vec3 color ) { return LinearToneMapping( color ); }"):"vec3 "+e+"( vec3 color ) { return "+i+"ToneMapping( color ); }"}var an=new F;function Rm(){dt.getLuminanceCoefficients(an);let e=an.x.toFixed(4),t=an.y.toFixed(4),i=an.z.toFixed(4);return["float luminance( const in vec3 rgb ) {",`	const vec3 weights = vec3( ${e}, ${t}, ${i} );`,"	return dot( weights, rgb );","}"].join(`
`)}function Pm(e){return[e.extensionClipCullDistance?"#extension GL_ANGLE_clip_cull_distance : require":"",e.extensionMultiDraw?"#extension GL_ANGLE_multi_draw : require":""].filter(oa).join(`
`)}function Dm(e){let t=[];for(let i in e){let r=e[i];r!==!1&&t.push("#define "+i+" "+r)}return t.join(`
`)}function Lm(e,t){let i={},r=e.getProgramParameter(t,e.ACTIVE_ATTRIBUTES);for(let a=0;a<r;a++){let n=e.getActiveAttrib(t,a),s=n.name,o=1;n.type===e.FLOAT_MAT2&&(o=2),n.type===e.FLOAT_MAT3&&(o=3),n.type===e.FLOAT_MAT4&&(o=4),i[s]={type:n.type,location:e.getAttribLocation(t,s),locationSize:o}}return i}function oa(e){return e!==""}function Pl(e,t){let i=t.numSpotLightShadows+t.numSpotLightMaps-t.numSpotLightShadowsWithMaps;return e.replace(/NUM_SUN_LIGHTS/g,t.numSunLights).replace(/NUM_DIR_LIGHTS/g,t.numDirLights).replace(/NUM_SPOT_LIGHTS/g,t.numSpotLights).replace(/NUM_SPOT_LIGHT_MAPS/g,t.numSpotLightMaps).replace(/NUM_SPOT_LIGHT_COORDS/g,i).replace(/NUM_RECT_AREA_LIGHTS/g,t.numRectAreaLights).replace(/NUM_POINT_LIGHTS/g,t.numPointLights).replace(/NUM_HEMI_LIGHTS/g,t.numHemiLights).replace(/NUM_SUN_LIGHT_SHADOWS/g,t.numSunLightShadows).replace(/NUM_DIR_LIGHT_SHADOWS/g,t.numDirLightShadows).replace(/NUM_SPOT_LIGHT_SHADOWS_WITH_MAPS/g,t.numSpotLightShadowsWithMaps).replace(/NUM_SPOT_LIGHT_SHADOWS/g,t.numSpotLightShadows).replace(/NUM_POINT_LIGHT_SHADOWS/g,t.numPointLightShadows)}function Dl(e,t){return e.replace(/NUM_CLIPPING_PLANES/g,t.numClippingPlanes).replace(/UNION_CLIPPING_PLANES/g,t.numClippingPlanes-t.numClipIntersection)}var Im=/^[ \t]*#include +<([\w\d./]+)>/gm;function oo(e){return e.replace(Im,Um)}var Nm=new Map;function Um(e,t){let i=rt[t];if(i===void 0){let r=Nm.get(t);if(r!==void 0)i=rt[r],Qe('WebGLRenderer: Shader chunk "%s" has been deprecated. Use "%s" instead.',t,r);else throw new Error("THREE.WebGLProgram: Can not resolve #include <"+t+">")}return oo(i)}var Bm=/#pragma unroll_loop_start\s+for\s*\(\s*int\s+i\s*=\s*(\d+)\s*;\s*i\s*<\s*(\d+)\s*;\s*i\s*\+\+\s*\)\s*{([\s\S]+?)}\s+#pragma unroll_loop_end/g;function Ll(e){return e.replace(Bm,Fm)}function Fm(e,t,i,r){let a="";for(let n=parseInt(t);n<parseInt(i);n++)a+=r.replace(/\[\s*i\s*\]/g,"[ "+n+" ]").replace(/UNROLLED_LOOP_INDEX/g,n);return a}function Il(e){let t=`precision ${e.precision} float;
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
#define LOW_PRECISION`),t}var Om={[ha]:"SHADOWMAP_TYPE_PCF",[na]:"SHADOWMAP_TYPE_VSM"};function zm(e){return Om[e.shadowMapType]||"SHADOWMAP_TYPE_BASIC"}var Hm={[cr]:"ENVMAP_TYPE_CUBE",[Or]:"ENVMAP_TYPE_CUBE",[Tn]:"ENVMAP_TYPE_CUBE_UV"};function Gm(e){return e.envMap===!1?"ENVMAP_TYPE_CUBE":Hm[e.envMapMode]||"ENVMAP_TYPE_CUBE"}var Vm={[Or]:"ENVMAP_MODE_REFRACTION"};function km(e){return e.envMap===!1?"ENVMAP_MODE_REFLECTION":Vm[e.envMapMode]||"ENVMAP_MODE_REFLECTION"}var Wm={[Vl]:"ENVMAP_BLENDING_MULTIPLY",[_c]:"ENVMAP_BLENDING_MIX",[Mc]:"ENVMAP_BLENDING_ADD"};function Qm(e){return e.envMap===!1?"ENVMAP_BLENDING_NONE":Wm[e.combine]||"ENVMAP_BLENDING_NONE"}function Xm(e){let t=e.envMapCubeUVHeight;if(t===null)return null;let i=Math.log2(t)-2,r=1/t;return{texelWidth:1/(3*Math.max(Math.pow(2,i),112)),texelHeight:r,maxMip:i}}function jm(e,t,i,r){let a=e.getContext(),n=i.defines,s=i.vertexShader,o=i.fragmentShader,l=zm(i),h=Gm(i),u=km(i),p=Qm(i),c=Xm(i),f=Pm(i),_=Dm(n),M=a.createProgram(),A,d,T=i.glslVersion?"#version "+i.glslVersion+`
`:"";i.isRawShaderMaterial?(A=["#define SHADER_TYPE "+i.shaderType,"#define SHADER_NAME "+i.shaderName,_].filter(oa).join(`
`),A.length>0&&(A+=`
`),d=["#define SHADER_TYPE "+i.shaderType,"#define SHADER_NAME "+i.shaderName,_].filter(oa).join(`
`),d.length>0&&(d+=`
`)):(A=[Il(i),"#define SHADER_TYPE "+i.shaderType,"#define SHADER_NAME "+i.shaderName,_,i.extensionClipCullDistance?"#define USE_CLIP_DISTANCE":"",i.batching?"#define USE_BATCHING":"",i.batchingColor?"#define USE_BATCHING_COLOR":"",i.instancing?"#define USE_INSTANCING":"",i.instancingColor?"#define USE_INSTANCING_COLOR":"",i.instancingMorph?"#define USE_INSTANCING_MORPH":"",i.useFog&&i.fog?"#define USE_FOG":"",i.useFog&&i.fogExp2?"#define FOG_EXP2":"",i.map?"#define USE_MAP":"",i.envMap?"#define USE_ENVMAP":"",i.envMap?"#define "+u:"",i.lightMap?"#define USE_LIGHTMAP":"",i.aoMap?"#define USE_AOMAP":"",i.bumpMap?"#define USE_BUMPMAP":"",i.normalMap?"#define USE_NORMALMAP":"",i.normalMapObjectSpace?"#define USE_NORMALMAP_OBJECTSPACE":"",i.normalMapTangentSpace?"#define USE_NORMALMAP_TANGENTSPACE":"",i.displacementMap?"#define USE_DISPLACEMENTMAP":"",i.emissiveMap?"#define USE_EMISSIVEMAP":"",i.anisotropy?"#define USE_ANISOTROPY":"",i.anisotropyMap?"#define USE_ANISOTROPYMAP":"",i.clearcoatMap?"#define USE_CLEARCOATMAP":"",i.clearcoatRoughnessMap?"#define USE_CLEARCOAT_ROUGHNESSMAP":"",i.clearcoatNormalMap?"#define USE_CLEARCOAT_NORMALMAP":"",i.iridescenceMap?"#define USE_IRIDESCENCEMAP":"",i.iridescenceThicknessMap?"#define USE_IRIDESCENCE_THICKNESSMAP":"",i.specularMap?"#define USE_SPECULARMAP":"",i.specularColorMap?"#define USE_SPECULAR_COLORMAP":"",i.specularIntensityMap?"#define USE_SPECULAR_INTENSITYMAP":"",i.roughnessMap?"#define USE_ROUGHNESSMAP":"",i.metalnessMap?"#define USE_METALNESSMAP":"",i.alphaMap?"#define USE_ALPHAMAP":"",i.alphaHash?"#define USE_ALPHAHASH":"",i.transmission?"#define USE_TRANSMISSION":"",i.transmissionMap?"#define USE_TRANSMISSIONMAP":"",i.thicknessMap?"#define USE_THICKNESSMAP":"",i.sheenColorMap?"#define USE_SHEEN_COLORMAP":"",i.sheenRoughnessMap?"#define USE_SHEEN_ROUGHNESSMAP":"",i.mapUv?"#define MAP_UV "+i.mapUv:"",i.alphaMapUv?"#define ALPHAMAP_UV "+i.alphaMapUv:"",i.lightMapUv?"#define LIGHTMAP_UV "+i.lightMapUv:"",i.aoMapUv?"#define AOMAP_UV "+i.aoMapUv:"",i.emissiveMapUv?"#define EMISSIVEMAP_UV "+i.emissiveMapUv:"",i.bumpMapUv?"#define BUMPMAP_UV "+i.bumpMapUv:"",i.normalMapUv?"#define NORMALMAP_UV "+i.normalMapUv:"",i.displacementMapUv?"#define DISPLACEMENTMAP_UV "+i.displacementMapUv:"",i.metalnessMapUv?"#define METALNESSMAP_UV "+i.metalnessMapUv:"",i.roughnessMapUv?"#define ROUGHNESSMAP_UV "+i.roughnessMapUv:"",i.anisotropyMapUv?"#define ANISOTROPYMAP_UV "+i.anisotropyMapUv:"",i.clearcoatMapUv?"#define CLEARCOATMAP_UV "+i.clearcoatMapUv:"",i.clearcoatNormalMapUv?"#define CLEARCOAT_NORMALMAP_UV "+i.clearcoatNormalMapUv:"",i.clearcoatRoughnessMapUv?"#define CLEARCOAT_ROUGHNESSMAP_UV "+i.clearcoatRoughnessMapUv:"",i.iridescenceMapUv?"#define IRIDESCENCEMAP_UV "+i.iridescenceMapUv:"",i.iridescenceThicknessMapUv?"#define IRIDESCENCE_THICKNESSMAP_UV "+i.iridescenceThicknessMapUv:"",i.sheenColorMapUv?"#define SHEEN_COLORMAP_UV "+i.sheenColorMapUv:"",i.sheenRoughnessMapUv?"#define SHEEN_ROUGHNESSMAP_UV "+i.sheenRoughnessMapUv:"",i.specularMapUv?"#define SPECULARMAP_UV "+i.specularMapUv:"",i.specularColorMapUv?"#define SPECULAR_COLORMAP_UV "+i.specularColorMapUv:"",i.specularIntensityMapUv?"#define SPECULAR_INTENSITYMAP_UV "+i.specularIntensityMapUv:"",i.transmissionMapUv?"#define TRANSMISSIONMAP_UV "+i.transmissionMapUv:"",i.thicknessMapUv?"#define THICKNESSMAP_UV "+i.thicknessMapUv:"",i.vertexTangents&&i.flatShading===!1?"#define USE_TANGENT":"",i.vertexNormals?"#define HAS_NORMAL":"",i.vertexColors?"#define USE_COLOR":"",i.vertexAlphas?"#define USE_COLOR_ALPHA":"",i.vertexUv1s?"#define USE_UV1":"",i.vertexUv2s?"#define USE_UV2":"",i.vertexUv3s?"#define USE_UV3":"",i.pointsUvs?"#define USE_POINTS_UV":"",i.flatShading?"#define FLAT_SHADED":"",i.skinning?"#define USE_SKINNING":"",i.morphTargets?"#define USE_MORPHTARGETS":"",i.morphNormals&&i.flatShading===!1?"#define USE_MORPHNORMALS":"",i.morphColors?"#define USE_MORPHCOLORS":"",i.morphTargetsCount>0?"#define MORPHTARGETS_TEXTURE_STRIDE "+i.morphTextureStride:"",i.morphTargetsCount>0?"#define MORPHTARGETS_COUNT "+i.morphTargetsCount:"",i.doubleSided?"#define DOUBLE_SIDED":"",i.flipSided?"#define FLIP_SIDED":"",i.shadowMapEnabled?"#define USE_SHADOWMAP":"",i.shadowMapEnabled?"#define "+l:"",i.sizeAttenuation?"#define USE_SIZEATTENUATION":"",i.numLightProbes>0?"#define USE_LIGHT_PROBES":"",i.logarithmicDepthBuffer?"#define USE_LOGARITHMIC_DEPTH_BUFFER":"",i.reversedDepthBuffer?"#define USE_REVERSED_DEPTH_BUFFER":"","uniform mat4 modelMatrix;","uniform mat4 modelViewMatrix;","uniform mat4 projectionMatrix;","uniform mat4 viewMatrix;","uniform mat3 normalMatrix;","uniform vec3 cameraPosition;","uniform bool isOrthographic;","#ifdef USE_INSTANCING","	attribute mat4 instanceMatrix;","#endif","#ifdef USE_INSTANCING_COLOR","	attribute vec3 instanceColor;","#endif","#ifdef USE_INSTANCING_MORPH","	uniform sampler2D morphTexture;","#endif","attribute vec3 position;","attribute vec3 normal;","attribute vec2 uv;","#ifdef USE_UV1","	attribute vec2 uv1;","#endif","#ifdef USE_UV2","	attribute vec2 uv2;","#endif","#ifdef USE_UV3","	attribute vec2 uv3;","#endif","#ifdef USE_TANGENT","	attribute vec4 tangent;","#endif","#if defined( USE_COLOR_ALPHA )","	attribute vec4 color;","#elif defined( USE_COLOR )","	attribute vec3 color;","#endif","#ifdef USE_SKINNING","	attribute vec4 skinIndex;","	attribute vec4 skinWeight;","#endif",`
`].filter(oa).join(`
`),d=[Il(i),"#define SHADER_TYPE "+i.shaderType,"#define SHADER_NAME "+i.shaderName,_,i.useFog&&i.fog?"#define USE_FOG":"",i.useFog&&i.fogExp2?"#define FOG_EXP2":"",i.alphaToCoverage?"#define ALPHA_TO_COVERAGE":"",i.map?"#define USE_MAP":"",i.matcap?"#define USE_MATCAP":"",i.envMap?"#define USE_ENVMAP":"",i.envMap?"#define "+h:"",i.envMap?"#define "+u:"",i.envMap?"#define "+p:"",c?"#define CUBEUV_TEXEL_WIDTH "+c.texelWidth:"",c?"#define CUBEUV_TEXEL_HEIGHT "+c.texelHeight:"",c?"#define CUBEUV_MAX_MIP "+c.maxMip+".0":"",i.lightMap?"#define USE_LIGHTMAP":"",i.aoMap?"#define USE_AOMAP":"",i.bumpMap?"#define USE_BUMPMAP":"",i.normalMap?"#define USE_NORMALMAP":"",i.normalMapObjectSpace?"#define USE_NORMALMAP_OBJECTSPACE":"",i.normalMapTangentSpace?"#define USE_NORMALMAP_TANGENTSPACE":"",i.packedNormalMap?"#define USE_PACKED_NORMALMAP":"",i.emissiveMap?"#define USE_EMISSIVEMAP":"",i.anisotropy?"#define USE_ANISOTROPY":"",i.anisotropyMap?"#define USE_ANISOTROPYMAP":"",i.clearcoat?"#define USE_CLEARCOAT":"",i.clearcoatMap?"#define USE_CLEARCOATMAP":"",i.clearcoatRoughnessMap?"#define USE_CLEARCOAT_ROUGHNESSMAP":"",i.clearcoatNormalMap?"#define USE_CLEARCOAT_NORMALMAP":"",i.dispersion?"#define USE_DISPERSION":"",i.retroreflection?"#define USE_RETROREFLECTION":"",i.iridescence?"#define USE_IRIDESCENCE":"",i.iridescenceMap?"#define USE_IRIDESCENCEMAP":"",i.iridescenceThicknessMap?"#define USE_IRIDESCENCE_THICKNESSMAP":"",i.specularMap?"#define USE_SPECULARMAP":"",i.specularColorMap?"#define USE_SPECULAR_COLORMAP":"",i.specularIntensityMap?"#define USE_SPECULAR_INTENSITYMAP":"",i.roughnessMap?"#define USE_ROUGHNESSMAP":"",i.metalnessMap?"#define USE_METALNESSMAP":"",i.alphaMap?"#define USE_ALPHAMAP":"",i.alphaTest?"#define USE_ALPHATEST":"",i.alphaHash?"#define USE_ALPHAHASH":"",i.sheen?"#define USE_SHEEN":"",i.sheenColorMap?"#define USE_SHEEN_COLORMAP":"",i.sheenRoughnessMap?"#define USE_SHEEN_ROUGHNESSMAP":"",i.transmission?"#define USE_TRANSMISSION":"",i.transmissionMap?"#define USE_TRANSMISSIONMAP":"",i.thicknessMap?"#define USE_THICKNESSMAP":"",i.vertexTangents&&i.flatShading===!1?"#define USE_TANGENT":"",i.vertexColors||i.instancingColor?"#define USE_COLOR":"",i.vertexAlphas||i.batchingColor?"#define USE_COLOR_ALPHA":"",i.vertexUv1s?"#define USE_UV1":"",i.vertexUv2s?"#define USE_UV2":"",i.vertexUv3s?"#define USE_UV3":"",i.pointsUvs?"#define USE_POINTS_UV":"",i.gradientMap?"#define USE_GRADIENTMAP":"",i.flatShading?"#define FLAT_SHADED":"",i.doubleSided?"#define DOUBLE_SIDED":"",i.flipSided?"#define FLIP_SIDED":"",i.shadowMapEnabled?"#define USE_SHADOWMAP":"",i.shadowMapEnabled?"#define "+l:"",i.premultipliedAlpha?"#define PREMULTIPLIED_ALPHA":"",i.numLightProbes>0?"#define USE_LIGHT_PROBES":"",i.numLightProbeGrids>0?"#define USE_LIGHT_PROBES_GRID":"",i.decodeVideoTexture?"#define DECODE_VIDEO_TEXTURE":"",i.decodeVideoTextureEmissive?"#define DECODE_VIDEO_TEXTURE_EMISSIVE":"",i.logarithmicDepthBuffer?"#define USE_LOGARITHMIC_DEPTH_BUFFER":"",i.reversedDepthBuffer?"#define USE_REVERSED_DEPTH_BUFFER":"","uniform mat4 viewMatrix;","uniform vec3 cameraPosition;","uniform bool isOrthographic;",i.toneMapping!==gi?"#define TONE_MAPPING":"",i.toneMapping!==gi?rt.tonemapping_pars_fragment:"",i.toneMapping!==gi?Cm("toneMapping",i.toneMapping):"",i.dithering?"#define DITHERING":"",i.opaque?"#define OPAQUE":"",rt.colorspace_pars_fragment,bm("linearToOutputTexel",i.outputColorSpace),Rm(),i.useDepthPacking?"#define DEPTH_PACKING "+i.depthPacking:"",`
`].filter(oa).join(`
`)),s=oo(s),s=Pl(s,i),s=Dl(s,i),o=oo(o),o=Pl(o,i),o=Dl(o,i),s=Ll(s),o=Ll(o),i.isRawShaderMaterial!==!0&&(T=`#version 300 es
`,A=[f,"#define attribute in","#define varying out","#define texture2D texture"].join(`
`)+`
`+A,d=["#define varying in",i.glslVersion===Bo?"":"layout(location = 0) out highp vec4 pc_fragColor;",i.glslVersion===Bo?"":"#define gl_FragColor pc_fragColor","#define gl_FragDepthEXT gl_FragDepth","#define texture2D texture","#define textureCube texture","#define texture2DProj textureProj","#define texture2DLodEXT textureLod","#define texture2DProjLodEXT textureProjLod","#define textureCubeLodEXT textureLod","#define texture2DGradEXT textureGrad","#define texture2DProjGradEXT textureProjGrad","#define textureCubeGradEXT textureGrad"].join(`
`)+`
`+d);let w=T+A+s,x=T+d+o,E=wl(a,a.VERTEX_SHADER,w),b=wl(a,a.FRAGMENT_SHADER,x);a.attachShader(M,E),a.attachShader(M,b),i.index0AttributeName!==void 0?a.bindAttribLocation(M,0,i.index0AttributeName):i.hasPositionAttribute===!0&&a.bindAttribLocation(M,0,"position"),a.linkProgram(M);function C(L){if(e.debug.checkShaderErrors){let I=a.getProgramInfoLog(M)||"",Q=a.getShaderInfoLog(E)||"",D=a.getShaderInfoLog(b)||"",O=I.trim(),Z=Q.trim(),k=D.trim(),de=!0,X=!0;if(a.getProgramParameter(M,a.LINK_STATUS)===!1)if(de=!1,typeof e.debug.onShaderError=="function")e.debug.onShaderError(a,M,E,b);else{let q=Rl(a,E,"vertex"),re=Rl(a,b,"fragment");Xe("WebGLProgram: Shader Error "+a.getError()+" - VALIDATE_STATUS "+a.getProgramParameter(M,a.VALIDATE_STATUS)+`

Material Name: `+L.name+`
Material Type: `+L.type+`

Program Info Log: `+O+`
`+q+`
`+re)}else O!==""?Qe("WebGLProgram: Program Info Log:",O):(Z===""||k==="")&&(X=!1);X&&(L.diagnostics={runnable:de,programLog:O,vertexShader:{log:Z,prefix:A},fragmentShader:{log:k,prefix:d}})}a.deleteShader(E),a.deleteShader(b),m=new mn(a,M),S=Lm(a,M)}let m;this.getUniforms=function(){return m===void 0&&C(this),m};let S;this.getAttributes=function(){return S===void 0&&C(this),S};let z=i.rendererExtensionParallelShaderCompile===!1;return this.isReady=function(){return z===!1&&(z=a.getProgramParameter(M,Sm)),z},this.destroy=function(){r.releaseStatesOfProgram(this),a.deleteProgram(M),this.program=void 0},this.type=i.shaderType,this.name=i.shaderName,this.id=ym++,this.cacheKey=t,this.usedTimes=1,this.program=M,this.vertexShader=E,this.fragmentShader=b,this}var Ym=0,qm=class{constructor(){this.shaderCache=new Map,this.materialCache=new Map}update(e,t,i){let r=this._getShaderCacheForMaterial(e);return r.has(t)===!1&&(r.add(t),t.usedTimes++),r.has(i)===!1&&(r.add(i),i.usedTimes++),this}remove(e){let t=this.materialCache.get(e);for(let i of t)i.usedTimes--,i.usedTimes===0&&this.shaderCache.delete(i.code);return this.materialCache.delete(e),this}getVertexShaderStage(e){return this._getShaderStage(e.vertexShader)}getFragmentShaderStage(e){return this._getShaderStage(e.fragmentShader)}dispose(){this.shaderCache.clear(),this.materialCache.clear()}_getShaderCacheForMaterial(e){let t=this.materialCache,i=t.get(e);return i===void 0&&(i=new Set,t.set(e,i)),i}_getShaderStage(e){let t=this.shaderCache,i=t.get(e);return i===void 0&&(i=new Jm(e),t.set(e,i)),i}},Jm=class{constructor(e){this.id=Ym++,this.code=e,this.usedTimes=0}};function Zm(e){return e===ur||e===gn||e===vn}function Km(e,t,i,r,a,n){let s=new uh,o=new qm,l=new Set,h=[],u=new Map,p=r.logarithmicDepthBuffer,c=r.precision,f={MeshDepthMaterial:"depth",MeshDistanceMaterial:"distance",MeshNormalMaterial:"normal",MeshBasicMaterial:"basic",MeshLambertMaterial:"lambert",MeshPhongMaterial:"phong",MeshToonMaterial:"toon",MeshStandardMaterial:"physical",MeshPhysicalMaterial:"physical",MeshMatcapMaterial:"matcap",LineBasicMaterial:"basic",LineDashedMaterial:"dashed",PointsMaterial:"points",ShadowMaterial:"shadow",SpriteMaterial:"sprite"};function _(m){return l.add(m),m===0?"uv":`uv${m}`}function M(m,S,z,L,I,Q){let D=L.fog,O=I.geometry,Z=m.isMeshStandardMaterial||m.isMeshLambertMaterial||m.isMeshPhongMaterial?L.environment:null,k=m.isMeshStandardMaterial||m.isMeshLambertMaterial&&!m.envMap||m.isMeshPhongMaterial&&!m.envMap,de=t.get(m.envMap||Z,k),X=de&&de.mapping===Tn?de.image.height:null,q=f[m.type];m.precision!==null&&(c=r.getMaxPrecision(m.precision),c!==m.precision&&Qe("WebGLProgram.getParameters:",m.precision,"not supported, using",c,"instead."));let re=O.morphAttributes.position||O.morphAttributes.normal||O.morphAttributes.color,ke=re!==void 0?re.length:0,Ne=0;O.morphAttributes.position!==void 0&&(Ne=1),O.morphAttributes.normal!==void 0&&(Ne=2),O.morphAttributes.color!==void 0&&(Ne=3);let mt,Ye,j,ae;if(q){let Ct=Ei[q];mt=Ct.vertexShader,Ye=Ct.fragmentShader}else{mt=m.vertexShader,Ye=m.fragmentShader;let Ct=o.getVertexShaderStage(m),ct=o.getFragmentShaderStage(m);o.update(m,Ct,ct),j=Ct.id,ae=ct.id}let J=e.getRenderTarget(),Te=e.state.buffers.depth.getReversed(),Fe=I.isInstancedMesh===!0,ge=I.isBatchedMesh===!0,$e=!!m.map,ie=!!m.matcap,$=!!de,ce=!!m.aoMap,Me=!!m.lightMap,be=!!m.bumpMap&&m.wireframe===!1,De=!!m.normalMap,Ge=!!m.displacementMap,Oe=!!m.emissiveMap,je=!!m.metalnessMap,P=!!m.roughnessMap,ft=m.anisotropy>0,tt=m.clearcoat>0,it=m.dispersion>0,y=m.retroreflectivity>0,g=m.iridescence>0,N=m.sheen>0,W=m.transmission>0,te=ft&&!!m.anisotropyMap,K=tt&&!!m.clearcoatMap,Ae=tt&&!!m.clearcoatNormalMap,B=tt&&!!m.clearcoatRoughnessMap,pe=g&&!!m.iridescenceMap,me=g&&!!m.iridescenceThicknessMap,Ue=N&&!!m.sheenColorMap,he=N&&!!m.sheenRoughnessMap,we=!!m.specularMap,ze=!!m.specularColorMap,He=!!m.specularIntensityMap,at=W&&!!m.transmissionMap,U=W&&!!m.thicknessMap,ee=!!m.gradientMap,oe=!!m.alphaMap,Pe=m.alphaTest>0,Be=!!m.alphaHash,se=!!m.extensions,ye=gi;m.toneMapped&&(J===null||J.isXRRenderTarget===!0)&&(ye=e.toneMapping);let We={shaderID:q,shaderType:m.type,shaderName:m.name,vertexShader:mt,fragmentShader:Ye,defines:m.defines,customVertexShaderID:j,customFragmentShaderID:ae,isRawShaderMaterial:m.isRawShaderMaterial===!0,glslVersion:m.glslVersion,precision:c,batching:ge,batchingColor:ge&&I._colorsTexture!==null,instancing:Fe,instancingColor:Fe&&I.instanceColor!==null,instancingMorph:Fe&&I.morphTexture!==null,outputColorSpace:J===null?e.outputColorSpace:J.isXRRenderTarget===!0?J.texture.colorSpace:dt.workingColorSpace,alphaToCoverage:!!m.alphaToCoverage,map:$e,matcap:ie,envMap:$,envMapMode:$&&de.mapping,envMapCubeUVHeight:X,aoMap:ce,lightMap:Me,bumpMap:be,normalMap:De,displacementMap:Ge,emissiveMap:Oe,normalMapObjectSpace:De&&m.normalMapType===yc,normalMapTangentSpace:De&&m.normalMapType===$s,packedNormalMap:De&&m.normalMapType===$s&&Zm(m.normalMap.format),metalnessMap:je,roughnessMap:P,anisotropy:ft,anisotropyMap:te,clearcoat:tt,clearcoatMap:K,clearcoatNormalMap:Ae,clearcoatRoughnessMap:B,dispersion:it,retroreflection:y,iridescence:g,iridescenceMap:pe,iridescenceThicknessMap:me,sheen:N,sheenColorMap:Ue,sheenRoughnessMap:he,specularMap:we,specularColorMap:ze,specularIntensityMap:He,transmission:W,transmissionMap:at,thicknessMap:U,gradientMap:ee,opaque:m.transparent===!1&&m.blending===ca&&m.alphaToCoverage===!1,alphaMap:oe,alphaTest:Pe,alphaHash:Be,combine:m.combine,mapUv:$e&&_(m.map.channel),aoMapUv:ce&&_(m.aoMap.channel),lightMapUv:Me&&_(m.lightMap.channel),bumpMapUv:be&&_(m.bumpMap.channel),normalMapUv:De&&_(m.normalMap.channel),displacementMapUv:Ge&&_(m.displacementMap.channel),emissiveMapUv:Oe&&_(m.emissiveMap.channel),metalnessMapUv:je&&_(m.metalnessMap.channel),roughnessMapUv:P&&_(m.roughnessMap.channel),anisotropyMapUv:te&&_(m.anisotropyMap.channel),clearcoatMapUv:K&&_(m.clearcoatMap.channel),clearcoatNormalMapUv:Ae&&_(m.clearcoatNormalMap.channel),clearcoatRoughnessMapUv:B&&_(m.clearcoatRoughnessMap.channel),iridescenceMapUv:pe&&_(m.iridescenceMap.channel),iridescenceThicknessMapUv:me&&_(m.iridescenceThicknessMap.channel),sheenColorMapUv:Ue&&_(m.sheenColorMap.channel),sheenRoughnessMapUv:he&&_(m.sheenRoughnessMap.channel),specularMapUv:we&&_(m.specularMap.channel),specularColorMapUv:ze&&_(m.specularColorMap.channel),specularIntensityMapUv:He&&_(m.specularIntensityMap.channel),transmissionMapUv:at&&_(m.transmissionMap.channel),thicknessMapUv:U&&_(m.thicknessMap.channel),alphaMapUv:oe&&_(m.alphaMap.channel),vertexTangents:!!O.attributes.tangent&&(De||ft),vertexNormals:!!O.attributes.normal,vertexColors:m.vertexColors,vertexAlphas:m.vertexColors===!0&&!!O.attributes.color&&O.attributes.color.itemSize===4,pointsUvs:I.isPoints===!0&&!!O.attributes.uv&&($e||oe),fog:!!D,useFog:m.fog===!0,fogExp2:!!D&&D.isFogExp2,flatShading:m.wireframe===!1&&(m.flatShading===!0||O.attributes.normal===void 0&&De===!1&&(m.isMeshLambertMaterial||m.isMeshPhongMaterial||m.isMeshStandardMaterial||m.isMeshPhysicalMaterial)),sizeAttenuation:m.sizeAttenuation===!0,logarithmicDepthBuffer:p,reversedDepthBuffer:Te,skinning:I.isSkinnedMesh===!0,hasPositionAttribute:O.attributes.position!==void 0,morphTargets:O.morphAttributes.position!==void 0,morphNormals:O.morphAttributes.normal!==void 0,morphColors:O.morphAttributes.color!==void 0,morphTargetsCount:ke,morphTextureStride:Ne,numSunLights:S.sun.length,numDirLights:S.directional.length,numPointLights:S.point.length,numSpotLights:S.spot.length,numSpotLightMaps:S.spotLightMap.length,numRectAreaLights:S.rectArea.length,numHemiLights:S.hemi.length,numSunLightShadows:S.sunShadowMap.length,numDirLightShadows:S.directionalShadowMap.length,numPointLightShadows:S.pointShadowMap.length,numSpotLightShadows:S.spotShadowMap.length,numSpotLightShadowsWithMaps:S.numSpotLightShadowsWithMaps,numLightProbes:S.numLightProbes,numLightProbeGrids:Q.length,numClippingPlanes:n.numPlanes,numClipIntersection:n.numIntersection,dithering:m.dithering,shadowMapEnabled:e.shadowMap.enabled&&z.length>0,shadowMapType:e.shadowMap.type,toneMapping:ye,decodeVideoTexture:$e&&m.map.isVideoTexture===!0&&dt.getTransfer(m.map.colorSpace)===_t,decodeVideoTextureEmissive:Oe&&m.emissiveMap.isVideoTexture===!0&&dt.getTransfer(m.emissiveMap.colorSpace)===_t,premultipliedAlpha:m.premultipliedAlpha,doubleSided:m.side===zi,flipSided:m.side===Xt,useDepthPacking:m.depthPacking>=0,depthPacking:m.depthPacking||0,index0AttributeName:m.index0AttributeName,extensionClipCullDistance:se&&m.extensions.clipCullDistance===!0&&i.has("WEBGL_clip_cull_distance"),extensionMultiDraw:(se&&m.extensions.multiDraw===!0||ge)&&i.has("WEBGL_multi_draw"),rendererExtensionParallelShaderCompile:i.has("KHR_parallel_shader_compile"),customProgramCacheKey:m.customProgramCacheKey()};return We.vertexUv1s=l.has(1),We.vertexUv2s=l.has(2),We.vertexUv3s=l.has(3),l.clear(),We}function A(m){let S=[];if(m.shaderID?S.push(m.shaderID):(S.push(m.customVertexShaderID),S.push(m.customFragmentShaderID)),m.defines!==void 0)for(let z in m.defines)S.push(z),S.push(m.defines[z]);return m.isRawShaderMaterial===!1&&(d(S,m),T(S,m),S.push(e.outputColorSpace)),S.push(m.customProgramCacheKey),S.join()}function d(m,S){m.push(S.precision),m.push(S.outputColorSpace),m.push(S.envMapMode),m.push(S.envMapCubeUVHeight),m.push(S.mapUv),m.push(S.alphaMapUv),m.push(S.lightMapUv),m.push(S.aoMapUv),m.push(S.bumpMapUv),m.push(S.normalMapUv),m.push(S.displacementMapUv),m.push(S.emissiveMapUv),m.push(S.metalnessMapUv),m.push(S.roughnessMapUv),m.push(S.anisotropyMapUv),m.push(S.clearcoatMapUv),m.push(S.clearcoatNormalMapUv),m.push(S.clearcoatRoughnessMapUv),m.push(S.iridescenceMapUv),m.push(S.iridescenceThicknessMapUv),m.push(S.sheenColorMapUv),m.push(S.sheenRoughnessMapUv),m.push(S.specularMapUv),m.push(S.specularColorMapUv),m.push(S.specularIntensityMapUv),m.push(S.transmissionMapUv),m.push(S.thicknessMapUv),m.push(S.combine),m.push(S.fogExp2),m.push(S.sizeAttenuation),m.push(S.morphTargetsCount),m.push(S.morphAttributeCount),m.push(S.numSunLights),m.push(S.numDirLights),m.push(S.numPointLights),m.push(S.numSpotLights),m.push(S.numSpotLightMaps),m.push(S.numHemiLights),m.push(S.numRectAreaLights),m.push(S.numSunLightShadows),m.push(S.numDirLightShadows),m.push(S.numPointLightShadows),m.push(S.numSpotLightShadows),m.push(S.numSpotLightShadowsWithMaps),m.push(S.numLightProbes),m.push(S.shadowMapType),m.push(S.toneMapping),m.push(S.numClippingPlanes),m.push(S.numClipIntersection),m.push(S.depthPacking)}function T(m,S){s.disableAll(),S.instancing&&s.enable(0),S.instancingColor&&s.enable(1),S.instancingMorph&&s.enable(2),S.matcap&&s.enable(3),S.envMap&&s.enable(4),S.normalMapObjectSpace&&s.enable(5),S.normalMapTangentSpace&&s.enable(6),S.clearcoat&&s.enable(7),S.iridescence&&s.enable(8),S.alphaTest&&s.enable(9),S.vertexColors&&s.enable(10),S.vertexAlphas&&s.enable(11),S.vertexUv1s&&s.enable(12),S.vertexUv2s&&s.enable(13),S.vertexUv3s&&s.enable(14),S.vertexTangents&&s.enable(15),S.anisotropy&&s.enable(16),S.alphaHash&&s.enable(17),S.batching&&s.enable(18),S.dispersion&&s.enable(19),S.retroreflection&&s.enable(24),S.batchingColor&&s.enable(20),S.gradientMap&&s.enable(21),S.packedNormalMap&&s.enable(22),S.vertexNormals&&s.enable(23),m.push(s.mask),s.disableAll(),S.fog&&s.enable(0),S.useFog&&s.enable(1),S.flatShading&&s.enable(2),S.logarithmicDepthBuffer&&s.enable(3),S.reversedDepthBuffer&&s.enable(4),S.skinning&&s.enable(5),S.morphTargets&&s.enable(6),S.morphNormals&&s.enable(7),S.morphColors&&s.enable(8),S.premultipliedAlpha&&s.enable(9),S.shadowMapEnabled&&s.enable(10),S.doubleSided&&s.enable(11),S.flipSided&&s.enable(12),S.useDepthPacking&&s.enable(13),S.dithering&&s.enable(14),S.transmission&&s.enable(15),S.sheen&&s.enable(16),S.opaque&&s.enable(17),S.pointsUvs&&s.enable(18),S.decodeVideoTexture&&s.enable(19),S.decodeVideoTextureEmissive&&s.enable(20),S.alphaToCoverage&&s.enable(21),S.numLightProbeGrids>0&&s.enable(22),S.hasPositionAttribute&&s.enable(23),m.push(s.mask)}function w(m){let S=f[m.type],z;if(S){let L=Ei[S];z=Qu.clone(L.uniforms)}else z=m.uniforms;return z}function x(m,S){let z=u.get(S);return z!==void 0?++z.usedTimes:(z=new jm(e,S,m,a),h.push(z),u.set(S,z)),z}function E(m){if(--m.usedTimes===0){let S=h.indexOf(m);h[S]=h[h.length-1],h.pop(),u.delete(m.cacheKey),m.destroy()}}function b(m){o.remove(m)}function C(){o.dispose()}return{getParameters:M,getProgramCacheKey:A,getUniforms:w,acquireProgram:x,releaseProgram:E,releaseShaderCache:b,programs:h,dispose:C}}function $m(){let e=new WeakMap;function t(s){return e.has(s)}function i(s){let o=e.get(s);return o===void 0&&(o={},e.set(s,o)),o}function r(s){e.delete(s)}function a(s,o,l){e.get(s)[o]=l}function n(){e=new WeakMap}return{has:t,get:i,remove:r,update:a,dispose:n}}function eg(e,t){return e.groupOrder!==t.groupOrder?e.groupOrder-t.groupOrder:e.renderOrder!==t.renderOrder?e.renderOrder-t.renderOrder:e.material.id!==t.material.id?e.material.id-t.material.id:e.materialVariant!==t.materialVariant?e.materialVariant-t.materialVariant:e.z!==t.z?e.z-t.z:e.id-t.id}function Nl(e,t){return e.groupOrder!==t.groupOrder?e.groupOrder-t.groupOrder:e.renderOrder!==t.renderOrder?e.renderOrder-t.renderOrder:e.z!==t.z?t.z-e.z:e.id-t.id}function Ul(){let e=[],t=0,i=[],r=[],a=[];function n(){t=0,i.length=0,r.length=0,a.length=0}function s(c){let f=0;return c.isInstancedMesh&&(f+=2),c.isSkinnedMesh&&(f+=1),f}function o(c,f,_,M,A,d){let T=e[t];return T===void 0?(T={id:c.id,object:c,geometry:f,material:_,materialVariant:s(c),groupOrder:M,renderOrder:c.renderOrder,z:A,group:d},e[t]=T):(T.id=c.id,T.object=c,T.geometry=f,T.material=_,T.materialVariant=s(c),T.groupOrder=M,T.renderOrder=c.renderOrder,T.z=A,T.group=d),t++,T}function l(c,f,_,M,A,d,T){T.reversedDepth===!0&&(A=-A);let w=o(c,f,_,M,A,d);_.transmission>0?r.push(w):_.transparent===!0?a.push(w):i.push(w)}function h(c,f,_,M,A,d){let T=o(c,f,_,M,A,d);_.transmission>0?r.unshift(T):_.transparent===!0?a.unshift(T):i.unshift(T)}function u(c,f){i.length>1&&i.sort(c||eg),r.length>1&&r.sort(f||Nl),a.length>1&&a.sort(f||Nl)}function p(){for(let c=t,f=e.length;c<f;c++){let _=e[c];if(_.id===null)break;_.id=null,_.object=null,_.geometry=null,_.material=null,_.group=null}}return{opaque:i,transmissive:r,transparent:a,init:n,push:l,unshift:h,finish:p,sort:u}}function tg(){let e=new WeakMap;function t(r,a){let n=e.get(r),s;return n===void 0?(s=new Ul,e.set(r,[s])):a>=n.length?(s=new Ul,n.push(s)):s=n[a],s}function i(){e=new WeakMap}return{get:t,dispose:i}}function ig(){let e={};return{get:function(t){if(e[t.id]!==void 0)return e[t.id];let i;switch(t.type){case"SunLight":case"DirectionalLight":i={direction:new F,color:new Ke};break;case"SpotLight":i={position:new F,direction:new F,color:new Ke,distance:0,coneCos:0,penumbraCos:0,decay:0};break;case"PointLight":i={position:new F,color:new Ke,distance:0,decay:0};break;case"HemisphereLight":i={direction:new F,skyColor:new Ke,groundColor:new Ke};break;case"RectAreaLight":i={color:new Ke,position:new F,halfWidth:new F,halfHeight:new F};break}return e[t.id]=i,i}}}function rg(){let e={};return{get:function(t){if(e[t.id]!==void 0)return e[t.id];let i;switch(t.type){case"SunLight":case"DirectionalLight":i={shadowIntensity:1,shadowBias:0,shadowNormalBias:0,shadowRadius:1,shadowMapSize:new _e};break;case"SpotLight":i={shadowIntensity:1,shadowBias:0,shadowNormalBias:0,shadowRadius:1,shadowMapSize:new _e};break;case"PointLight":i={shadowIntensity:1,shadowBias:0,shadowNormalBias:0,shadowRadius:1,shadowMapSize:new _e,shadowCameraNear:1,shadowCameraFar:1e3};break}return e[t.id]=i,i}}}var ag=0;function ng(e,t){return(t.castShadow?2:0)-(e.castShadow?2:0)+(t.map?1:0)-(e.map?1:0)}function sg(e){let t=new ig,i=rg(),r={version:0,hash:{sunLength:-1,directionalLength:-1,pointLength:-1,spotLength:-1,rectAreaLength:-1,hemiLength:-1,numSunShadows:-1,numDirectionalShadows:-1,numPointShadows:-1,numSpotShadows:-1,numSpotMaps:-1,numLightProbes:-1},ambient:[0,0,0],probe:[],sun:[],sunShadow:[],sunShadowMap:[],sunShadowMatrix:[],sunShadowCascade:[],directional:[],directionalShadow:[],directionalShadowMap:[],directionalShadowMatrix:[],spot:[],spotLightMap:[],spotShadow:[],spotShadowMap:[],spotLightMatrix:[],rectArea:[],rectAreaLTC1:null,rectAreaLTC2:null,point:[],pointShadow:[],pointShadowMap:[],pointShadowMatrix:[],hemi:[],numSpotLightShadowsWithMaps:0,numLightProbes:0};for(let h=0;h<9;h++)r.probe.push(new F);let a=new F,n=new xt,s=new xt;function o(h){let u=0,p=0,c=0;for(let I=0;I<9;I++)r.probe[I].set(0,0,0);let f=0,_=0,M=0,A=0,d=0,T=0,w=0,x=0,E=0,b=0,C=0,m=0,S=0,z=0;h.sort(ng);for(let I=0,Q=h.length;I<Q;I++){let D=h[I],O=D.color,Z=D.intensity,k=D.distance,de=null;if(D.shadow&&D.shadow.map&&(D.shadow.map.texture.format===ur?de=D.shadow.map.texture:de=D.shadow.map.depthTexture||D.shadow.map.texture),D.isAmbientLight)u+=O.r*Z,p+=O.g*Z,c+=O.b*Z;else if(D.isLightProbe){for(let X=0;X<9;X++)r.probe[X].addScaledVector(D.sh.coefficients[X],Z);z++}else if(D.isSunLight){let X=t.get(D);if(X.color.copy(D.color).multiplyScalar(D.intensity),D.castShadow){let q=D.shadow,re=i.get(D);re.shadowIntensity=q.intensity,re.shadowBias=q.bias,re.shadowNormalBias=q.normalBias,re.shadowRadius=q.radius,re.shadowMapSize.copy(q.mapSize).multiply(q.getFrameExtents()),r.sunShadow[_]=re,r.sunShadowMap[_]=de;let ke=q.getViewportCount();for(let Ne=0;Ne<ke;Ne++)r.sunShadowMatrix[M+Ne]=q.getMatrix(Ne),r.sunShadowCascade[M+Ne]=q._cascadeData[Ne];M+=ke,_++}r.sun[f]=X,f++}else if(D.isDirectionalLight){let X=t.get(D);if(X.color.copy(D.color).multiplyScalar(D.intensity),D.castShadow){let q=D.shadow,re=i.get(D);re.shadowIntensity=q.intensity,re.shadowBias=q.bias,re.shadowNormalBias=q.normalBias,re.shadowRadius=q.radius,re.shadowMapSize=q.mapSize,r.directionalShadow[A]=re,r.directionalShadowMap[A]=de,r.directionalShadowMatrix[A]=D.shadow.matrix,E++}r.directional[A]=X,A++}else if(D.isSpotLight){let X=t.get(D);X.position.setFromMatrixPosition(D.matrixWorld),X.color.copy(O).multiplyScalar(Z),X.distance=k,X.coneCos=Math.cos(D.angle),X.penumbraCos=Math.cos(D.angle*(1-D.penumbra)),X.decay=D.decay,r.spot[T]=X;let q=D.shadow;if(D.map&&(r.spotLightMap[m]=D.map,m++,q.updateMatrices(D),D.castShadow&&S++),r.spotLightMatrix[T]=q.matrix,D.castShadow){let re=i.get(D);re.shadowIntensity=q.intensity,re.shadowBias=q.bias,re.shadowNormalBias=q.normalBias,re.shadowRadius=q.radius,re.shadowMapSize=q.mapSize,r.spotShadow[T]=re,r.spotShadowMap[T]=de,C++}T++}else if(D.isRectAreaLight){let X=t.get(D);X.color.copy(O).multiplyScalar(Z),X.halfWidth.set(D.width*.5,0,0),X.halfHeight.set(0,D.height*.5,0),r.rectArea[w]=X,w++}else if(D.isPointLight){let X=t.get(D);if(X.color.copy(D.color).multiplyScalar(D.intensity),X.distance=D.distance,X.decay=D.decay,D.castShadow){let q=D.shadow,re=i.get(D);re.shadowIntensity=q.intensity,re.shadowBias=q.bias,re.shadowNormalBias=q.normalBias,re.shadowRadius=q.radius,re.shadowMapSize=q.mapSize,re.shadowCameraNear=q.camera.near,re.shadowCameraFar=q.camera.far,r.pointShadow[d]=re,r.pointShadowMap[d]=de,r.pointShadowMatrix[d]=D.shadow.matrix,b++}r.point[d]=X,d++}else if(D.isHemisphereLight){let X=t.get(D);X.skyColor.copy(D.color).multiplyScalar(Z),X.groundColor.copy(D.groundColor).multiplyScalar(Z),r.hemi[x]=X,x++}}w>0&&(e.has("OES_texture_float_linear")===!0?(r.rectAreaLTC1=Re.LTC_FLOAT_1,r.rectAreaLTC2=Re.LTC_FLOAT_2):(r.rectAreaLTC1=Re.LTC_HALF_1,r.rectAreaLTC2=Re.LTC_HALF_2)),r.ambient[0]=u,r.ambient[1]=p,r.ambient[2]=c;let L=r.hash;(L.sunLength!==f||L.directionalLength!==A||L.pointLength!==d||L.spotLength!==T||L.rectAreaLength!==w||L.hemiLength!==x||L.numSunShadows!==_||L.numDirectionalShadows!==E||L.numPointShadows!==b||L.numSpotShadows!==C||L.numSpotMaps!==m||L.numLightProbes!==z)&&(r.sun.length=f,r.directional.length=A,r.spot.length=T,r.rectArea.length=w,r.point.length=d,r.hemi.length=x,r.sunShadow.length=_,r.sunShadowMap.length=_,r.sunShadowMatrix.length=M,r.sunShadowCascade.length=M,r.directionalShadow.length=E,r.directionalShadowMap.length=E,r.directionalShadowMatrix.length=E,r.pointShadow.length=b,r.pointShadowMap.length=b,r.pointShadowMatrix.length=b,r.spotShadow.length=C,r.spotShadowMap.length=C,r.spotLightMatrix.length=C+m-S,r.spotLightMap.length=m,r.numSpotLightShadowsWithMaps=S,r.numLightProbes=z,L.sunLength=f,L.directionalLength=A,L.pointLength=d,L.spotLength=T,L.rectAreaLength=w,L.hemiLength=x,L.numSunShadows=_,L.numDirectionalShadows=E,L.numPointShadows=b,L.numSpotShadows=C,L.numSpotMaps=m,L.numLightProbes=z,r.version=ag++)}function l(h,u){let p=0,c=0,f=0,_=0,M=0,A=0,d=u.matrixWorldInverse;for(let T=0,w=h.length;T<w;T++){let x=h[T];if(x.isSunLight){let E=r.sun[p];E.direction.setFromMatrixPosition(x.matrixWorld),E.direction.transformDirection(d),p++}else if(x.isDirectionalLight){let E=r.directional[c];E.direction.setFromMatrixPosition(x.matrixWorld),a.setFromMatrixPosition(x.target.matrixWorld),E.direction.sub(a),E.direction.transformDirection(d),c++}else if(x.isSpotLight){let E=r.spot[_];E.position.setFromMatrixPosition(x.matrixWorld),E.position.applyMatrix4(d),E.direction.setFromMatrixPosition(x.matrixWorld),a.setFromMatrixPosition(x.target.matrixWorld),E.direction.sub(a),E.direction.transformDirection(d),_++}else if(x.isRectAreaLight){let E=r.rectArea[M];E.position.setFromMatrixPosition(x.matrixWorld),E.position.applyMatrix4(d),s.identity(),n.copy(x.matrixWorld),n.premultiply(d),s.extractRotation(n),E.halfWidth.set(x.width*.5,0,0),E.halfHeight.set(0,x.height*.5,0),E.halfWidth.applyMatrix4(s),E.halfHeight.applyMatrix4(s),M++}else if(x.isPointLight){let E=r.point[f];E.position.setFromMatrixPosition(x.matrixWorld),E.position.applyMatrix4(d),f++}else if(x.isHemisphereLight){let E=r.hemi[A];E.direction.setFromMatrixPosition(x.matrixWorld),E.direction.transformDirection(d),A++}}}return{setup:o,setupView:l,state:r}}function Bl(e){let t=new sg(e),i=[],r=[],a=[];function n(c){p.camera=c,i.length=0,r.length=0,a.length=0}function s(c){i.push(c)}function o(c){r.push(c)}function l(c){a.push(c)}function h(){t.setup(i)}function u(c){t.setupView(i,c)}let p={lightsArray:i,shadowsArray:r,lightProbeGridArray:a,camera:null,lights:t,transmissionRenderTarget:{},textureUnits:0};return{init:n,state:p,setupLights:h,setupLightsView:u,pushLight:s,pushShadow:o,pushLightProbeGrid:l}}function og(e){let t=new WeakMap;function i(a,n=0){let s=t.get(a),o;return s===void 0?(o=new Bl(e),t.set(a,[o])):n>=s.length?(o=new Bl(e),s.push(o)):o=s[n],o}function r(){t=new WeakMap}return{get:i,dispose:r}}var lg=`void main() {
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
}`,cg=[new F(1,0,0),new F(-1,0,0),new F(0,1,0),new F(0,-1,0),new F(0,0,1),new F(0,0,-1)],ug=[new F(0,-1,0),new F(0,-1,0),new F(0,0,1),new F(0,0,-1),new F(0,-1,0),new F(0,-1,0)],Fl=new xt,ia=new F,ds=new F;function dg(e,t,i){let r=new xo,a=new _e,n=new _e,s=new Dt,o=new Ju,l=new Zu,h={},u=i.maxTextureSize,p={[hr]:Xt,[Xt]:hr,[zi]:zi},c=new Pi({defines:{VSM_SAMPLES:8},uniforms:{shadow_pass:{value:null},resolution:{value:new _e},radius:{value:4}},vertexShader:lg,fragmentShader:hg}),f=c.clone();f.defines.HORIZONTAL_PASS=1;let _=new Jt;_.setAttribute("position",new wi(new Float32Array([-1,-1,.5,3,-1,.5,-1,3,.5]),3));let M=new It(_,c),A=this;this.enabled=!1,this.autoUpdate=!0,this.needsUpdate=!1,this.type=ha;let d=this.type;this.render=function(b,C,m){if(A.enabled===!1||A.autoUpdate===!1&&A.needsUpdate===!1||b.length===0)return;this.type===ec&&(Qe("WebGLShadowMap: PCFSoftShadowMap has been removed. Using PCFShadowMap instead."),this.type=ha);let S=e.getRenderTarget(),z=e.getActiveCubeFace(),L=e.getActiveMipmapLevel(),I=e.state;I.setBlending(Gi),I.buffers.depth.getReversed()===!0?I.buffers.color.setClear(0,0,0,0):I.buffers.color.setClear(1,1,1,1),I.buffers.depth.setTest(!0),I.setScissorTest(!1);let Q=d!==this.type;Q&&C.traverse(function(D){D.material&&(Array.isArray(D.material)?D.material.forEach(O=>O.needsUpdate=!0):D.material.needsUpdate=!0)});for(let D=0,O=b.length;D<O;D++){let Z=b[D],k=Z.shadow;if(k===void 0){Qe("WebGLShadowMap:",Z,"has no shadow.");continue}if(k.autoUpdate===!1&&k.needsUpdate===!1)continue;a.copy(k.mapSize);let de=k.getFrameExtents();a.multiply(de),n.copy(k.mapSize),(a.x>u||a.y>u)&&(a.x>u&&(n.x=Math.floor(u/de.x),a.x=n.x*de.x,k.mapSize.x=n.x),a.y>u&&(n.y=Math.floor(u/de.y),a.y=n.y*de.y,k.mapSize.y=n.y));let X=e.state.buffers.depth.getReversed();if(k.camera._reversedDepth=X,k.map===null||Q===!0){if(k.map!==null&&(k.map.depthTexture!==null&&(k.map.depthTexture.dispose(),k.map.depthTexture=null),k.map.dispose()),this.type===na){if(Z.isPointLight){Qe("WebGLShadowMap: VSM shadow maps are not supported for PointLights. Use PCF or BasicShadowMap instead.");continue}k.map=new vi(a.x,a.y,{format:ur,type:Ri,minFilter:Ht,magFilter:Ht,generateMipmaps:!1}),k.map.texture.name=Z.name+".shadowMap",k.map.depthTexture=new _a(a.x,a.y,Ai),k.map.depthTexture.name=Z.name+".shadowMapDepth",k.map.depthTexture.format=ki,k.map.depthTexture.compareFunction=null,k.map.depthTexture.minFilter=Ft,k.map.depthTexture.magFilter=Ft}else Z.isPointLight?(k.map=new Wh(a.x),k.map.depthTexture=new su(a.x,Ci)):(k.map=new vi(a.x,a.y),k.map.depthTexture=new _a(a.x,a.y,Ci)),k.map.depthTexture.name=Z.name+".shadowMap",k.map.depthTexture.format=ki,this.type===ha?(k.map.depthTexture.compareFunction=X?_o:vo,k.map.depthTexture.minFilter=Ht,k.map.depthTexture.magFilter=Ht):(k.map.depthTexture.compareFunction=null,k.map.depthTexture.minFilter=Ft,k.map.depthTexture.magFilter=Ft);k.camera.updateProjectionMatrix()}k.map.isWebGLCubeRenderTarget!==!0&&(k.map.width!==a.x||k.map.height!==a.y)&&k.map.setSize(a.x,a.y);let q=k.map.isWebGLCubeRenderTarget?6:k.getViewportCount();Z.isPointLight!==!0&&k.updateMatrices(Z,m);for(let re=0;re<q;re++){let ke=k.getCamera(re);if(Z.isPointLight){let Ne=k.camera,mt=k.matrix,Ye=Z.distance||Ne.far;Ye!==Ne.far&&(Ne.far=Ye,Ne.updateProjectionMatrix()),ia.setFromMatrixPosition(Z.matrixWorld),Ne.position.copy(ia),ds.copy(Ne.position),ds.add(cg[re]),Ne.up.copy(ug[re]),Ne.lookAt(ds),Ne.updateMatrixWorld(),mt.makeTranslation(-ia.x,-ia.y,-ia.z),Fl.multiplyMatrices(Ne.projectionMatrix,Ne.matrixWorldInverse),k._frustum.setFromProjectionMatrix(Fl,Ne.coordinateSystem,Ne.reversedDepth)}if(k.map.isWebGLCubeRenderTarget)e.setRenderTarget(k.map,re),e.clear();else{re===0&&(e.setRenderTarget(k.map),e.clear());let Ne=k.getViewport(re);s.set(n.x*Ne.x,n.y*Ne.y,n.x*Ne.z,n.y*Ne.w),I.viewport(s)}r=k.getFrustum(re),x(C,m,ke,Z,this.type)}k.isPointLightShadow!==!0&&this.type===na&&T(k,m),k.needsUpdate=!1}d=this.type,A.needsUpdate=!1,e.setRenderTarget(S,z,L)};function T(b,C){let m=t.update(M);c.defines.VSM_SAMPLES!==b.blurSamples&&(c.defines.VSM_SAMPLES=b.blurSamples,f.defines.VSM_SAMPLES=b.blurSamples,c.needsUpdate=!0,f.needsUpdate=!0),b.mapPass===null?b.mapPass=new vi(a.x,a.y,{format:ur,type:Ri}):(b.mapPass.width!==b.map.width||b.mapPass.height!==b.map.height)&&b.mapPass.setSize(b.map.width,b.map.height),c.uniforms.shadow_pass.value=b.map.depthTexture,c.uniforms.resolution.value.set(b.map.width,b.map.height),c.uniforms.radius.value=b.radius,e.setRenderTarget(b.mapPass),e.clear(),e.renderBufferDirect(C,null,m,c,M,null),f.uniforms.shadow_pass.value=b.mapPass.texture,f.uniforms.resolution.value.set(b.map.width,b.map.height),f.uniforms.radius.value=b.radius,e.setRenderTarget(b.map),e.clear(),e.renderBufferDirect(C,null,m,f,M,null)}function w(b,C,m,S){let z=null,L=m.isPointLight===!0?b.customDistanceMaterial:b.customDepthMaterial;if(L!==void 0)z=L;else if(z=m.isPointLight===!0?l:o,e.localClippingEnabled&&C.clipShadows===!0&&Array.isArray(C.clippingPlanes)&&C.clippingPlanes.length!==0||C.displacementMap&&C.displacementScale!==0||C.alphaMap&&C.alphaTest>0||C.map&&C.alphaTest>0||C.alphaToCoverage===!0){let I=z.uuid,Q=C.uuid,D=h[I];D===void 0&&(D={},h[I]=D);let O=D[Q];O===void 0&&(O=z.clone(),D[Q]=O,C.addEventListener("dispose",E)),z=O}if(z.visible=C.visible,z.wireframe=C.wireframe,S===na?z.side=C.shadowSide!==null?C.shadowSide:C.side:z.side=C.shadowSide!==null?C.shadowSide:p[C.side],z.alphaMap=C.alphaMap,z.alphaTest=C.alphaToCoverage===!0?.5:C.alphaTest,z.map=C.map,z.clipShadows=C.clipShadows,z.clippingPlanes=C.clippingPlanes,z.clipIntersection=C.clipIntersection,z.displacementMap=C.displacementMap,z.displacementScale=C.displacementScale,z.displacementBias=C.displacementBias,z.wireframeLinewidth=C.wireframeLinewidth,z.linewidth=C.linewidth,m.isPointLight===!0&&z.isMeshDistanceMaterial===!0){let I=e.properties.get(z);I.light=m}return z}function x(b,C,m,S,z){if(b.visible===!1)return;if(b.layers.test(C.layers)&&(b.isMesh||b.isLine||b.isPoints)&&(b.castShadow||b.receiveShadow&&z===na)&&(!b.frustumCulled||b.intersectsFrustum(r))){b.modelViewMatrix.multiplyMatrices(m.matrixWorldInverse,b.matrixWorld);let I=t.update(b),Q=b.material;if(Array.isArray(Q)){let D=I.groups;for(let O=0,Z=D.length;O<Z;O++){let k=D[O],de=Q[k.materialIndex];if(de&&de.visible){let X=w(b,de,S,z);b.onBeforeShadow(e,b,C,m,I,X,k),e.renderBufferDirect(m,null,I,X,b,k),b.onAfterShadow(e,b,C,m,I,X,k)}}}else if(Q.visible){let D=w(b,Q,S,z);b.onBeforeShadow(e,b,C,m,I,D,null),e.renderBufferDirect(m,null,I,D,b,null),b.onAfterShadow(e,b,C,m,I,D,null)}}let L=b.children;for(let I=0,Q=L.length;I<Q;I++)x(L[I],C,m,S,z)}function E(b){b.target.removeEventListener("dispose",E);for(let C in h){let m=h[C],S=b.target.uuid;S in m&&(m[S].dispose(),delete m[S])}}}function pg(e,t){function i(){let U=!1,ee=new Dt,oe=null,Pe=new Dt(0,0,0,0);return{setMask:function(Be){oe!==Be&&!U&&(e.colorMask(Be,Be,Be,Be),oe=Be)},setLocked:function(Be){U=Be},setClear:function(Be,se,ye,We,Ct){Ct===!0&&(Be*=We,se*=We,ye*=We),ee.set(Be,se,ye,We),Pe.equals(ee)===!1&&(e.clearColor(Be,se,ye,We),Pe.copy(ee))},reset:function(){U=!1,oe=null,Pe.set(-1,0,0,0)}}}function r(){let U=!1,ee=!1,oe=null,Pe=null,Be=null;return{setReversed:function(se){if(ee!==se){let ye=t.get("EXT_clip_control");se?ye.clipControlEXT(ye.LOWER_LEFT_EXT,ye.ZERO_TO_ONE_EXT):ye.clipControlEXT(ye.LOWER_LEFT_EXT,ye.NEGATIVE_ONE_TO_ONE_EXT),ee=se;let We=Be;Be=null,this.setClear(We)}},getReversed:function(){return ee},setTest:function(se){se?J(e.DEPTH_TEST):Te(e.DEPTH_TEST)},setMask:function(se){oe!==se&&!U&&(e.depthMask(se),oe=se)},setFunc:function(se){if(ee&&(se=Bc[se]),Pe!==se){switch(se){case ps:e.depthFunc(e.NEVER);break;case fs:e.depthFunc(e.ALWAYS);break;case As:e.depthFunc(e.LESS);break;case fa:e.depthFunc(e.LEQUAL);break;case ms:e.depthFunc(e.EQUAL);break;case gs:e.depthFunc(e.GEQUAL);break;case vs:e.depthFunc(e.GREATER);break;case _s:e.depthFunc(e.NOTEQUAL);break;default:e.depthFunc(e.LEQUAL)}Pe=se}},setLocked:function(se){U=se},setClear:function(se){Be!==se&&(Be=se,ee&&(se=1-se),e.clearDepth(se))},reset:function(){U=!1,oe=null,Pe=null,Be=null,ee=!1}}}function a(){let U=!1,ee=null,oe=null,Pe=null,Be=null,se=null,ye=null,We=null,Ct=null;return{setTest:function(ct){U||(ct?J(e.STENCIL_TEST):Te(e.STENCIL_TEST))},setMask:function(ct){ee!==ct&&!U&&(e.stencilMask(ct),ee=ct)},setFunc:function(ct,Gt,jt){(oe!==ct||Pe!==Gt||Be!==jt)&&(e.stencilFunc(ct,Gt,jt),oe=ct,Pe=Gt,Be=jt)},setOp:function(ct,Gt,jt){(se!==ct||ye!==Gt||We!==jt)&&(e.stencilOp(ct,Gt,jt),se=ct,ye=Gt,We=jt)},setLocked:function(ct){U=ct},setClear:function(ct){Ct!==ct&&(e.clearStencil(ct),Ct=ct)},reset:function(){U=!1,ee=null,oe=null,Pe=null,Be=null,se=null,ye=null,We=null,Ct=null}}}let n=new i,s=new r,o=new a,l=new WeakMap,h=new WeakMap,u={},p={},c={},f=new WeakMap,_=[],M=null,A=!1,d=null,T=null,w=null,x=null,E=null,b=null,C=null,m=new Ke(0,0,0),S=0,z=!1,L=null,I=null,Q=null,D=null,O=null,Z=e.getParameter(e.MAX_COMBINED_TEXTURE_IMAGE_UNITS),k=!1,de=0,X=e.getParameter(e.VERSION);X.indexOf("WebGL")!==-1?(de=parseFloat(/^WebGL (\d)/.exec(X)[1]),k=de>=1):X.indexOf("OpenGL ES")!==-1&&(de=parseFloat(/^OpenGL ES (\d)/.exec(X)[1]),k=de>=2);let q=null,re={},ke=e.getParameter(e.SCISSOR_BOX),Ne=e.getParameter(e.VIEWPORT),mt=new Dt().fromArray(ke),Ye=new Dt().fromArray(Ne);function j(U,ee,oe,Pe){let Be=new Uint8Array(4),se=e.createTexture();e.bindTexture(U,se),e.texParameteri(U,e.TEXTURE_MIN_FILTER,e.NEAREST),e.texParameteri(U,e.TEXTURE_MAG_FILTER,e.NEAREST);for(let ye=0;ye<oe;ye++)U===e.TEXTURE_3D||U===e.TEXTURE_2D_ARRAY?e.texImage3D(ee,0,e.RGBA,1,1,Pe,0,e.RGBA,e.UNSIGNED_BYTE,Be):e.texImage2D(ee+ye,0,e.RGBA,1,1,0,e.RGBA,e.UNSIGNED_BYTE,Be);return se}let ae={};ae[e.TEXTURE_2D]=j(e.TEXTURE_2D,e.TEXTURE_2D,1),ae[e.TEXTURE_CUBE_MAP]=j(e.TEXTURE_CUBE_MAP,e.TEXTURE_CUBE_MAP_POSITIVE_X,6),ae[e.TEXTURE_2D_ARRAY]=j(e.TEXTURE_2D_ARRAY,e.TEXTURE_2D_ARRAY,1,1),ae[e.TEXTURE_3D]=j(e.TEXTURE_3D,e.TEXTURE_3D,1,1),n.setClear(0,0,0,1),s.setClear(1),o.setClear(0),J(e.DEPTH_TEST),s.setFunc(fa),be(!1),De(Co),J(e.CULL_FACE),ce(Gi);function J(U){u[U]!==!0&&(e.enable(U),u[U]=!0)}function Te(U){u[U]!==!1&&(e.disable(U),u[U]=!1)}function Fe(U,ee){return c[U]!==ee?(e.bindFramebuffer(U,ee),c[U]=ee,U===e.DRAW_FRAMEBUFFER&&(c[e.FRAMEBUFFER]=ee),U===e.FRAMEBUFFER&&(c[e.DRAW_FRAMEBUFFER]=ee),!0):!1}function ge(U,ee){let oe=_,Pe=!1;if(U){oe=f.get(ee),oe===void 0&&(oe=[],f.set(ee,oe));let Be=U.textures;if(oe.length!==Be.length||oe[0]!==e.COLOR_ATTACHMENT0){for(let se=0,ye=Be.length;se<ye;se++)oe[se]=e.COLOR_ATTACHMENT0+se;oe.length=Be.length,Pe=!0}}else oe[0]!==e.BACK&&(oe[0]=e.BACK,Pe=!0);Pe&&e.drawBuffers(oe)}function $e(U){return M!==U?(e.useProgram(U),M=U,!0):!1}let ie={[Lr]:e.FUNC_ADD,[ic]:e.FUNC_SUBTRACT,[rc]:e.FUNC_REVERSE_SUBTRACT};ie[ac]=e.MIN,ie[nc]=e.MAX;let $={[sc]:e.ZERO,[oc]:e.ONE,[lc]:e.SRC_COLOR,[Hl]:e.SRC_ALPHA,[fc]:e.SRC_ALPHA_SATURATE,[dc]:e.DST_COLOR,[cc]:e.DST_ALPHA,[hc]:e.ONE_MINUS_SRC_COLOR,[Gl]:e.ONE_MINUS_SRC_ALPHA,[pc]:e.ONE_MINUS_DST_COLOR,[uc]:e.ONE_MINUS_DST_ALPHA,[Ac]:e.CONSTANT_COLOR,[mc]:e.ONE_MINUS_CONSTANT_COLOR,[gc]:e.CONSTANT_ALPHA,[vc]:e.ONE_MINUS_CONSTANT_ALPHA};function ce(U,ee,oe,Pe,Be,se,ye,We,Ct,ct){if(U===Gi){A===!0&&(Te(e.BLEND),A=!1);return}if(A===!1&&(J(e.BLEND),A=!0),U!==tc){if(U!==d||ct!==z){if((T!==Lr||E!==Lr)&&(e.blendEquation(e.FUNC_ADD),T=Lr,E=Lr),ct)switch(U){case ca:e.blendFuncSeparate(e.ONE,e.ONE_MINUS_SRC_ALPHA,e.ONE,e.ONE_MINUS_SRC_ALPHA);break;case Ro:e.blendFunc(e.ONE,e.ONE);break;case Po:e.blendFuncSeparate(e.ZERO,e.ONE_MINUS_SRC_COLOR,e.ZERO,e.ONE);break;case Do:e.blendFuncSeparate(e.DST_COLOR,e.ONE_MINUS_SRC_ALPHA,e.ZERO,e.ONE);break;default:Xe("WebGLState: Invalid blending: ",U);break}else switch(U){case ca:e.blendFuncSeparate(e.SRC_ALPHA,e.ONE_MINUS_SRC_ALPHA,e.ONE,e.ONE_MINUS_SRC_ALPHA);break;case Ro:e.blendFuncSeparate(e.SRC_ALPHA,e.ONE,e.ONE,e.ONE);break;case Po:Xe("WebGLState: SubtractiveBlending requires material.premultipliedAlpha = true");break;case Do:Xe("WebGLState: MultiplyBlending requires material.premultipliedAlpha = true");break;default:Xe("WebGLState: Invalid blending: ",U);break}w=null,x=null,b=null,C=null,m.set(0,0,0),S=0,d=U,z=ct}return}Be=Be||ee,se=se||oe,ye=ye||Pe,(ee!==T||Be!==E)&&(e.blendEquationSeparate(ie[ee],ie[Be]),T=ee,E=Be),(oe!==w||Pe!==x||se!==b||ye!==C)&&(e.blendFuncSeparate($[oe],$[Pe],$[se],$[ye]),w=oe,x=Pe,b=se,C=ye),(We.equals(m)===!1||Ct!==S)&&(e.blendColor(We.r,We.g,We.b,Ct),m.copy(We),S=Ct),d=U,z=!1}function Me(U,ee){U.side===zi?Te(e.CULL_FACE):J(e.CULL_FACE);let oe=U.side===Xt;ee&&(oe=!oe),be(oe),U.blending===ca&&U.transparent===!1?ce(Gi):ce(U.blending,U.blendEquation,U.blendSrc,U.blendDst,U.blendEquationAlpha,U.blendSrcAlpha,U.blendDstAlpha,U.blendColor,U.blendAlpha,U.premultipliedAlpha),s.setFunc(U.depthFunc),s.setTest(U.depthTest),s.setMask(U.depthWrite),n.setMask(U.colorWrite);let Pe=U.stencilWrite;o.setTest(Pe),Pe&&(o.setMask(U.stencilWriteMask),o.setFunc(U.stencilFunc,U.stencilRef,U.stencilFuncMask),o.setOp(U.stencilFail,U.stencilZFail,U.stencilZPass)),Oe(U.polygonOffset,U.polygonOffsetFactor,U.polygonOffsetUnits),U.alphaToCoverage===!0?J(e.SAMPLE_ALPHA_TO_COVERAGE):Te(e.SAMPLE_ALPHA_TO_COVERAGE)}function be(U){L!==U&&(U?e.frontFace(e.CW):e.frontFace(e.CCW),L=U)}function De(U){U!==Kh?(J(e.CULL_FACE),U!==I&&(U===Co?e.cullFace(e.BACK):U===$h?e.cullFace(e.FRONT):e.cullFace(e.FRONT_AND_BACK))):Te(e.CULL_FACE),I=U}function Ge(U){U!==Q&&(k&&e.lineWidth(U),Q=U)}function Oe(U,ee,oe){U?(J(e.POLYGON_OFFSET_FILL),(D!==ee||O!==oe)&&(D=ee,O=oe,s.getReversed()&&(ee=-ee),e.polygonOffset(ee,oe))):Te(e.POLYGON_OFFSET_FILL)}function je(U){U?J(e.SCISSOR_TEST):Te(e.SCISSOR_TEST)}function P(U){U===void 0&&(U=e.TEXTURE0+Z-1),q!==U&&(e.activeTexture(U),q=U)}function ft(U,ee,oe){oe===void 0&&(q===null?oe=e.TEXTURE0+Z-1:oe=q);let Pe=re[oe];Pe===void 0&&(Pe={type:void 0,texture:void 0},re[oe]=Pe),(Pe.type!==U||Pe.texture!==ee)&&(q!==oe&&(e.activeTexture(oe),q=oe),e.bindTexture(U,ee||ae[U]),Pe.type=U,Pe.texture=ee)}function tt(){let U=re[q];U!==void 0&&U.type!==void 0&&(e.bindTexture(U.type,null),U.type=void 0,U.texture=void 0)}function it(){try{e.compressedTexImage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function y(){try{e.compressedTexImage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function g(){try{e.texSubImage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function N(){try{e.texSubImage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function W(){try{e.compressedTexSubImage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function te(){try{e.compressedTexSubImage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function K(){try{e.texStorage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function Ae(){try{e.texStorage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function B(){try{e.texImage2D(...arguments)}catch(U){Xe("WebGLState:",U)}}function pe(){try{e.texImage3D(...arguments)}catch(U){Xe("WebGLState:",U)}}function me(U){return p[U]!==void 0?p[U]:e.getParameter(U)}function Ue(U,ee){p[U]!==ee&&(e.pixelStorei(U,ee),p[U]=ee)}function he(U){mt.equals(U)===!1&&(e.scissor(U.x,U.y,U.z,U.w),mt.copy(U))}function we(U){Ye.equals(U)===!1&&(e.viewport(U.x,U.y,U.z,U.w),Ye.copy(U))}function ze(U,ee){let oe=h.get(ee);oe===void 0&&(oe=new WeakMap,h.set(ee,oe));let Pe=oe.get(U);Pe===void 0&&(Pe=e.getUniformBlockIndex(ee,U.name),oe.set(U,Pe))}function He(U,ee){let oe=h.get(ee).get(U);l.get(ee)!==oe&&(e.uniformBlockBinding(ee,oe,U.__bindingPointIndex),l.set(ee,oe))}function at(){e.disable(e.BLEND),e.disable(e.CULL_FACE),e.disable(e.DEPTH_TEST),e.disable(e.POLYGON_OFFSET_FILL),e.disable(e.SCISSOR_TEST),e.disable(e.STENCIL_TEST),e.disable(e.SAMPLE_ALPHA_TO_COVERAGE),e.blendEquation(e.FUNC_ADD),e.blendFunc(e.ONE,e.ZERO),e.blendFuncSeparate(e.ONE,e.ZERO,e.ONE,e.ZERO),e.blendColor(0,0,0,0),e.colorMask(!0,!0,!0,!0),e.clearColor(0,0,0,0),e.depthMask(!0),e.depthFunc(e.LESS),s.setReversed(!1),e.clearDepth(1),e.stencilMask(4294967295),e.stencilFunc(e.ALWAYS,0,4294967295),e.stencilOp(e.KEEP,e.KEEP,e.KEEP),e.clearStencil(0),e.cullFace(e.BACK),e.frontFace(e.CCW),e.polygonOffset(0,0),e.activeTexture(e.TEXTURE0),e.bindFramebuffer(e.FRAMEBUFFER,null),e.bindFramebuffer(e.DRAW_FRAMEBUFFER,null),e.bindFramebuffer(e.READ_FRAMEBUFFER,null),e.useProgram(null),e.lineWidth(1),e.scissor(0,0,e.canvas.width,e.canvas.height),e.viewport(0,0,e.canvas.width,e.canvas.height),e.pixelStorei(e.PACK_ALIGNMENT,4),e.pixelStorei(e.UNPACK_ALIGNMENT,4),e.pixelStorei(e.UNPACK_FLIP_Y_WEBGL,!1),e.pixelStorei(e.UNPACK_PREMULTIPLY_ALPHA_WEBGL,!1),e.pixelStorei(e.UNPACK_COLORSPACE_CONVERSION_WEBGL,e.BROWSER_DEFAULT_WEBGL),e.pixelStorei(e.PACK_ROW_LENGTH,0),e.pixelStorei(e.PACK_SKIP_PIXELS,0),e.pixelStorei(e.PACK_SKIP_ROWS,0),e.pixelStorei(e.UNPACK_ROW_LENGTH,0),e.pixelStorei(e.UNPACK_IMAGE_HEIGHT,0),e.pixelStorei(e.UNPACK_SKIP_PIXELS,0),e.pixelStorei(e.UNPACK_SKIP_ROWS,0),e.pixelStorei(e.UNPACK_SKIP_IMAGES,0),u={},p={},q=null,re={},c={},f=new WeakMap,_=[],M=null,A=!1,d=null,T=null,w=null,x=null,E=null,b=null,C=null,m=new Ke(0,0,0),S=0,z=!1,L=null,I=null,Q=null,D=null,O=null,mt.set(0,0,e.canvas.width,e.canvas.height),Ye.set(0,0,e.canvas.width,e.canvas.height),n.reset(),s.reset(),o.reset()}return{buffers:{color:n,depth:s,stencil:o},enable:J,disable:Te,bindFramebuffer:Fe,drawBuffers:ge,useProgram:$e,setBlending:ce,setMaterial:Me,setFlipSided:be,setCullFace:De,setLineWidth:Ge,setPolygonOffset:Oe,setScissorTest:je,activeTexture:P,bindTexture:ft,unbindTexture:tt,compressedTexImage2D:it,compressedTexImage3D:y,texImage2D:B,texImage3D:pe,pixelStorei:Ue,getParameter:me,updateUBOMapping:ze,uniformBlockBinding:He,texStorage2D:K,texStorage3D:Ae,texSubImage2D:g,texSubImage3D:N,compressedTexSubImage2D:W,compressedTexSubImage3D:te,scissor:he,viewport:we,reset:at}}function fg(e,t,i,r,a,n,s){let o=t.has("WEBGL_multisampled_render_to_texture")?t.get("WEBGL_multisampled_render_to_texture"):null,l=typeof navigator>"u"?!1:/OculusBrowser/g.test(navigator.userAgent),h=new _e,u=new WeakMap,p=new Set,c,f=new WeakMap,_=!1;try{_=typeof OffscreenCanvas<"u"&&new OffscreenCanvas(1,1).getContext("2d")!==null}catch{}function M(y,g){return _?new OffscreenCanvas(y,g):Sn("canvas")}function A(y,g,N){let W=1,te=it(y);if((te.width>N||te.height>N)&&(W=N/Math.max(te.width,te.height)),W<1)if(typeof HTMLImageElement<"u"&&y instanceof HTMLImageElement||typeof HTMLCanvasElement<"u"&&y instanceof HTMLCanvasElement||typeof ImageBitmap<"u"&&y instanceof ImageBitmap||typeof VideoFrame<"u"&&y instanceof VideoFrame){let K=Math.floor(W*te.width),Ae=Math.floor(W*te.height);c===void 0&&(c=M(K,Ae));let B=g?M(K,Ae):c;return B.width=K,B.height=Ae,B.getContext("2d").drawImage(y,0,0,K,Ae),Qe("WebGLRenderer: Texture has been resized from ("+te.width+"x"+te.height+") to ("+K+"x"+Ae+")."),B}else return"data"in y&&Qe("WebGLRenderer: Image in DataTexture is too big ("+te.width+"x"+te.height+")."),y;return y}function d(y){return y.generateMipmaps}function T(y){e.generateMipmap(y)}function w(y){return y.isWebGLCubeRenderTarget?e.TEXTURE_CUBE_MAP:y.isWebGL3DRenderTarget?e.TEXTURE_3D:y.isWebGLArrayRenderTarget||y.isCompressedArrayTexture?e.TEXTURE_2D_ARRAY:e.TEXTURE_2D}function x(y,g,N,W,te,K=!1){if(y!==null){if(e[y]!==void 0)return e[y];Qe("WebGLRenderer: Attempt to use non-existing WebGL internal format '"+y+"'")}let Ae;W&&(Ae=t.get("EXT_texture_norm16"),Ae||Qe("WebGLRenderer: Unable to use normalized textures without EXT_texture_norm16 extension"));let B=g;if(g===e.RED&&(N===e.FLOAT&&(B=e.R32F),N===e.HALF_FLOAT&&(B=e.R16F),N===e.UNSIGNED_BYTE&&(B=e.R8),N===e.UNSIGNED_SHORT&&Ae&&(B=Ae.R16_EXT),N===e.SHORT&&Ae&&(B=Ae.R16_SNORM_EXT)),g===e.RED_INTEGER&&(N===e.UNSIGNED_BYTE&&(B=e.R8UI),N===e.UNSIGNED_SHORT&&(B=e.R16UI),N===e.UNSIGNED_INT&&(B=e.R32UI),N===e.BYTE&&(B=e.R8I),N===e.SHORT&&(B=e.R16I),N===e.INT&&(B=e.R32I)),g===e.RG&&(N===e.FLOAT&&(B=e.RG32F),N===e.HALF_FLOAT&&(B=e.RG16F),N===e.UNSIGNED_BYTE&&(B=e.RG8),N===e.UNSIGNED_SHORT&&Ae&&(B=Ae.RG16_EXT),N===e.SHORT&&Ae&&(B=Ae.RG16_SNORM_EXT)),g===e.RG_INTEGER&&(N===e.UNSIGNED_BYTE&&(B=e.RG8UI),N===e.UNSIGNED_SHORT&&(B=e.RG16UI),N===e.UNSIGNED_INT&&(B=e.RG32UI),N===e.BYTE&&(B=e.RG8I),N===e.SHORT&&(B=e.RG16I),N===e.INT&&(B=e.RG32I)),g===e.RGB_INTEGER&&(N===e.UNSIGNED_BYTE&&(B=e.RGB8UI),N===e.UNSIGNED_SHORT&&(B=e.RGB16UI),N===e.UNSIGNED_INT&&(B=e.RGB32UI),N===e.BYTE&&(B=e.RGB8I),N===e.SHORT&&(B=e.RGB16I),N===e.INT&&(B=e.RGB32I)),g===e.RGBA_INTEGER&&(N===e.UNSIGNED_BYTE&&(B=e.RGBA8UI),N===e.UNSIGNED_SHORT&&(B=e.RGBA16UI),N===e.UNSIGNED_INT&&(B=e.RGBA32UI),N===e.BYTE&&(B=e.RGBA8I),N===e.SHORT&&(B=e.RGBA16I),N===e.INT&&(B=e.RGBA32I)),g===e.RGB&&(N===e.UNSIGNED_SHORT&&Ae&&(B=Ae.RGB16_EXT),N===e.SHORT&&Ae&&(B=Ae.RGB16_SNORM_EXT),N===e.UNSIGNED_INT_5_9_9_9_REV&&(B=e.RGB9_E5),N===e.UNSIGNED_INT_10F_11F_11F_REV&&(B=e.R11F_G11F_B10F)),g===e.RGBA){let pe=K?xn:dt.getTransfer(te);N===e.FLOAT&&(B=e.RGBA32F),N===e.HALF_FLOAT&&(B=e.RGBA16F),N===e.UNSIGNED_BYTE&&(B=pe===_t?e.SRGB8_ALPHA8:e.RGBA8),N===e.UNSIGNED_SHORT&&Ae&&(B=Ae.RGBA16_EXT),N===e.SHORT&&Ae&&(B=Ae.RGBA16_SNORM_EXT),N===e.UNSIGNED_SHORT_4_4_4_4&&(B=e.RGBA4),N===e.UNSIGNED_SHORT_5_5_5_1&&(B=e.RGB5_A1)}return(B===e.R16F||B===e.R32F||B===e.RG16F||B===e.RG32F||B===e.RGBA16F||B===e.RGBA32F)&&t.get("EXT_color_buffer_float"),B}function E(y,g){let N;return y?g===null||g===Ci||g===ma?N=e.DEPTH24_STENCIL8:g===Ai?N=e.DEPTH32F_STENCIL8:g===Aa&&(N=e.DEPTH24_STENCIL8,Qe("DepthTexture: 16 bit depth attachment is not supported with stencil. Using 24-bit attachment.")):g===null||g===Ci||g===ma?N=e.DEPTH_COMPONENT24:g===Ai?N=e.DEPTH_COMPONENT32F:g===Aa&&(N=e.DEPTH_COMPONENT16),N}function b(y,g){return d(y)===!0||y.isFramebufferTexture&&y.minFilter!==Ft&&y.minFilter!==Ht?Math.log2(Math.max(g.width,g.height))+1:y.mipmaps!==void 0&&y.mipmaps.length>0?y.mipmaps.length:y.isCompressedTexture&&Array.isArray(y.image)?g.mipmaps.length:1}function C(y){let g=y.target;g.removeEventListener("dispose",C),S(g),g.isVideoTexture&&u.delete(g),g.isHTMLTexture&&p.delete(g)}function m(y){let g=y.target;g.removeEventListener("dispose",m),L(g)}function S(y){let g=r.get(y);if(g.__webglInit===void 0)return;let N=y.source,W=f.get(N);if(W){let te=W[g.__cacheKey];te.usedTimes--,te.usedTimes===0&&z(y),Object.keys(W).length===0&&f.delete(N)}r.remove(y)}function z(y){let g=r.get(y);e.deleteTexture(g.__webglTexture);let N=y.source,W=f.get(N);delete W[g.__cacheKey],s.memory.textures--}function L(y){let g=r.get(y);if(y.depthTexture&&(y.depthTexture.dispose(),r.remove(y.depthTexture)),y.isWebGLCubeRenderTarget)for(let W=0;W<6;W++){if(Array.isArray(g.__webglFramebuffer[W]))for(let te=0;te<g.__webglFramebuffer[W].length;te++)e.deleteFramebuffer(g.__webglFramebuffer[W][te]);else e.deleteFramebuffer(g.__webglFramebuffer[W]);g.__webglDepthbuffer&&e.deleteRenderbuffer(g.__webglDepthbuffer[W])}else{if(Array.isArray(g.__webglFramebuffer))for(let W=0;W<g.__webglFramebuffer.length;W++)e.deleteFramebuffer(g.__webglFramebuffer[W]);else e.deleteFramebuffer(g.__webglFramebuffer);if(g.__webglDepthbuffer&&e.deleteRenderbuffer(g.__webglDepthbuffer),g.__webglMultisampledFramebuffer&&e.deleteFramebuffer(g.__webglMultisampledFramebuffer),g.__webglColorRenderbuffer)for(let W=0;W<g.__webglColorRenderbuffer.length;W++)g.__webglColorRenderbuffer[W]&&e.deleteRenderbuffer(g.__webglColorRenderbuffer[W]);g.__webglDepthRenderbuffer&&e.deleteRenderbuffer(g.__webglDepthRenderbuffer)}let N=y.textures;for(let W=0,te=N.length;W<te;W++){let K=r.get(N[W]);K.__webglTexture&&(e.deleteTexture(K.__webglTexture),s.memory.textures--),r.remove(N[W])}r.remove(y)}let I=0;function Q(){I=0}function D(){return I}function O(y){I=y}function Z(){let y=I;return y>=a.maxTextures&&Qe("WebGLTextures: Trying to use "+(y+1)+" texture units while this GPU supports only "+a.maxTextures),I+=1,y}function k(y){let g=[];return g.push(y.wrapS),g.push(y.wrapT),g.push(y.wrapR||0),g.push(y.magFilter),g.push(y.minFilter),g.push(y.anisotropy),g.push(y.internalFormat),g.push(y.format),g.push(y.type),g.push(y.generateMipmaps),g.push(y.premultiplyAlpha),g.push(y.flipY),g.push(y.unpackAlignment),g.push(y.colorSpace),g.join()}function de(y,g){let N=r.get(y);if(y.isVideoTexture&&ft(y),y.isRenderTargetTexture===!1&&y.isExternalTexture!==!0&&y.version>0&&N.__version!==y.version){let W=y.image;if(W===null)Qe("WebGLRenderer: Texture marked for update but no image data found.");else if(W.complete===!1)Qe("WebGLRenderer: Texture marked for update but image is incomplete");else{Te(N,y,g);return}}else y.isExternalTexture&&(N.__webglTexture=y.sourceTexture?y.sourceTexture:null);i.bindTexture(e.TEXTURE_2D,N.__webglTexture,e.TEXTURE0+g)}function X(y,g){let N=r.get(y);if(y.isRenderTargetTexture===!1&&y.version>0&&N.__version!==y.version){Te(N,y,g);return}else y.isExternalTexture&&(N.__webglTexture=y.sourceTexture?y.sourceTexture:null);i.bindTexture(e.TEXTURE_2D_ARRAY,N.__webglTexture,e.TEXTURE0+g)}function q(y,g){let N=r.get(y);if(y.isRenderTargetTexture===!1&&y.version>0&&N.__version!==y.version){Te(N,y,g);return}i.bindTexture(e.TEXTURE_3D,N.__webglTexture,e.TEXTURE0+g)}function re(y,g){let N=r.get(y);if(y.isCubeDepthTexture!==!0&&y.version>0&&N.__version!==y.version){Fe(N,y,g);return}i.bindTexture(e.TEXTURE_CUBE_MAP,N.__webglTexture,e.TEXTURE0+g)}let ke={[Ms]:e.REPEAT,[Hi]:e.CLAMP_TO_EDGE,[xs]:e.MIRRORED_REPEAT},Ne={[Ft]:e.NEAREST,[xc]:e.NEAREST_MIPMAP_NEAREST,[Da]:e.NEAREST_MIPMAP_LINEAR,[Ht]:e.LINEAR,[Pn]:e.LINEAR_MIPMAP_NEAREST,[or]:e.LINEAR_MIPMAP_LINEAR},mt={[Tc]:e.NEVER,[Pc]:e.ALWAYS,[bc]:e.LESS,[vo]:e.LEQUAL,[wc]:e.EQUAL,[_o]:e.GEQUAL,[Cc]:e.GREATER,[Rc]:e.NOTEQUAL};function Ye(y,g){if(g.type===Ai&&t.has("OES_texture_float_linear")===!1&&(g.magFilter===Ht||g.magFilter===Pn||g.magFilter===Da||g.magFilter===or||g.minFilter===Ht||g.minFilter===Pn||g.minFilter===Da||g.minFilter===or)&&Qe("WebGLRenderer: Unable to use linear filtering with floating point textures. OES_texture_float_linear not supported on this device."),e.texParameteri(y,e.TEXTURE_WRAP_S,ke[g.wrapS]),e.texParameteri(y,e.TEXTURE_WRAP_T,ke[g.wrapT]),(y===e.TEXTURE_3D||y===e.TEXTURE_2D_ARRAY)&&e.texParameteri(y,e.TEXTURE_WRAP_R,ke[g.wrapR]),e.texParameteri(y,e.TEXTURE_MAG_FILTER,Ne[g.magFilter]),e.texParameteri(y,e.TEXTURE_MIN_FILTER,Ne[g.minFilter]),g.compareFunction&&(e.texParameteri(y,e.TEXTURE_COMPARE_MODE,e.COMPARE_REF_TO_TEXTURE),e.texParameteri(y,e.TEXTURE_COMPARE_FUNC,mt[g.compareFunction])),t.has("EXT_texture_filter_anisotropic")===!0){if(g.magFilter===Ft||g.minFilter!==Da&&g.minFilter!==or||g.type===Ai&&t.has("OES_texture_float_linear")===!1)return;if(g.anisotropy>1||r.get(g).__currentAnisotropy){let N=t.get("EXT_texture_filter_anisotropic");e.texParameterf(y,N.TEXTURE_MAX_ANISOTROPY_EXT,Math.min(g.anisotropy,a.getMaxAnisotropy())),r.get(g).__currentAnisotropy=g.anisotropy}}}function j(y,g){let N=!1;y.__webglInit===void 0&&(y.__webglInit=!0,g.addEventListener("dispose",C));let W=g.source,te=f.get(W);te===void 0&&(te={},f.set(W,te));let K=k(g);if(K!==y.__cacheKey){te[K]===void 0&&(te[K]={texture:e.createTexture(),usedTimes:0},s.memory.textures++,N=!0),te[K].usedTimes++;let Ae=te[y.__cacheKey];Ae!==void 0&&(te[y.__cacheKey].usedTimes--,Ae.usedTimes===0&&z(g)),y.__cacheKey=K,y.__webglTexture=te[K].texture}return N}function ae(y,g,N){return Math.floor(Math.floor(y/N)/g)}function J(y,g,N,W){let te=y.updateRanges;if(te.length===0)i.texSubImage2D(e.TEXTURE_2D,0,0,0,g.width,g.height,N,W,g.data);else{te.sort((me,Ue)=>me.start-Ue.start);let K=0;for(let me=1;me<te.length;me++){let Ue=te[K],he=te[me],we=Ue.start+Ue.count,ze=ae(he.start,g.width,4),He=ae(Ue.start,g.width,4);he.start<=we+1&&ze===He&&ae(he.start+he.count-1,g.width,4)===ze?Ue.count=Math.max(Ue.count,he.start+he.count-Ue.start):(++K,te[K]=he)}te.length=K+1;let Ae=i.getParameter(e.UNPACK_ROW_LENGTH),B=i.getParameter(e.UNPACK_SKIP_PIXELS),pe=i.getParameter(e.UNPACK_SKIP_ROWS);i.pixelStorei(e.UNPACK_ROW_LENGTH,g.width);for(let me=0,Ue=te.length;me<Ue;me++){let he=te[me],we=Math.floor(he.start/4),ze=Math.ceil(he.count/4),He=we%g.width,at=Math.floor(we/g.width),U=ze;i.pixelStorei(e.UNPACK_SKIP_PIXELS,He),i.pixelStorei(e.UNPACK_SKIP_ROWS,at),i.texSubImage2D(e.TEXTURE_2D,0,He,at,U,1,N,W,g.data)}y.clearUpdateRanges(),i.pixelStorei(e.UNPACK_ROW_LENGTH,Ae),i.pixelStorei(e.UNPACK_SKIP_PIXELS,B),i.pixelStorei(e.UNPACK_SKIP_ROWS,pe)}}function Te(y,g,N){let W=e.TEXTURE_2D;(g.isDataArrayTexture||g.isCompressedArrayTexture)&&(W=e.TEXTURE_2D_ARRAY),g.isData3DTexture&&(W=e.TEXTURE_3D);let te=j(y,g),K=g.source;i.bindTexture(W,y.__webglTexture,e.TEXTURE0+N);let Ae=r.get(K);if(K.version!==Ae.__version||te===!0){if(i.activeTexture(e.TEXTURE0+N),!(typeof ImageBitmap<"u"&&g.image instanceof ImageBitmap)){let ee=dt.getPrimaries(dt.workingColorSpace),oe=g.colorSpace===Zi?null:dt.getPrimaries(g.colorSpace),Pe=g.colorSpace===Zi||ee===oe?e.NONE:e.BROWSER_DEFAULT_WEBGL;i.pixelStorei(e.UNPACK_FLIP_Y_WEBGL,g.flipY),i.pixelStorei(e.UNPACK_PREMULTIPLY_ALPHA_WEBGL,g.premultiplyAlpha),i.pixelStorei(e.UNPACK_COLORSPACE_CONVERSION_WEBGL,Pe)}i.pixelStorei(e.UNPACK_ALIGNMENT,g.unpackAlignment);let B=A(g.image,!1,a.maxTextureSize);B=tt(g,B);let pe=n.convert(g.format,g.colorSpace),me=n.convert(g.type),Ue=x(g.internalFormat,pe,me,g.normalized,g.colorSpace,g.isVideoTexture);Ye(W,g);let he,we=g.mipmaps,ze=g.isVideoTexture!==!0,He=Ae.__version===void 0||te===!0,at=K.dataReady,U=b(g,B);if(g.isDepthTexture)Ue=E(g.format===lr,g.type),He&&(ze?i.texStorage2D(e.TEXTURE_2D,1,Ue,B.width,B.height):i.texImage2D(e.TEXTURE_2D,0,Ue,B.width,B.height,0,pe,me,null));else if(g.isDataTexture)if(we.length>0){ze&&He&&i.texStorage2D(e.TEXTURE_2D,U,Ue,we[0].width,we[0].height);for(let ee=0,oe=we.length;ee<oe;ee++)he=we[ee],ze?at&&i.texSubImage2D(e.TEXTURE_2D,ee,0,0,he.width,he.height,pe,me,he.data):i.texImage2D(e.TEXTURE_2D,ee,Ue,he.width,he.height,0,pe,me,he.data);g.generateMipmaps=!1}else ze?(He&&i.texStorage2D(e.TEXTURE_2D,U,Ue,B.width,B.height),at&&J(g,B,pe,me)):i.texImage2D(e.TEXTURE_2D,0,Ue,B.width,B.height,0,pe,me,B.data);else if(g.isCompressedTexture)if(g.isCompressedArrayTexture){ze&&He&&i.texStorage3D(e.TEXTURE_2D_ARRAY,U,Ue,we[0].width,we[0].height,B.depth);for(let ee=0,oe=we.length;ee<oe;ee++)if(he=we[ee],g.format!==mi)if(pe!==null)if(ze){if(at)if(g.layerUpdates.size>0){let Pe=ml(he.width,he.height,g.format,g.type);for(let Be of g.layerUpdates){let se=he.data.subarray(Be*Pe/he.data.BYTES_PER_ELEMENT,(Be+1)*Pe/he.data.BYTES_PER_ELEMENT);i.compressedTexSubImage3D(e.TEXTURE_2D_ARRAY,ee,0,0,Be,he.width,he.height,1,pe,se)}}else i.compressedTexSubImage3D(e.TEXTURE_2D_ARRAY,ee,0,0,0,he.width,he.height,B.depth,pe,he.data)}else i.compressedTexImage3D(e.TEXTURE_2D_ARRAY,ee,Ue,he.width,he.height,B.depth,0,he.data,0,0);else Qe("WebGLRenderer: Attempt to load unsupported compressed texture format in .uploadTexture()");else ze?at&&i.texSubImage3D(e.TEXTURE_2D_ARRAY,ee,0,0,0,he.width,he.height,B.depth,pe,me,he.data):i.texImage3D(e.TEXTURE_2D_ARRAY,ee,Ue,he.width,he.height,B.depth,0,pe,me,he.data);g.layerUpdates.size>0&&g.clearLayerUpdates()}else{ze&&He&&i.texStorage2D(e.TEXTURE_2D,U,Ue,we[0].width,we[0].height);for(let ee=0,oe=we.length;ee<oe;ee++)he=we[ee],g.format!==mi?pe!==null?ze?at&&i.compressedTexSubImage2D(e.TEXTURE_2D,ee,0,0,he.width,he.height,pe,he.data):i.compressedTexImage2D(e.TEXTURE_2D,ee,Ue,he.width,he.height,0,he.data):Qe("WebGLRenderer: Attempt to load unsupported compressed texture format in .uploadTexture()"):ze?at&&i.texSubImage2D(e.TEXTURE_2D,ee,0,0,he.width,he.height,pe,me,he.data):i.texImage2D(e.TEXTURE_2D,ee,Ue,he.width,he.height,0,pe,me,he.data)}else if(g.isDataArrayTexture)if(ze){if(He&&i.texStorage3D(e.TEXTURE_2D_ARRAY,U,Ue,B.width,B.height,B.depth),at)if(g.layerUpdates.size>0){let ee=ml(B.width,B.height,g.format,g.type);for(let oe of g.layerUpdates){let Pe=B.data.subarray(oe*ee/B.data.BYTES_PER_ELEMENT,(oe+1)*ee/B.data.BYTES_PER_ELEMENT);i.texSubImage3D(e.TEXTURE_2D_ARRAY,0,0,0,oe,B.width,B.height,1,pe,me,Pe)}g.clearLayerUpdates()}else i.texSubImage3D(e.TEXTURE_2D_ARRAY,0,0,0,0,B.width,B.height,B.depth,pe,me,B.data)}else i.texImage3D(e.TEXTURE_2D_ARRAY,0,Ue,B.width,B.height,B.depth,0,pe,me,B.data);else if(g.isData3DTexture)ze?(He&&i.texStorage3D(e.TEXTURE_3D,U,Ue,B.width,B.height,B.depth),at&&i.texSubImage3D(e.TEXTURE_3D,0,0,0,0,B.width,B.height,B.depth,pe,me,B.data)):i.texImage3D(e.TEXTURE_3D,0,Ue,B.width,B.height,B.depth,0,pe,me,B.data);else if(g.isFramebufferTexture){if(He)if(ze)i.texStorage2D(e.TEXTURE_2D,U,Ue,B.width,B.height);else{let ee=B.width,oe=B.height;for(let Pe=0;Pe<U;Pe++)i.texImage2D(e.TEXTURE_2D,Pe,Ue,ee,oe,0,pe,me,null),ee>>=1,oe>>=1}}else if(g.isHTMLTexture){if("texElementImage2D"in e){let ee=e.canvas;if(ee.hasAttribute("layoutsubtree")||ee.setAttribute("layoutsubtree","true"),B.parentNode!==ee){ee.appendChild(B),p.add(g),ee.onpaint=oe=>{let Pe=oe.changedElements;for(let Be of p)Pe.includes(Be.image)&&(Be.needsUpdate=!0)},ee.requestPaint();return}if(e.texElementImage2D.length===3)e.texElementImage2D(e.TEXTURE_2D,e.RGBA8,B);else{let oe=e.RGBA,Pe=e.RGBA,Be=e.UNSIGNED_BYTE;e.texElementImage2D(e.TEXTURE_2D,0,oe,Pe,Be,B)}e.texParameteri(e.TEXTURE_2D,e.TEXTURE_MIN_FILTER,e.LINEAR),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_S,e.CLAMP_TO_EDGE),e.texParameteri(e.TEXTURE_2D,e.TEXTURE_WRAP_T,e.CLAMP_TO_EDGE)}}else if(we.length>0){if(ze&&He){let ee=it(we[0]);i.texStorage2D(e.TEXTURE_2D,U,Ue,ee.width,ee.height)}for(let ee=0,oe=we.length;ee<oe;ee++)he=we[ee],ze?at&&i.texSubImage2D(e.TEXTURE_2D,ee,0,0,pe,me,he):i.texImage2D(e.TEXTURE_2D,ee,Ue,pe,me,he);g.generateMipmaps=!1}else if(ze){if(He){let ee=it(B);i.texStorage2D(e.TEXTURE_2D,U,Ue,ee.width,ee.height)}at&&i.texSubImage2D(e.TEXTURE_2D,0,0,0,pe,me,B)}else i.texImage2D(e.TEXTURE_2D,0,Ue,pe,me,B);d(g)&&T(W),Ae.__version=K.version,g.onUpdate&&g.onUpdate(g)}y.__version=g.version}function Fe(y,g,N){if(g.image.length!==6)return;let W=j(y,g),te=g.source;i.bindTexture(e.TEXTURE_CUBE_MAP,y.__webglTexture,e.TEXTURE0+N);let K=r.get(te);if(te.version!==K.__version||W===!0){i.activeTexture(e.TEXTURE0+N);let Ae=dt.getPrimaries(dt.workingColorSpace),B=g.colorSpace===Zi?null:dt.getPrimaries(g.colorSpace),pe=g.colorSpace===Zi||Ae===B?e.NONE:e.BROWSER_DEFAULT_WEBGL;i.pixelStorei(e.UNPACK_FLIP_Y_WEBGL,g.flipY),i.pixelStorei(e.UNPACK_PREMULTIPLY_ALPHA_WEBGL,g.premultiplyAlpha),i.pixelStorei(e.UNPACK_ALIGNMENT,g.unpackAlignment),i.pixelStorei(e.UNPACK_COLORSPACE_CONVERSION_WEBGL,pe);let me=g.isCompressedTexture||g.image[0].isCompressedTexture,Ue=g.image[0]&&g.image[0].isDataTexture,he=[];for(let se=0;se<6;se++)!me&&!Ue?he[se]=A(g.image[se],!0,a.maxCubemapSize):he[se]=Ue?g.image[se].image:g.image[se],he[se]=tt(g,he[se]);let we=he[0],ze=n.convert(g.format,g.colorSpace),He=n.convert(g.type),at=x(g.internalFormat,ze,He,g.normalized,g.colorSpace),U=g.isVideoTexture!==!0,ee=K.__version===void 0||W===!0,oe=te.dataReady,Pe=b(g,we);Ye(e.TEXTURE_CUBE_MAP,g);let Be;if(me){U&&ee&&i.texStorage2D(e.TEXTURE_CUBE_MAP,Pe,at,we.width,we.height);for(let se=0;se<6;se++){Be=he[se].mipmaps;for(let ye=0;ye<Be.length;ye++){let We=Be[ye];g.format!==mi?ze!==null?U?oe&&i.compressedTexSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye,0,0,We.width,We.height,ze,We.data):i.compressedTexImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye,at,We.width,We.height,0,We.data):Qe("WebGLRenderer: Attempt to load unsupported compressed texture format in .setTextureCube()"):U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye,0,0,We.width,We.height,ze,He,We.data):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye,at,We.width,We.height,0,ze,He,We.data)}}}else{if(Be=g.mipmaps,U&&ee){Be.length>0&&Pe++;let se=it(he[0]);i.texStorage2D(e.TEXTURE_CUBE_MAP,Pe,at,se.width,se.height)}for(let se=0;se<6;se++)if(Ue){U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,0,0,0,he[se].width,he[se].height,ze,He,he[se].data):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,0,at,he[se].width,he[se].height,0,ze,He,he[se].data);for(let ye=0;ye<Be.length;ye++){let We=Be[ye].image[se].image;U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye+1,0,0,We.width,We.height,ze,He,We.data):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye+1,at,We.width,We.height,0,ze,He,We.data)}}else{U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,0,0,0,ze,He,he[se]):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,0,at,ze,He,he[se]);for(let ye=0;ye<Be.length;ye++){let We=Be[ye];U?oe&&i.texSubImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye+1,0,0,ze,He,We.image[se]):i.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+se,ye+1,at,ze,He,We.image[se])}}}d(g)&&T(e.TEXTURE_CUBE_MAP),K.__version=te.version,g.onUpdate&&g.onUpdate(g)}y.__version=g.version}function ge(y,g,N,W,te,K){let Ae=n.convert(N.format,N.colorSpace),B=n.convert(N.type),pe=x(N.internalFormat,Ae,B,N.normalized,N.colorSpace),me=r.get(g),Ue=r.get(N);if(Ue.__renderTarget=g,!me.__hasExternalTextures){let he=Math.max(1,g.width>>K),we=Math.max(1,g.height>>K);te===e.TEXTURE_3D||te===e.TEXTURE_2D_ARRAY?i.texImage3D(te,K,pe,he,we,g.depth,0,Ae,B,null):i.texImage2D(te,K,pe,he,we,0,Ae,B,null)}i.bindFramebuffer(e.FRAMEBUFFER,y),P(g)?o.framebufferTexture2DMultisampleEXT(e.FRAMEBUFFER,W,te,Ue.__webglTexture,0,je(g)):(te===e.TEXTURE_2D||te>=e.TEXTURE_CUBE_MAP_POSITIVE_X&&te<=e.TEXTURE_CUBE_MAP_NEGATIVE_Z)&&e.framebufferTexture2D(e.FRAMEBUFFER,W,te,Ue.__webglTexture,K),i.bindFramebuffer(e.FRAMEBUFFER,null)}function $e(y,g,N){if(e.bindRenderbuffer(e.RENDERBUFFER,y),g.depthBuffer){let W=g.depthTexture,te=W&&W.isDepthTexture?W.type:null,K=E(g.stencilBuffer,te),Ae=g.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT;P(g)?o.renderbufferStorageMultisampleEXT(e.RENDERBUFFER,je(g),K,g.width,g.height):N?e.renderbufferStorageMultisample(e.RENDERBUFFER,je(g),K,g.width,g.height):e.renderbufferStorage(e.RENDERBUFFER,K,g.width,g.height),e.framebufferRenderbuffer(e.FRAMEBUFFER,Ae,e.RENDERBUFFER,y)}else{let W=g.textures;for(let te=0;te<W.length;te++){let K=W[te],Ae=n.convert(K.format,K.colorSpace),B=n.convert(K.type),pe=x(K.internalFormat,Ae,B,K.normalized,K.colorSpace);P(g)?o.renderbufferStorageMultisampleEXT(e.RENDERBUFFER,je(g),pe,g.width,g.height):N?e.renderbufferStorageMultisample(e.RENDERBUFFER,je(g),pe,g.width,g.height):e.renderbufferStorage(e.RENDERBUFFER,pe,g.width,g.height)}}e.bindRenderbuffer(e.RENDERBUFFER,null)}function ie(y,g,N){let W=g.isWebGLCubeRenderTarget===!0;if(i.bindFramebuffer(e.FRAMEBUFFER,y),!(g.depthTexture&&g.depthTexture.isDepthTexture))throw new Error("THREE.WebGLTextures: renderTarget.depthTexture must be an instance of THREE.DepthTexture.");let te=r.get(g.depthTexture);if(te.__renderTarget=g,(!te.__webglTexture||g.depthTexture.image.width!==g.width||g.depthTexture.image.height!==g.height)&&(g.depthTexture.image.width=g.width,g.depthTexture.image.height=g.height,g.depthTexture.needsUpdate=!0),W){if(te.__webglInit===void 0&&(te.__webglInit=!0,g.depthTexture.addEventListener("dispose",C)),te.__webglTexture===void 0){te.__webglTexture=e.createTexture(),i.bindTexture(e.TEXTURE_CUBE_MAP,te.__webglTexture),Ye(e.TEXTURE_CUBE_MAP,g.depthTexture);let me=n.convert(g.depthTexture.format),Ue=n.convert(g.depthTexture.type),he;g.depthTexture.format===ki?he=e.DEPTH_COMPONENT24:g.depthTexture.format===lr&&(he=e.DEPTH24_STENCIL8);for(let we=0;we<6;we++)e.texImage2D(e.TEXTURE_CUBE_MAP_POSITIVE_X+we,0,he,g.width,g.height,0,me,Ue,null)}}else de(g.depthTexture,0);let K=te.__webglTexture,Ae=je(g),B=W?e.TEXTURE_CUBE_MAP_POSITIVE_X+N:e.TEXTURE_2D,pe=g.depthTexture.format===lr?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT;if(g.depthTexture.format===ki)P(g)?o.framebufferTexture2DMultisampleEXT(e.FRAMEBUFFER,pe,B,K,0,Ae):e.framebufferTexture2D(e.FRAMEBUFFER,pe,B,K,0);else if(g.depthTexture.format===lr)P(g)?o.framebufferTexture2DMultisampleEXT(e.FRAMEBUFFER,pe,B,K,0,Ae):e.framebufferTexture2D(e.FRAMEBUFFER,pe,B,K,0);else throw new Error("THREE.WebGLTextures: Unknown depthTexture format.")}function $(y){let g=r.get(y),N=y.isWebGLCubeRenderTarget===!0;if(g.__boundDepthTexture!==y.depthTexture){let W=y.depthTexture;if(g.__depthDisposeCallback&&g.__depthDisposeCallback(),W){let te=()=>{delete g.__boundDepthTexture,delete g.__depthDisposeCallback,W.removeEventListener("dispose",te)};W.addEventListener("dispose",te),g.__depthDisposeCallback=te}g.__boundDepthTexture=W}if(y.depthTexture&&!g.__autoAllocateDepthBuffer)if(N)for(let W=0;W<6;W++)ie(g.__webglFramebuffer[W],y,W);else{let W=y.texture.mipmaps;W&&W.length>0?ie(g.__webglFramebuffer[0],y,0):ie(g.__webglFramebuffer,y,0)}else if(N){g.__webglDepthbuffer=[];for(let W=0;W<6;W++)if(i.bindFramebuffer(e.FRAMEBUFFER,g.__webglFramebuffer[W]),g.__webglDepthbuffer[W]===void 0)g.__webglDepthbuffer[W]=e.createRenderbuffer(),$e(g.__webglDepthbuffer[W],y,!1);else{let te=y.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT,K=g.__webglDepthbuffer[W];e.bindRenderbuffer(e.RENDERBUFFER,K),e.framebufferRenderbuffer(e.FRAMEBUFFER,te,e.RENDERBUFFER,K)}}else{let W=y.texture.mipmaps;if(W&&W.length>0?i.bindFramebuffer(e.FRAMEBUFFER,g.__webglFramebuffer[0]):i.bindFramebuffer(e.FRAMEBUFFER,g.__webglFramebuffer),g.__webglDepthbuffer===void 0)g.__webglDepthbuffer=e.createRenderbuffer(),$e(g.__webglDepthbuffer,y,!1);else{let te=y.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT,K=g.__webglDepthbuffer;e.bindRenderbuffer(e.RENDERBUFFER,K),e.framebufferRenderbuffer(e.FRAMEBUFFER,te,e.RENDERBUFFER,K)}}i.bindFramebuffer(e.FRAMEBUFFER,null)}function ce(y,g,N){let W=r.get(y);g!==void 0&&ge(W.__webglFramebuffer,y,y.texture,e.COLOR_ATTACHMENT0,e.TEXTURE_2D,0),N!==void 0&&$(y)}function Me(y){let g=y.texture,N=r.get(y),W=r.get(g);y.addEventListener("dispose",m);let te=y.textures,K=y.isWebGLCubeRenderTarget===!0,Ae=te.length>1;if(Ae||(W.__webglTexture===void 0&&(W.__webglTexture=e.createTexture()),W.__version=g.version,s.memory.textures++),K){N.__webglFramebuffer=[];for(let B=0;B<6;B++)if(g.mipmaps&&g.mipmaps.length>0){N.__webglFramebuffer[B]=[];for(let pe=0;pe<g.mipmaps.length;pe++)N.__webglFramebuffer[B][pe]=e.createFramebuffer()}else N.__webglFramebuffer[B]=e.createFramebuffer()}else{if(g.mipmaps&&g.mipmaps.length>0){N.__webglFramebuffer=[];for(let B=0;B<g.mipmaps.length;B++)N.__webglFramebuffer[B]=e.createFramebuffer()}else N.__webglFramebuffer=e.createFramebuffer();if(Ae)for(let B=0,pe=te.length;B<pe;B++){let me=r.get(te[B]);me.__webglTexture===void 0&&(me.__webglTexture=e.createTexture(),s.memory.textures++)}if(y.samples>0&&P(y)===!1){N.__webglMultisampledFramebuffer=e.createFramebuffer(),N.__webglColorRenderbuffer=[],i.bindFramebuffer(e.FRAMEBUFFER,N.__webglMultisampledFramebuffer);for(let B=0;B<te.length;B++){let pe=te[B];N.__webglColorRenderbuffer[B]=e.createRenderbuffer(),e.bindRenderbuffer(e.RENDERBUFFER,N.__webglColorRenderbuffer[B]);let me=n.convert(pe.format,pe.colorSpace),Ue=n.convert(pe.type),he=x(pe.internalFormat,me,Ue,pe.normalized,pe.colorSpace,y.isXRRenderTarget===!0),we=je(y);e.renderbufferStorageMultisample(e.RENDERBUFFER,we,he,y.width,y.height),e.framebufferRenderbuffer(e.FRAMEBUFFER,e.COLOR_ATTACHMENT0+B,e.RENDERBUFFER,N.__webglColorRenderbuffer[B])}e.bindRenderbuffer(e.RENDERBUFFER,null),y.depthBuffer&&(N.__webglDepthRenderbuffer=e.createRenderbuffer(),$e(N.__webglDepthRenderbuffer,y,!0)),i.bindFramebuffer(e.FRAMEBUFFER,null)}}if(K){i.bindTexture(e.TEXTURE_CUBE_MAP,W.__webglTexture),Ye(e.TEXTURE_CUBE_MAP,g);for(let B=0;B<6;B++)if(g.mipmaps&&g.mipmaps.length>0)for(let pe=0;pe<g.mipmaps.length;pe++)ge(N.__webglFramebuffer[B][pe],y,g,e.COLOR_ATTACHMENT0,e.TEXTURE_CUBE_MAP_POSITIVE_X+B,pe);else ge(N.__webglFramebuffer[B],y,g,e.COLOR_ATTACHMENT0,e.TEXTURE_CUBE_MAP_POSITIVE_X+B,0);d(g)&&T(e.TEXTURE_CUBE_MAP),i.unbindTexture()}else if(Ae){for(let B=0,pe=te.length;B<pe;B++){let me=te[B],Ue=r.get(me),he=e.TEXTURE_2D;(y.isWebGL3DRenderTarget||y.isWebGLArrayRenderTarget)&&(he=y.isWebGL3DRenderTarget?e.TEXTURE_3D:e.TEXTURE_2D_ARRAY),i.bindTexture(he,Ue.__webglTexture),Ye(he,me),ge(N.__webglFramebuffer,y,me,e.COLOR_ATTACHMENT0+B,he,0),d(me)&&T(he)}i.unbindTexture()}else{let B=e.TEXTURE_2D;if((y.isWebGL3DRenderTarget||y.isWebGLArrayRenderTarget)&&(B=y.isWebGL3DRenderTarget?e.TEXTURE_3D:e.TEXTURE_2D_ARRAY),i.bindTexture(B,W.__webglTexture),Ye(B,g),g.mipmaps&&g.mipmaps.length>0)for(let pe=0;pe<g.mipmaps.length;pe++)ge(N.__webglFramebuffer[pe],y,g,e.COLOR_ATTACHMENT0,B,pe);else ge(N.__webglFramebuffer,y,g,e.COLOR_ATTACHMENT0,B,0);d(g)&&T(B),i.unbindTexture()}y.depthBuffer&&$(y)}function be(y){let g=y.textures;for(let N=0,W=g.length;N<W;N++){let te=g[N];if(d(te)){let K=w(y),Ae=r.get(te).__webglTexture;i.bindTexture(K,Ae),T(K),i.unbindTexture()}}}let De=[],Ge=[];function Oe(y){if(y.samples>0){if(P(y)===!1){let g=y.textures,N=y.width,W=y.height,te=e.COLOR_BUFFER_BIT,K=y.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT,Ae=r.get(y),B=g.length>1;if(B)for(let me=0;me<g.length;me++)i.bindFramebuffer(e.FRAMEBUFFER,Ae.__webglMultisampledFramebuffer),e.framebufferRenderbuffer(e.FRAMEBUFFER,e.COLOR_ATTACHMENT0+me,e.RENDERBUFFER,null),i.bindFramebuffer(e.FRAMEBUFFER,Ae.__webglFramebuffer),e.framebufferTexture2D(e.DRAW_FRAMEBUFFER,e.COLOR_ATTACHMENT0+me,e.TEXTURE_2D,null,0);i.bindFramebuffer(e.READ_FRAMEBUFFER,Ae.__webglMultisampledFramebuffer);let pe=y.texture.mipmaps;pe&&pe.length>0?i.bindFramebuffer(e.DRAW_FRAMEBUFFER,Ae.__webglFramebuffer[0]):i.bindFramebuffer(e.DRAW_FRAMEBUFFER,Ae.__webglFramebuffer);for(let me=0;me<g.length;me++){if(y.resolveDepthBuffer&&(y.depthBuffer&&(te|=e.DEPTH_BUFFER_BIT),y.stencilBuffer&&y.resolveStencilBuffer&&(te|=e.STENCIL_BUFFER_BIT)),B){e.framebufferRenderbuffer(e.READ_FRAMEBUFFER,e.COLOR_ATTACHMENT0,e.RENDERBUFFER,Ae.__webglColorRenderbuffer[me]);let Ue=r.get(g[me]).__webglTexture;e.framebufferTexture2D(e.DRAW_FRAMEBUFFER,e.COLOR_ATTACHMENT0,e.TEXTURE_2D,Ue,0)}e.blitFramebuffer(0,0,N,W,0,0,N,W,te,e.NEAREST),l===!0&&(De.length=0,Ge.length=0,De.push(e.COLOR_ATTACHMENT0+me),y.depthBuffer&&y.storeMultisampledDepthBuffer===!1&&(De.push(K),Ge.push(K),e.invalidateFramebuffer(e.DRAW_FRAMEBUFFER,Ge)),e.invalidateFramebuffer(e.READ_FRAMEBUFFER,De))}if(i.bindFramebuffer(e.READ_FRAMEBUFFER,null),i.bindFramebuffer(e.DRAW_FRAMEBUFFER,null),B)for(let me=0;me<g.length;me++){i.bindFramebuffer(e.FRAMEBUFFER,Ae.__webglMultisampledFramebuffer),e.framebufferRenderbuffer(e.FRAMEBUFFER,e.COLOR_ATTACHMENT0+me,e.RENDERBUFFER,Ae.__webglColorRenderbuffer[me]);let Ue=r.get(g[me]).__webglTexture;i.bindFramebuffer(e.FRAMEBUFFER,Ae.__webglFramebuffer),e.framebufferTexture2D(e.DRAW_FRAMEBUFFER,e.COLOR_ATTACHMENT0+me,e.TEXTURE_2D,Ue,0)}i.bindFramebuffer(e.DRAW_FRAMEBUFFER,Ae.__webglMultisampledFramebuffer)}else if(y.depthBuffer&&y.storeMultisampledDepthBuffer===!1&&l){let g=y.stencilBuffer?e.DEPTH_STENCIL_ATTACHMENT:e.DEPTH_ATTACHMENT;e.invalidateFramebuffer(e.DRAW_FRAMEBUFFER,[g])}}}function je(y){return Math.min(a.maxSamples,y.samples)}function P(y){let g=r.get(y);return y.samples>0&&t.has("WEBGL_multisampled_render_to_texture")===!0&&g.__useRenderToTexture!==!1}function ft(y){let g=s.render.frame;u.get(y)!==g&&(u.set(y,g),y.update())}function tt(y,g){let N=y.colorSpace,W=y.format,te=y.type;return y.isCompressedTexture===!0||y.isVideoTexture===!0||N!==Mn&&N!==Zi&&(dt.getTransfer(N)===_t?(W!==mi||te!==ri)&&Qe("WebGLTextures: sRGB encoded textures have to use RGBAFormat and UnsignedByteType."):Xe("WebGLTextures: Unsupported texture color space:",N)),g}function it(y){return typeof HTMLImageElement<"u"&&y instanceof HTMLImageElement?(h.width=y.naturalWidth||y.width,h.height=y.naturalHeight||y.height):typeof VideoFrame<"u"&&y instanceof VideoFrame?(h.width=y.displayWidth,h.height=y.displayHeight):(h.width=y.width,h.height=y.height),h}this.allocateTextureUnit=Z,this.resetTextureUnits=Q,this.getTextureUnits=D,this.setTextureUnits=O,this.setTexture2D=de,this.setTexture2DArray=X,this.setTexture3D=q,this.setTextureCube=re,this.rebindTextures=ce,this.setupRenderTarget=Me,this.updateRenderTargetMipmap=be,this.updateMultisampleRenderTarget=Oe,this.setupDepthRenderbuffer=$,this.setupFrameBufferTexture=ge,this.useMultisampledRTT=P,this.isReversedDepthBuffer=function(){return i.buffers.depth.getReversed()}}function Ag(e,t){function i(r,a=Zi){let n,s=dt.getTransfer(a);if(r===ri)return e.UNSIGNED_BYTE;if(r===uo)return e.UNSIGNED_SHORT_4_4_4_4;if(r===po)return e.UNSIGNED_SHORT_5_5_5_1;if(r===Kl)return e.UNSIGNED_INT_5_9_9_9_REV;if(r===$l)return e.UNSIGNED_INT_10F_11F_11F_REV;if(r===Jl)return e.BYTE;if(r===Zl)return e.SHORT;if(r===Aa)return e.UNSIGNED_SHORT;if(r===co)return e.INT;if(r===Ci)return e.UNSIGNED_INT;if(r===Ai)return e.FLOAT;if(r===Ri)return e.HALF_FLOAT;if(r===eh)return e.ALPHA;if(r===th)return e.RGB;if(r===mi)return e.RGBA;if(r===ki)return e.DEPTH_COMPONENT;if(r===lr)return e.DEPTH_STENCIL;if(r===fo)return e.RED;if(r===Ao)return e.RED_INTEGER;if(r===ur)return e.RG;if(r===mo)return e.RG_INTEGER;if(r===go)return e.RGBA_INTEGER;if(r===hn||r===cn||r===un||r===dn)if(s===_t)if(n=t.get("WEBGL_compressed_texture_s3tc_srgb"),n!==null){if(r===hn)return n.COMPRESSED_SRGB_S3TC_DXT1_EXT;if(r===cn)return n.COMPRESSED_SRGB_ALPHA_S3TC_DXT1_EXT;if(r===un)return n.COMPRESSED_SRGB_ALPHA_S3TC_DXT3_EXT;if(r===dn)return n.COMPRESSED_SRGB_ALPHA_S3TC_DXT5_EXT}else return null;else if(n=t.get("WEBGL_compressed_texture_s3tc"),n!==null){if(r===hn)return n.COMPRESSED_RGB_S3TC_DXT1_EXT;if(r===cn)return n.COMPRESSED_RGBA_S3TC_DXT1_EXT;if(r===un)return n.COMPRESSED_RGBA_S3TC_DXT3_EXT;if(r===dn)return n.COMPRESSED_RGBA_S3TC_DXT5_EXT}else return null;if(r===Ss||r===ys||r===Es||r===Ts)if(n=t.get("WEBGL_compressed_texture_pvrtc"),n!==null){if(r===Ss)return n.COMPRESSED_RGB_PVRTC_4BPPV1_IMG;if(r===ys)return n.COMPRESSED_RGB_PVRTC_2BPPV1_IMG;if(r===Es)return n.COMPRESSED_RGBA_PVRTC_4BPPV1_IMG;if(r===Ts)return n.COMPRESSED_RGBA_PVRTC_2BPPV1_IMG}else return null;if(r===bs||r===ws||r===Cs||r===Rs||r===Ps||r===gn||r===Ds)if(n=t.get("WEBGL_compressed_texture_etc"),n!==null){if(r===bs||r===ws)return s===_t?n.COMPRESSED_SRGB8_ETC2:n.COMPRESSED_RGB8_ETC2;if(r===Cs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ETC2_EAC:n.COMPRESSED_RGBA8_ETC2_EAC;if(r===Rs)return n.COMPRESSED_R11_EAC;if(r===Ps)return n.COMPRESSED_SIGNED_R11_EAC;if(r===gn)return n.COMPRESSED_RG11_EAC;if(r===Ds)return n.COMPRESSED_SIGNED_RG11_EAC}else return null;if(r===Ls||r===Is||r===Ns||r===Us||r===Bs||r===Fs||r===Os||r===zs||r===Hs||r===Gs||r===Vs||r===ks||r===Ws||r===Qs)if(n=t.get("WEBGL_compressed_texture_astc"),n!==null){if(r===Ls)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_4x4_KHR:n.COMPRESSED_RGBA_ASTC_4x4_KHR;if(r===Is)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_5x4_KHR:n.COMPRESSED_RGBA_ASTC_5x4_KHR;if(r===Ns)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_5x5_KHR:n.COMPRESSED_RGBA_ASTC_5x5_KHR;if(r===Us)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_6x5_KHR:n.COMPRESSED_RGBA_ASTC_6x5_KHR;if(r===Bs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_6x6_KHR:n.COMPRESSED_RGBA_ASTC_6x6_KHR;if(r===Fs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_8x5_KHR:n.COMPRESSED_RGBA_ASTC_8x5_KHR;if(r===Os)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_8x6_KHR:n.COMPRESSED_RGBA_ASTC_8x6_KHR;if(r===zs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_8x8_KHR:n.COMPRESSED_RGBA_ASTC_8x8_KHR;if(r===Hs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_10x5_KHR:n.COMPRESSED_RGBA_ASTC_10x5_KHR;if(r===Gs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_10x6_KHR:n.COMPRESSED_RGBA_ASTC_10x6_KHR;if(r===Vs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_10x8_KHR:n.COMPRESSED_RGBA_ASTC_10x8_KHR;if(r===ks)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_10x10_KHR:n.COMPRESSED_RGBA_ASTC_10x10_KHR;if(r===Ws)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_12x10_KHR:n.COMPRESSED_RGBA_ASTC_12x10_KHR;if(r===Qs)return s===_t?n.COMPRESSED_SRGB8_ALPHA8_ASTC_12x12_KHR:n.COMPRESSED_RGBA_ASTC_12x12_KHR}else return null;if(r===Xs||r===js||r===Ys)if(n=t.get("EXT_texture_compression_bptc"),n!==null){if(r===Xs)return s===_t?n.COMPRESSED_SRGB_ALPHA_BPTC_UNORM_EXT:n.COMPRESSED_RGBA_BPTC_UNORM_EXT;if(r===js)return n.COMPRESSED_RGB_BPTC_SIGNED_FLOAT_EXT;if(r===Ys)return n.COMPRESSED_RGB_BPTC_UNSIGNED_FLOAT_EXT}else return null;if(r===qs||r===Js||r===vn||r===Zs)if(n=t.get("EXT_texture_compression_rgtc"),n!==null){if(r===qs)return n.COMPRESSED_RED_RGTC1_EXT;if(r===Js)return n.COMPRESSED_SIGNED_RED_RGTC1_EXT;if(r===vn)return n.COMPRESSED_RED_GREEN_RGTC2_EXT;if(r===Zs)return n.COMPRESSED_SIGNED_RED_GREEN_RGTC2_EXT}else return null;return r===ma?e.UNSIGNED_INT_24_8:e[r]!==void 0?e[r]:null}return{convert:i}}var mg=`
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

}`,vg=class{constructor(){this.texture=null,this.mesh=null,this.depthNear=0,this.depthFar=0}init(e,t){if(this.texture===null){let i=new _h(e.texture);(e.depthNear!==t.depthNear||e.depthFar!==t.depthFar)&&(this.depthNear=e.depthNear,this.depthFar=e.depthFar),this.texture=i}}getMesh(e){if(this.texture!==null&&this.mesh===null){let t=e.cameras[0].viewport,i=new Pi({vertexShader:mg,fragmentShader:gg,uniforms:{depthColor:{value:this.texture},depthWidth:{value:t.z},depthHeight:{value:t.w}}});this.mesh=new It(new En(20,20),i)}return this.mesh}reset(){this.texture=null,this.mesh=null}getDepthTexture(){return this.texture}},_g=class extends pr{constructor(e,t){super();let i=this,r=null,a=1,n=null,s="local-floor",o=1,l=null,h=null,u=null,p=null,c=null,f=null,_=typeof XRWebGLBinding<"u",M=new vg,A={},d=t.getContextAttributes(),T=null,w=null,x=[],E=[],b=new _e,C=null,m=null,S=new ii;S.viewport=new Dt;let z=new ii;z.viewport=new Dt;let L=[S,z],I=new md,Q=null,D=null;this.cameraAutoUpdate=!0,this.enabled=!1,this.isPresenting=!1,this.getController=function(j){let ae=x[j];return ae===void 0&&(ae=new Gn,x[j]=ae),ae.getTargetRaySpace()},this.getControllerGrip=function(j){let ae=x[j];return ae===void 0&&(ae=new Gn,x[j]=ae),ae.getGripSpace()},this.getHand=function(j){let ae=x[j];return ae===void 0&&(ae=new Gn,x[j]=ae),ae.getHandSpace()};function O(j){let ae=E.indexOf(j.inputSource);if(ae===-1)return;let J=x[ae];J!==void 0&&(J.update(j.inputSource,j.frame,l||n),J.dispatchEvent({type:j.type,data:j.inputSource}))}function Z(){r.removeEventListener("select",O),r.removeEventListener("selectstart",O),r.removeEventListener("selectend",O),r.removeEventListener("squeeze",O),r.removeEventListener("squeezestart",O),r.removeEventListener("squeezeend",O),r.removeEventListener("end",Z),r.removeEventListener("inputsourceschange",k);for(let j=0;j<x.length;j++){let ae=E[j];ae!==null&&(E[j]=null,x[j].disconnect(ae))}Q=null,D=null,M.reset();for(let j in A)delete A[j];if(e.setRenderTarget(T),c=null,p=null,u=null,r=null,w=null,Ye.stop(),i.isPresenting=!1,e.setPixelRatio(C),e.setSize(b.width,b.height,!1),m!==null){let j=m.camera;j.fov=m.fov,j.zoom=m.zoom,j.updateProjectionMatrix(),m=null}i.dispatchEvent({type:"sessionend"})}this.setFramebufferScaleFactor=function(j){a=j,i.isPresenting===!0&&Qe("WebXRManager: Cannot change framebuffer scale while presenting.")},this.setReferenceSpaceType=function(j){s=j,i.isPresenting===!0&&Qe("WebXRManager: Cannot change reference space type while presenting.")},this.getReferenceSpace=function(){return l||n},this.setReferenceSpace=function(j){l=j},this.getBaseLayer=function(){return p!==null?p:c},this.getBinding=function(){return u===null&&_&&(u=new XRWebGLBinding(r,t)),u},this.getFrame=function(){return f},this.getSession=function(){return r},this.setSession=async function(j){if(r=j,r!==null){if(T=e.getRenderTarget(),r.addEventListener("select",O),r.addEventListener("selectstart",O),r.addEventListener("selectend",O),r.addEventListener("squeeze",O),r.addEventListener("squeezestart",O),r.addEventListener("squeezeend",O),r.addEventListener("end",Z),r.addEventListener("inputsourceschange",k),d.xrCompatible!==!0&&await t.makeXRCompatible(),C=e.getPixelRatio(),e.getSize(b),_&&"createProjectionLayer"in XRWebGLBinding.prototype){let ae=null,J=null,Te=null;d.depth&&(Te=d.stencil?t.DEPTH24_STENCIL8:t.DEPTH_COMPONENT24,ae=d.stencil?lr:ki,J=d.stencil?ma:Ci);let Fe={colorFormat:t.RGBA8,depthFormat:Te,scaleFactor:a};u=this.getBinding(),p=u.createProjectionLayer(Fe),r.updateRenderState({layers:[p]}),e.setPixelRatio(1),e.setSize(p.textureWidth,p.textureHeight,!1),w=new vi(p.textureWidth,p.textureHeight,{format:mi,type:ri,depthTexture:new _a(p.textureWidth,p.textureHeight,J,void 0,void 0,void 0,void 0,void 0,void 0,ae),stencilBuffer:d.stencil,colorSpace:e.outputColorSpace,samples:d.antialias?4:0,resolveDepthBuffer:p.ignoreDepthValues===!1,resolveStencilBuffer:p.ignoreDepthValues===!1,storeMultisampledDepthBuffer:p.ignoreDepthValues===!1,storeMultisampledStencilBuffer:p.ignoreDepthValues===!1})}else{let ae={antialias:d.antialias,alpha:!0,depth:d.depth,stencil:d.stencil,framebufferScaleFactor:a};c=new XRWebGLLayer(r,t,ae),r.updateRenderState({baseLayer:c}),e.setPixelRatio(1),e.setSize(c.framebufferWidth,c.framebufferHeight,!1),w=new vi(c.framebufferWidth,c.framebufferHeight,{format:mi,type:ri,colorSpace:e.outputColorSpace,stencilBuffer:d.stencil,resolveDepthBuffer:c.ignoreDepthValues===!1,resolveStencilBuffer:c.ignoreDepthValues===!1,storeMultisampledDepthBuffer:c.ignoreDepthValues===!1,storeMultisampledStencilBuffer:c.ignoreDepthValues===!1})}w.isXRRenderTarget=!0,this.setFoveation(o),l=null,n=await r.requestReferenceSpace(s),Ye.setContext(r),Ye.start(),i.isPresenting=!0,i.dispatchEvent({type:"sessionstart"})}},this.getEnvironmentBlendMode=function(){if(r!==null)return r.environmentBlendMode},this.getDepthTexture=function(){return M.getDepthTexture()};function k(j){for(let ae=0;ae<j.removed.length;ae++){let J=j.removed[ae],Te=E.indexOf(J);Te>=0&&(E[Te]=null,x[Te].disconnect(J))}for(let ae=0;ae<j.added.length;ae++){let J=j.added[ae],Te=E.indexOf(J);if(Te===-1){for(let ge=0;ge<x.length;ge++)if(ge>=E.length){E.push(J),Te=ge;break}else if(E[ge]===null){E[ge]=J,Te=ge;break}if(Te===-1)break}let Fe=x[Te];Fe&&Fe.connect(J)}}let de=new F,X=new F;function q(j,ae,J){de.setFromMatrixPosition(ae.matrixWorld),X.setFromMatrixPosition(J.matrixWorld);let Te=de.distanceTo(X),Fe=ae.projectionMatrix.elements,ge=J.projectionMatrix.elements,$e=Fe[14]/(Fe[10]-1),ie=Fe[14]/(Fe[10]+1),$=(Fe[9]+1)/Fe[5],ce=(Fe[9]-1)/Fe[5],Me=(Fe[8]-1)/Fe[0],be=(ge[8]+1)/ge[0],De=$e*Me,Ge=$e*be,Oe=Te/(-Me+be),je=Oe*-Me;if(ae.matrixWorld.decompose(j.position,j.quaternion,j.scale),j.translateX(je),j.translateZ(Oe),j.matrixWorld.compose(j.position,j.quaternion,j.scale),j.matrixWorldInverse.copy(j.matrixWorld).invert(),Fe[10]===-1)j.projectionMatrix.copy(ae.projectionMatrix),j.projectionMatrixInverse.copy(ae.projectionMatrixInverse);else{let P=$e+Oe,ft=ie+Oe,tt=De-je,it=Ge+(Te-je),y=$*ie/ft*P,g=ce*ie/ft*P;j.projectionMatrix.makePerspective(tt,it,y,g,P,ft),j.projectionMatrixInverse.copy(j.projectionMatrix).invert()}}function re(j,ae){ae===null?j.matrixWorld.copy(j.matrix):j.matrixWorld.multiplyMatrices(ae.matrixWorld,j.matrix),j.matrixWorldInverse.copy(j.matrixWorld).invert()}this.updateCamera=function(j){if(r===null)return;let ae=j.near,J=j.far;M.texture!==null&&(M.depthNear>0&&(ae=M.depthNear),M.depthFar>0&&(J=M.depthFar)),I.near=z.near=S.near=ae,I.far=z.far=S.far=J,(Q!==I.near||D!==I.far)&&(r.updateRenderState({depthNear:I.near,depthFar:I.far}),Q=I.near,D=I.far),I.layers.mask=j.layers.mask|6,S.layers.mask=I.layers.mask&-5,z.layers.mask=I.layers.mask&-3;let Te=j.parent,Fe=I.cameras;re(I,Te);for(let ge=0;ge<Fe.length;ge++)re(Fe[ge],Te);Fe.length===2?q(I,S,z):I.projectionMatrix.copy(S.projectionMatrix),m===null&&j.isPerspectiveCamera&&(m={camera:j,fov:j.fov,zoom:j.zoom}),ke(j,I,Te)};function ke(j,ae,J){J===null?j.matrix.copy(ae.matrixWorld):(j.matrix.copy(J.matrixWorld),j.matrix.invert(),j.matrix.multiply(ae.matrixWorld)),j.matrix.decompose(j.position,j.quaternion,j.scale),j.updateMatrixWorld(!0),j.projectionMatrix.copy(ae.projectionMatrix),j.projectionMatrixInverse.copy(ae.projectionMatrixInverse),j.isPerspectiveCamera&&(j.fov=eo*2*Math.atan(1/j.projectionMatrix.elements[5]),j.zoom=1)}this.getCamera=function(){return I},this.getFoveation=function(){if(!(p===null&&c===null))return o},this.setFoveation=function(j){o=j,p!==null&&(p.fixedFoveation=j),c!==null&&c.fixedFoveation!==void 0&&(c.fixedFoveation=j)},this.hasDepthSensing=function(){return M.texture!==null},this.getDepthSensingMesh=function(){return M.getMesh(I)},this.getCameraTexture=function(j){return A[j]};let Ne=null;function mt(j,ae){if(h=ae.getViewerPose(l||n),f=ae,h!==null){let J=h.views;c!==null&&(e.setRenderTargetFramebuffer(w,c.framebuffer),e.setRenderTarget(w));let Te=!1;J.length!==I.cameras.length&&(I.cameras.length=0,Te=!0);for(let ge=0;ge<J.length;ge++){let $e=J[ge],ie=null;if(c!==null)ie=c.getViewport($e);else{let ce=u.getViewSubImage(p,$e);ie=ce.viewport,ge===0&&(e.setRenderTargetTextures(w,ce.colorTexture,ce.depthStencilTexture),e.setRenderTarget(w))}let $=L[ge];$===void 0&&($=new ii,$.layers.enable(ge),$.viewport=new Dt,L[ge]=$),$.matrix.fromArray($e.transform.matrix),$.matrix.decompose($.position,$.quaternion,$.scale),$.projectionMatrix.fromArray($e.projectionMatrix),$.projectionMatrixInverse.copy($.projectionMatrix).invert(),$.viewport.set(ie.x,ie.y,ie.width,ie.height),ge===0&&(I.matrix.copy($.matrix),I.matrix.decompose(I.position,I.quaternion,I.scale)),Te===!0&&I.cameras.push($)}let Fe=r.enabledFeatures;if(Fe&&Fe.includes("depth-sensing")&&r.depthUsage=="gpu-optimized"&&_){u=i.getBinding();let ge=u.getDepthInformation(J[0]);ge&&ge.isValid&&ge.texture&&M.init(ge,r.renderState)}if(Fe&&Fe.includes("camera-access")&&_){e.state.unbindTexture(),u=i.getBinding();for(let ge=0;ge<J.length;ge++){let $e=J[ge].camera;if($e){let ie=A[$e];ie||(ie=new _h,A[$e]=ie);let $=u.getCameraImage($e);ie.sourceTexture=$}}}}for(let J=0;J<x.length;J++){let Te=E[J],Fe=x[J];Te!==null&&Fe!==void 0&&Fe.update(Te,ae,l||n)}Ne&&Ne(j,ae),ae.detectedPlanes&&i.dispatchEvent({type:"planesdetected",data:ae}),f=null}let Ye=new Vh;Ye.setAnimationLoop(mt),this.setAnimationLoop=function(j){Ne=j},this.dispose=function(){}}},Mg=new xt,qh=new et;qh.set(-1,0,0,0,1,0,0,0,1);function xg(e,t){function i(A,d){A.matrixAutoUpdate===!0&&A.updateMatrix(),d.value.copy(A.matrix)}function r(A,d){d.color.getRGB(A.fogColor.value,Fh(e)),d.isFog?(A.fogNear.value=d.near,A.fogFar.value=d.far):d.isFogExp2&&(A.fogDensity.value=d.density)}function a(A,d,T,w,x){d.isNodeMaterial?d.uniformsNeedUpdate=!1:d.isMeshBasicMaterial?n(A,d):d.isMeshLambertMaterial?(n(A,d),d.envMap&&(A.envMapIntensity.value=d.envMapIntensity)):d.isMeshToonMaterial?(n(A,d),p(A,d)):d.isMeshPhongMaterial?(n(A,d),u(A,d),d.envMap&&(A.envMapIntensity.value=d.envMapIntensity)):d.isMeshStandardMaterial?(n(A,d),c(A,d),d.isMeshPhysicalMaterial&&f(A,d,x)):d.isMeshMatcapMaterial?(n(A,d),_(A,d)):d.isMeshDepthMaterial?n(A,d):d.isMeshDistanceMaterial?(n(A,d),M(A,d)):d.isMeshNormalMaterial?n(A,d):d.isLineBasicMaterial?(s(A,d),d.isLineDashedMaterial&&o(A,d)):d.isPointsMaterial?l(A,d,T,w):d.isSpriteMaterial?h(A,d):d.isShadowMaterial?(A.color.value.copy(d.color),A.opacity.value=d.opacity):d.isShaderMaterial&&(d.uniformsNeedUpdate=!1)}function n(A,d){A.opacity.value=d.opacity,d.color&&A.diffuse.value.copy(d.color),d.emissive&&A.emissive.value.copy(d.emissive).multiplyScalar(d.emissiveIntensity),d.map&&(A.map.value=d.map,i(d.map,A.mapTransform)),d.alphaMap&&(A.alphaMap.value=d.alphaMap,i(d.alphaMap,A.alphaMapTransform)),d.bumpMap&&(A.bumpMap.value=d.bumpMap,i(d.bumpMap,A.bumpMapTransform),A.bumpScale.value=d.bumpScale,d.side===Xt&&(A.bumpScale.value*=-1)),d.normalMap&&(A.normalMap.value=d.normalMap,i(d.normalMap,A.normalMapTransform),A.normalScale.value.copy(d.normalScale),d.side===Xt&&A.normalScale.value.negate()),d.displacementMap&&(A.displacementMap.value=d.displacementMap,i(d.displacementMap,A.displacementMapTransform),A.displacementScale.value=d.displacementScale,A.displacementBias.value=d.displacementBias),d.emissiveMap&&(A.emissiveMap.value=d.emissiveMap,i(d.emissiveMap,A.emissiveMapTransform)),d.specularMap&&(A.specularMap.value=d.specularMap,i(d.specularMap,A.specularMapTransform)),d.alphaTest>0&&(A.alphaTest.value=d.alphaTest);let T=t.get(d),w=T.envMap,x=T.envMapRotation;w&&(A.envMap.value=w,A.envMapRotation.value.setFromMatrix4(Mg.makeRotationFromEuler(x)).transpose(),w.isCubeTexture&&w.isRenderTargetTexture===!1&&A.envMapRotation.value.premultiply(qh),A.reflectivity.value=d.reflectivity,A.ior.value=d.ior,A.refractionRatio.value=d.refractionRatio),d.lightMap&&(A.lightMap.value=d.lightMap,A.lightMapIntensity.value=d.lightMapIntensity,i(d.lightMap,A.lightMapTransform)),d.aoMap&&(A.aoMap.value=d.aoMap,A.aoMapIntensity.value=d.aoMapIntensity,i(d.aoMap,A.aoMapTransform))}function s(A,d){A.diffuse.value.copy(d.color),A.opacity.value=d.opacity,d.map&&(A.map.value=d.map,i(d.map,A.mapTransform))}function o(A,d){A.dashSize.value=d.dashSize,A.totalSize.value=d.dashSize+d.gapSize,A.scale.value=d.scale}function l(A,d,T,w){A.diffuse.value.copy(d.color),A.opacity.value=d.opacity,A.size.value=d.size*T,A.scale.value=w*.5,d.map&&(A.map.value=d.map,i(d.map,A.uvTransform)),d.alphaMap&&(A.alphaMap.value=d.alphaMap,i(d.alphaMap,A.alphaMapTransform)),d.alphaTest>0&&(A.alphaTest.value=d.alphaTest)}function h(A,d){A.diffuse.value.copy(d.color),A.opacity.value=d.opacity,A.rotation.value=d.rotation,d.map&&(A.map.value=d.map,i(d.map,A.mapTransform)),d.alphaMap&&(A.alphaMap.value=d.alphaMap,i(d.alphaMap,A.alphaMapTransform)),d.alphaTest>0&&(A.alphaTest.value=d.alphaTest)}function u(A,d){A.specular.value.copy(d.specular),A.shininess.value=Math.max(d.shininess,1e-4)}function p(A,d){d.gradientMap&&(A.gradientMap.value=d.gradientMap)}function c(A,d){A.metalness.value=d.metalness,d.metalnessMap&&(A.metalnessMap.value=d.metalnessMap,i(d.metalnessMap,A.metalnessMapTransform)),A.roughness.value=d.roughness,d.roughnessMap&&(A.roughnessMap.value=d.roughnessMap,i(d.roughnessMap,A.roughnessMapTransform)),d.envMap&&(A.envMapIntensity.value=d.envMapIntensity)}function f(A,d,T){A.ior.value=d.ior,d.sheen>0&&(A.sheenColor.value.copy(d.sheenColor).multiplyScalar(d.sheen),A.sheenRoughness.value=d.sheenRoughness,d.sheenColorMap&&(A.sheenColorMap.value=d.sheenColorMap,i(d.sheenColorMap,A.sheenColorMapTransform)),d.sheenRoughnessMap&&(A.sheenRoughnessMap.value=d.sheenRoughnessMap,i(d.sheenRoughnessMap,A.sheenRoughnessMapTransform))),d.clearcoat>0&&(A.clearcoat.value=d.clearcoat,A.clearcoatRoughness.value=d.clearcoatRoughness,d.clearcoatMap&&(A.clearcoatMap.value=d.clearcoatMap,i(d.clearcoatMap,A.clearcoatMapTransform)),d.clearcoatRoughnessMap&&(A.clearcoatRoughnessMap.value=d.clearcoatRoughnessMap,i(d.clearcoatRoughnessMap,A.clearcoatRoughnessMapTransform)),d.clearcoatNormalMap&&(A.clearcoatNormalMap.value=d.clearcoatNormalMap,i(d.clearcoatNormalMap,A.clearcoatNormalMapTransform),A.clearcoatNormalScale.value.copy(d.clearcoatNormalScale),d.side===Xt&&A.clearcoatNormalScale.value.negate())),d.dispersion>0&&(A.dispersion.value=d.dispersion),d.retroreflectivity>0&&(A.retroreflectivity.value=d.retroreflectivity),d.iridescence>0&&(A.iridescence.value=d.iridescence,A.iridescenceIOR.value=d.iridescenceIOR,A.iridescenceThicknessMinimum.value=d.iridescenceThicknessRange[0],A.iridescenceThicknessMaximum.value=d.iridescenceThicknessRange[1],d.iridescenceMap&&(A.iridescenceMap.value=d.iridescenceMap,i(d.iridescenceMap,A.iridescenceMapTransform)),d.iridescenceThicknessMap&&(A.iridescenceThicknessMap.value=d.iridescenceThicknessMap,i(d.iridescenceThicknessMap,A.iridescenceThicknessMapTransform))),d.transmission>0&&(A.transmission.value=d.transmission,A.transmissionSamplerMap.value=T.texture,A.transmissionSamplerSize.value.set(T.width,T.height),d.transmissionMap&&(A.transmissionMap.value=d.transmissionMap,i(d.transmissionMap,A.transmissionMapTransform)),A.thickness.value=d.thickness,d.thicknessMap&&(A.thicknessMap.value=d.thicknessMap,i(d.thicknessMap,A.thicknessMapTransform)),A.attenuationDistance.value=d.attenuationDistance,A.attenuationColor.value.copy(d.attenuationColor)),d.anisotropy>0&&(A.anisotropyVector.value.set(d.anisotropy*Math.cos(d.anisotropyRotation),d.anisotropy*Math.sin(d.anisotropyRotation)),d.anisotropyMap&&(A.anisotropyMap.value=d.anisotropyMap,i(d.anisotropyMap,A.anisotropyMapTransform))),A.specularIntensity.value=d.specularIntensity,A.specularColor.value.copy(d.specularColor),d.specularColorMap&&(A.specularColorMap.value=d.specularColorMap,i(d.specularColorMap,A.specularColorMapTransform)),d.specularIntensityMap&&(A.specularIntensityMap.value=d.specularIntensityMap,i(d.specularIntensityMap,A.specularIntensityMapTransform))}function _(A,d){d.matcap&&(A.matcap.value=d.matcap)}function M(A,d){let T=t.get(d).light;A.referencePosition.value.setFromMatrixPosition(T.matrixWorld),A.nearDistance.value=T.shadow.camera.near,A.farDistance.value=T.shadow.camera.far}return{refreshFogUniforms:r,refreshMaterialUniforms:a}}function Sg(e,t,i,r){let a={},n={},s=[],o=e.getParameter(e.MAX_UNIFORM_BUFFER_BINDINGS);function l(x,E){let b=E.program;r.uniformBlockBinding(x,b)}function h(x,E){let b=a[x.id];b===void 0&&(A(x),b=u(x),a[x.id]=b,x.addEventListener("dispose",T));let C=E.program;r.updateUBOMapping(x,C);let m=t.render.frame;n[x.id]!==m&&(c(x),n[x.id]=m)}function u(x){let E=p();x.__bindingPointIndex=E;let b=e.createBuffer(),C=x.__size,m=x.usage;return e.bindBuffer(e.UNIFORM_BUFFER,b),e.bufferData(e.UNIFORM_BUFFER,C,m),e.bindBuffer(e.UNIFORM_BUFFER,null),e.bindBufferBase(e.UNIFORM_BUFFER,E,b),b}function p(){for(let x=0;x<o;x++)if(s.indexOf(x)===-1)return s.push(x),x;return Xe("WebGLRenderer: Maximum number of simultaneously usable uniforms groups reached."),0}function c(x){let E=a[x.id],b=x.uniforms,C=x.__cache;e.bindBuffer(e.UNIFORM_BUFFER,E);for(let m=0,S=b.length;m<S;m++){let z=b[m];if(Array.isArray(z))for(let L=0,I=z.length;L<I;L++)f(z[L],m,L,C);else f(z,m,0,C)}e.bindBuffer(e.UNIFORM_BUFFER,null)}function f(x,E,b,C){if(M(x,E,b,C)===!0){let m=x.__offset,S=x.value;if(Array.isArray(S)){let z=0;for(let L=0;L<S.length;L++){let I=S[L],Q=d(I);_(I,x.__data,z),typeof I!="number"&&typeof I!="boolean"&&!I.isMatrix3&&!ArrayBuffer.isView(I)&&(z+=Q.storage/Float32Array.BYTES_PER_ELEMENT)}}else _(S,x.__data,0);e.bufferSubData(e.UNIFORM_BUFFER,m,x.__data)}}function _(x,E,b){typeof x=="number"||typeof x=="boolean"?E[0]=x:x.isMatrix3?(E[0]=x.elements[0],E[1]=x.elements[1],E[2]=x.elements[2],E[3]=0,E[4]=x.elements[3],E[5]=x.elements[4],E[6]=x.elements[5],E[7]=0,E[8]=x.elements[6],E[9]=x.elements[7],E[10]=x.elements[8],E[11]=0):ArrayBuffer.isView(x)?E.set(new x.constructor(x.buffer,x.byteOffset,E.length)):x.toArray(E,b)}function M(x,E,b,C){let m=x.value,S=E+"_"+b;if(C[S]===void 0)return typeof m=="number"||typeof m=="boolean"?C[S]=m:ArrayBuffer.isView(m)?C[S]=m.slice():C[S]=m.clone(),!0;{let z=C[S];if(typeof m=="number"||typeof m=="boolean"){if(z!==m)return C[S]=m,!0}else{if(ArrayBuffer.isView(m))return!0;if(z.equals(m)===!1)return z.copy(m),!0}}return!1}function A(x){let E=x.uniforms,b=0,C=16;for(let S=0,z=E.length;S<z;S++){let L=Array.isArray(E[S])?E[S]:[E[S]];for(let I=0,Q=L.length;I<Q;I++){let D=L[I],O=Array.isArray(D.value)?D.value:[D.value];for(let Z=0,k=O.length;Z<k;Z++){let de=O[Z],X=d(de),q=b%C,re=q%X.boundary,ke=q+re;b+=re,ke!==0&&C-ke<X.storage&&(b+=C-ke),D.__data=new Float32Array(X.storage/Float32Array.BYTES_PER_ELEMENT),D.__offset=b,b+=X.storage}}}let m=b%C;return m>0&&(b+=C-m),x.__size=b,x.__cache={},this}function d(x){let E={boundary:0,storage:0};return typeof x=="number"||typeof x=="boolean"?(E.boundary=4,E.storage=4):x.isVector2?(E.boundary=8,E.storage=8):x.isVector3||x.isColor?(E.boundary=16,E.storage=12):x.isVector4?(E.boundary=16,E.storage=16):x.isMatrix3?(E.boundary=48,E.storage=48):x.isMatrix4?(E.boundary=64,E.storage=64):x.isTexture?Qe("WebGLRenderer: Texture samplers can not be part of an uniforms group."):ArrayBuffer.isView(x)?(E.boundary=16,E.storage=x.byteLength):Qe("WebGLRenderer: Unsupported uniform value type.",x),E}function T(x){let E=x.target;E.removeEventListener("dispose",T);let b=s.indexOf(E.__bindingPointIndex);s.splice(b,1),e.deleteBuffer(a[E.id]),delete a[E.id],delete n[E.id]}function w(){for(let x in a)e.deleteBuffer(a[x]);s=[],a={},n={}}return{bind:l,update:h,dispose:w}}var yg=new Uint16Array([12469,15057,12620,14925,13266,14620,13807,14376,14323,13990,14545,13625,14713,13328,14840,12882,14931,12528,14996,12233,15039,11829,15066,11525,15080,11295,15085,10976,15082,10705,15073,10495,13880,14564,13898,14542,13977,14430,14158,14124,14393,13732,14556,13410,14702,12996,14814,12596,14891,12291,14937,11834,14957,11489,14958,11194,14943,10803,14921,10506,14893,10278,14858,9960,14484,14039,14487,14025,14499,13941,14524,13740,14574,13468,14654,13106,14743,12678,14818,12344,14867,11893,14889,11509,14893,11180,14881,10751,14852,10428,14812,10128,14765,9754,14712,9466,14764,13480,14764,13475,14766,13440,14766,13347,14769,13070,14786,12713,14816,12387,14844,11957,14860,11549,14868,11215,14855,10751,14825,10403,14782,10044,14729,9651,14666,9352,14599,9029,14967,12835,14966,12831,14963,12804,14954,12723,14936,12564,14917,12347,14900,11958,14886,11569,14878,11247,14859,10765,14828,10401,14784,10011,14727,9600,14660,9289,14586,8893,14508,8533,15111,12234,15110,12234,15104,12216,15092,12156,15067,12010,15028,11776,14981,11500,14942,11205,14902,10752,14861,10393,14812,9991,14752,9570,14682,9252,14603,8808,14519,8445,14431,8145,15209,11449,15208,11451,15202,11451,15190,11438,15163,11384,15117,11274,15055,10979,14994,10648,14932,10343,14871,9936,14803,9532,14729,9218,14645,8742,14556,8381,14461,8020,14365,7603,15273,10603,15272,10607,15267,10619,15256,10631,15231,10614,15182,10535,15118,10389,15042,10167,14963,9787,14883,9447,14800,9115,14710,8665,14615,8318,14514,7911,14411,7507,14279,7198,15314,9675,15313,9683,15309,9712,15298,9759,15277,9797,15229,9773,15166,9668,15084,9487,14995,9274,14898,8910,14800,8539,14697,8234,14590,7790,14479,7409,14367,7067,14178,6621,15337,8619,15337,8631,15333,8677,15325,8769,15305,8871,15264,8940,15202,8909,15119,8775,15022,8565,14916,8328,14804,8009,14688,7614,14569,7287,14448,6888,14321,6483,14088,6171,15350,7402,15350,7419,15347,7480,15340,7613,15322,7804,15287,7973,15229,8057,15148,8012,15046,7846,14933,7611,14810,7357,14682,7069,14552,6656,14421,6316,14251,5948,14007,5528,15356,5942,15356,5977,15353,6119,15348,6294,15332,6551,15302,6824,15249,7044,15171,7122,15070,7050,14949,6861,14818,6611,14679,6349,14538,6067,14398,5651,14189,5311,13935,4958,15359,4123,15359,4153,15356,4296,15353,4646,15338,5160,15311,5508,15263,5829,15188,6042,15088,6094,14966,6001,14826,5796,14678,5543,14527,5287,14377,4985,14133,4586,13869,4257,15360,1563,15360,1642,15358,2076,15354,2636,15341,3350,15317,4019,15273,4429,15203,4732,15105,4911,14981,4932,14836,4818,14679,4621,14517,4386,14359,4156,14083,3795,13808,3437,15360,122,15360,137,15358,285,15355,636,15344,1274,15322,2177,15281,2765,15215,3223,15120,3451,14995,3569,14846,3567,14681,3466,14511,3305,14344,3121,14037,2800,13753,2467,15360,0,15360,1,15359,21,15355,89,15346,253,15325,479,15287,796,15225,1148,15133,1492,15008,1749,14856,1882,14685,1886,14506,1783,14324,1608,13996,1398,13702,1183]),xi=null;function Eg(){return xi===null&&(xi=new gh(yg,16,16,ur,Ri),xi.name="DFG_LUT",xi.minFilter=Ht,xi.magFilter=Ht,xi.wrapS=Hi,xi.wrapT=Hi,xi.generateMipmaps=!1,xi.needsUpdate=!0),xi}var Tg=class{constructor(e={}){let{canvas:t=Nc(),context:i=null,depth:r=!0,stencil:a=!1,alpha:n=!1,antialias:s=!1,premultipliedAlpha:o=!0,preserveDrawingBuffer:l=!1,powerPreference:h="default",failIfMajorPerformanceCaveat:u=!1,reversedDepthBuffer:p=!1,outputBufferType:c=ri}=e;this.isWebGLRenderer=!0;let f;if(i!==null){if(typeof WebGLRenderingContext<"u"&&i instanceof WebGLRenderingContext)throw new Error("THREE.WebGLRenderer: WebGL 1 is not supported since r163.");f=i.getContextAttributes().alpha}else f=n;let _=c,M=new Set([go,mo,Ao]),A=new Set([ri,Ci,Aa,ma,uo,po]),d=new Uint32Array(4),T=new Int32Array(4),w=new F,x=null,E=null,b=[],C=[],m=null;this.domElement=t,this.debug={checkShaderErrors:!0,diagnostics:{keywords:!1},onShaderError:null},this.autoClear=!0,this.autoClearColor=!0,this.autoClearDepth=!0,this.autoClearStencil=!0,this.sortObjects=!0,this.clippingPlanes=[],this.localClippingEnabled=!1,this.toneMapping=gi,this.toneMappingExposure=1,this.transmissionResolutionScale=1;let S=this,z=!1,L=null,I=null,Q=null,D=null;this._outputColorSpace=ti;let O=0,Z=0,k=null,de=-1,X=null,q=new Dt,re=new Dt,ke=null,Ne=new Ke(0),mt=0,Ye=t.width,j=t.height,ae=1,J=null,Te=null,Fe=new Dt(0,0,Ye,j),ge=new Dt(0,0,Ye,j),$e=!1,ie=new xo,$=!1,ce=!1,Me=new xt,be=new F,De=new Dt,Ge={background:null,fog:null,environment:null,overrideMaterial:null,isScene:!0},Oe=!1;function je(){return k===null?ae:1}let P=i;function ft(v,R){return t.getContext(v,R)}let tt,it,y,g,N,W,te,K,Ae,B,pe,me,Ue,he,we,ze,He,at,U,ee,oe,Pe,Be;try{let v={alpha:!0,depth:r,stencil:a,antialias:s,premultipliedAlpha:o,preserveDrawingBuffer:l,powerPreference:h,failIfMajorPerformanceCaveat:u};if("setAttribute"in t&&t.setAttribute("data-engine","three.js r186"),t.addEventListener("webglcontextlost",We,!1),t.addEventListener("webglcontextrestored",Ct,!1),t.addEventListener("webglcontextcreationerror",ct,!1),P===null){let R="webgl2";if(P=ft(R,v),P===null)throw ft(R)?new Error("THREE.WebGLRenderer: Error creating WebGL context with your selected attributes."):new Error("THREE.WebGLRenderer: Error creating WebGL context.")}se()}catch(v){throw t.removeEventListener("webglcontextlost",We,!1),t.removeEventListener("webglcontextrestored",Ct,!1),t.removeEventListener("webglcontextcreationerror",ct,!1),Xe("WebGLRenderer: "+v.message),v}function se(){tt=new EA(P),tt.init(),oe=new Ag(P,tt),it=new fA(P,tt,e,oe),y=new pg(P,tt),it.reversedDepthBuffer&&p&&y.buffers.depth.setReversed(!0),I=P.createFramebuffer(),Q=P.createFramebuffer(),D=P.createFramebuffer(),g=new wA(P),N=new $m,W=new fg(P,tt,y,N,it,oe,g),te=new yA(S),K=new Cd(P),Pe=new dA(P,K),Ae=new TA(P,K,g,Pe),B=new RA(P,Ae,K,Pe,g),at=new CA(P,it,W),we=new AA(N),pe=new Km(S,te,tt,it,Pe,we),me=new xg(S,N),Ue=new tg,he=new og(tt),He=new uA(S,te,y,B,f,o),ze=new dg(S,B,it),Be=new Sg(P,g,it,y),U=new pA(P,tt,g),ee=new bA(P,tt,g),g.programs=pe.programs,S.capabilities=it,S.extensions=tt,S.properties=N,S.renderLists=Ue,S.shadowMap=ze,S.state=y,S.info=g}_!==ri&&(m=new DA(_,t.width,t.height,s,r,a));let ye=new _g(S,P);this.xr=ye,this.getContext=function(){return P},this.getContextAttributes=function(){return P.getContextAttributes()},this.forceContextLoss=function(){let v=tt.get("WEBGL_lose_context");v&&v.loseContext()},this.forceContextRestore=function(){let v=tt.get("WEBGL_lose_context");v&&v.restoreContext()},this.getPixelRatio=function(){return ae},this.setPixelRatio=function(v){v!==void 0&&(ae=v,this.setSize(Ye,j,!1))},this.getSize=function(v){return v.set(Ye,j)},this.setSize=function(v,R,G=!0){if(ye.isPresenting){Qe("WebGLRenderer: Can't change size while VR device is presenting.");return}Ye=v,j=R,t.width=Math.floor(v*ae),t.height=Math.floor(R*ae),G===!0&&(t.style.width=v+"px",t.style.height=R+"px"),m!==null&&m.setSize(t.width,t.height),this.setViewport(0,0,v,R)},this.getDrawingBufferSize=function(v){return v.set(Ye*ae,j*ae).floor()},this.setDrawingBufferSize=function(v,R,G){Ye=v,j=R,ae=G,t.width=Math.floor(v*G),t.height=Math.floor(R*G),this.setViewport(0,0,v,R)},this.setEffects=function(v){if(_===ri){Xe("WebGLRenderer: setEffects() requires outputBufferType set to HalfFloatType or FloatType.");return}if(v){for(let R=0;R<v.length;R++)if(v[R].isOutputPass===!0){Qe("WebGLRenderer: OutputPass is not needed in setEffects(). Tone mapping and color space conversion are applied automatically.");break}}m.setEffects(v||[])},this.getCurrentViewport=function(v){return v.copy(q)},this.getViewport=function(v){return v.copy(Fe)},this.setViewport=function(v,R,G,V){v.isVector4?Fe.set(v.x,v.y,v.z,v.w):Fe.set(v,R,G,V),y.viewport(q.copy(Fe).multiplyScalar(ae).round())},this.getScissor=function(v){return v.copy(ge)},this.setScissor=function(v,R,G,V){v.isVector4?ge.set(v.x,v.y,v.z,v.w):ge.set(v,R,G,V),y.scissor(re.copy(ge).multiplyScalar(ae).round())},this.getScissorTest=function(){return $e},this.setScissorTest=function(v){y.setScissorTest($e=v)},this.setOpaqueSort=function(v){J=v},this.setTransparentSort=function(v){Te=v},this.getClearColor=function(v){return v.copy(He.getClearColor())},this.setClearColor=function(){He.setClearColor(...arguments)},this.getClearAlpha=function(){return He.getClearAlpha()},this.setClearAlpha=function(){He.setClearAlpha(...arguments)},this.clear=function(v=!0,R=!0,G=!0){let V=0;if(v){let H=!1;if(k!==null){let le=k.texture.format;H=M.has(le)}if(H){let le=k.texture.type,fe=A.has(le),Se=He.getClearColor(),Ee=He.getClearAlpha(),Ve=Se.r,qe=Se.g,ve=Se.b;fe?(d[0]=Ve,d[1]=qe,d[2]=ve,d[3]=Ee,P.clearBufferuiv(P.COLOR,0,d)):(T[0]=Ve,T[1]=qe,T[2]=ve,T[3]=Ee,P.clearBufferiv(P.COLOR,0,T))}else V|=P.COLOR_BUFFER_BIT}R&&(V|=P.DEPTH_BUFFER_BIT,this.state.buffers.depth.setMask(!0)),G&&(V|=P.STENCIL_BUFFER_BIT,this.state.buffers.stencil.setMask(4294967295)),V!==0&&P.clear(V)},this.clearColor=function(){this.clear(!0,!1,!1)},this.clearDepth=function(){this.clear(!1,!0,!1)},this.clearStencil=function(){this.clear(!1,!1,!0)},this.setNodesHandler=function(v){v.setRenderer(this),L=v},this.dispose=function(){t.removeEventListener("webglcontextlost",We,!1),t.removeEventListener("webglcontextrestored",Ct,!1),t.removeEventListener("webglcontextcreationerror",ct,!1),He.dispose(),Ue.dispose(),he.dispose(),N.dispose(),te.dispose(),B.dispose(),Pe.dispose(),Be.dispose(),pe.dispose(),ye.dispose(),ye.removeEventListener("sessionstart",Pa),ye.removeEventListener("sessionend",Xr),Ii.stop()};function We(v){v.preventDefault(),Oo("WebGLRenderer: Context Lost."),z=!0}function Ct(){Oo("WebGLRenderer: Context Restored."),z=!1;let v=g.autoReset,R=ze.enabled,G=ze.autoUpdate,V=ze.needsUpdate,H=ze.type;se(),g.autoReset=v,ze.enabled=R,ze.autoUpdate=G,ze.needsUpdate=V,ze.type=H}function ct(v){Xe("WebGLRenderer: A WebGL context could not be created. Reason: ",v.statusMessage)}function Gt(v){let R=v.target;R.removeEventListener("dispose",Gt),jt(R)}function jt(v){Ra(v),N.remove(v)}function Ra(v){let R=N.get(v).programs;R!==void 0&&(R.forEach(function(G){pe.releaseProgram(G)}),v.isShaderMaterial&&pe.releaseShaderCache(v))}this.renderBufferDirect=function(v,R,G,V,H,le){R===null&&(R=Ge);let fe=H.isMesh&&H.matrixWorld.determinantAffine()<0,Se=bt(v,R,G,V,H);y.setMaterial(V,fe);let Ee=G.index,Ve=1;if(V.wireframe===!0){if(Ee=Ae.getWireframeAttribute(G),Ee===void 0)return;Ve=2}let qe=G.drawRange,ve=G.attributes.position,xe=qe.start*Ve,Ze=(qe.start+qe.count)*Ve;le!==null&&(xe=Math.max(xe,le.start*Ve),Ze=Math.min(Ze,(le.start+le.count)*Ve)),Ee!==null?(xe=Math.max(xe,0),Ze=Math.min(Ze,Ee.count)):ve!=null&&(xe=Math.max(xe,0),Ze=Math.min(Ze,ve.count));let At=Ze-xe;if(At<0||At===1/0)return;Pe.setup(H,V,Se,G,Ee);let pt,ut=U;if(Ee!==null&&(pt=K.get(Ee),ut=ee,ut.setIndex(pt)),H.isMesh)V.wireframe===!0?(y.setLineWidth(V.wireframeLinewidth*je()),ut.setMode(P.LINES)):ut.setMode(P.TRIANGLES);else if(H.isLine){let Mt=V.linewidth;Mt===void 0&&(Mt=1),y.setLineWidth(Mt*je()),H.isLineSegments?ut.setMode(P.LINES):H.isLineLoop?ut.setMode(P.LINE_LOOP):ut.setMode(P.LINE_STRIP)}else H.isPoints?ut.setMode(P.POINTS):H.isSprite&&ut.setMode(P.TRIANGLES);if(H.isBatchedMesh)if(tt.get("WEBGL_multi_draw"))ut.renderMultiDraw(H._multiDrawStarts,H._multiDrawCounts,H._multiDrawCount);else{let Mt=H._multiDrawStarts,Ie=H._multiDrawCounts,Pt=H._multiDrawCount,_i=Ee?K.get(Ee).bytesPerElement:1,kt=N.get(V).currentProgram.getUniforms();for(let Zt=0;Zt<Pt;Zt++)kt.setValue(P,"_gl_DrawID",Zt),ut.render(Mt[Zt]/_i,Ie[Zt])}else if(H.isInstancedMesh)ut.renderInstances(xe,At,H.count);else if(G.isInstancedBufferGeometry){let Mt=G._maxInstanceCount!==void 0?G._maxInstanceCount:1/0,Ie=Math.min(G.instanceCount,Mt);ut.renderInstances(xe,At,Ie)}else ut.render(xe,At)};function Ar(v,R,G,V){L!==null&&v.isNodeMaterial&&L.setObject(V,v),$===!0&&we.setState(v,G,!1),v.transparent===!0&&v.side===zi&&v.forceSinglePass===!1?(v.side=Xt,v.needsUpdate=!0,lt(v,R,V),v.side=hr,v.needsUpdate=!0,lt(v,R,V),v.side=zi):lt(v,R,V)}this.compile=function(v,R,G=null){G===null&&(G=v),L!==null&&L.renderStart(v,R,G),E=he.get(G),E.init(R),C.push(E),G.traverseVisible(function(H){H.isLight&&H.layers.test(R.layers)&&(E.pushLight(H),H.castShadow&&E.pushShadow(H))}),v!==G&&v.traverseVisible(function(H){H.isLight&&H.layers.test(R.layers)&&(E.pushLight(H),H.castShadow&&E.pushShadow(H))}),E.setupLights(),L!==null&&L.updateLights(E.state.lightsArray),ce=this.localClippingEnabled,$=we.init(this.clippingPlanes,ce),$===!0&&we.setGlobalState(this.clippingPlanes,R),L!==null&&ze.render(E.state.shadowsArray,G,R);let V=new Set;return v.traverse(function(H){if(!(H.isMesh||H.isPoints||H.isLine||H.isSprite))return;let le=H.material;if(le)if(Array.isArray(le))for(let fe=0;fe<le.length;fe++){let Se=le[fe];Ar(Se,G,R,H),V.add(Se)}else Ar(le,G,R,H),V.add(le)}),E=C.pop(),L!==null&&L.renderEnd(),V},this.compileAsync=function(v,R,G=null){let V=this.compile(v,R,G);return new Promise(H=>{function le(){if(V.forEach(function(fe){let Se=N.get(fe).currentProgram;(Se===void 0||Se.isReady())&&V.delete(fe)}),V.size===0){H(v);return}setTimeout(le,10)}tt.get("KHR_parallel_shader_compile")!==null?le():setTimeout(le,10)})};let Qr=null;function mr(v){Qr&&Qr(v)}function Pa(){Ii.stop()}function Xr(){Ii.start()}let Ii=new Vh;Ii.setAnimationLoop(mr),typeof self<"u"&&Ii.setContext(self),this.setAnimationLoop=function(v){Qr=v,ye.setAnimationLoop(v),v===null?Ii.stop():Ii.start()},ye.addEventListener("sessionstart",Pa),ye.addEventListener("sessionend",Xr),this.render=function(v,R){if(R!==void 0&&R.isCamera!==!0){Xe("WebGLRenderer.render: camera is not an instance of THREE.Camera.");return}if(z===!0)return;L!==null&&L.renderStart(v,R);let G=ye.enabled===!0&&ye.isPresenting===!0,V=m!==null&&(k===null||G)&&m.begin(S,k);if(v.matrixWorldAutoUpdate===!0&&v.updateMatrixWorld(),R.parent===null&&R.matrixWorldAutoUpdate===!0&&R.updateMatrixWorld(),ye.enabled===!0&&ye.isPresenting===!0&&(m===null||m.isCompositing()===!1)&&(ye.cameraAutoUpdate===!0&&ye.updateCamera(R),R=ye.getCamera()),v.isScene===!0&&v.onBeforeRender(S,v,R,k),E=he.get(v,C.length),E.init(R),E.state.textureUnits=W.getTextureUnits(),C.push(E),Me.multiplyMatrices(R.projectionMatrix,R.matrixWorldInverse),ie.setFromProjectionMatrix(Me,Ti,R.reversedDepth),ce=this.localClippingEnabled,$=we.init(this.clippingPlanes,ce),x=Ue.get(v,b.length),x.init(),b.push(x),ye.enabled===!0&&ye.isPresenting===!0){let le=S.xr.getDepthSensingMesh();le!==null&&Y(le,R,-1/0,S.sortObjects)}Y(v,R,0,S.sortObjects),x.finish(),L!==null&&L.updateLights(E.state.lightsArray),S.sortObjects===!0&&x.sort(J,Te),Oe=ye.enabled===!1||ye.isPresenting===!1||ye.hasDepthSensing()===!1,Oe&&He.addToRenderList(x,v),this.info.render.frame++,this.info.autoReset===!0&&this.info.reset(),$===!0&&we.beginShadows();let H=E.state.shadowsArray;if(ze.render(H,v,R),$===!0&&we.endShadows(),(V&&m.hasRenderPass())===!1){let le=x.opaque,fe=x.transmissive;if(E.setupLights(),R.isArrayCamera){let Se=R.cameras;if(fe.length>0)for(let Ee=0,Ve=Se.length;Ee<Ve;Ee++){let qe=Se[Ee];ue(le,fe,v,qe)}Oe&&He.render(v);for(let Ee=0,Ve=Se.length;Ee<Ve;Ee++){let qe=Se[Ee];ne(x,v,qe,qe.viewport)}}else fe.length>0&&ue(le,fe,v,R),Oe&&He.render(v),ne(x,v,R)}k!==null&&Z===0&&(W.updateMultisampleRenderTarget(k),W.updateRenderTargetMipmap(k)),V&&m.end(S),v.isScene===!0&&v.onAfterRender(S,v,R),Pe.resetDefaultState(),de=-1,X=null,C.pop(),C.length>0?(E=C[C.length-1],W.setTextureUnits(E.state.textureUnits),$===!0&&we.setGlobalState(S.clippingPlanes,E.state.camera)):E=null,b.pop(),b.length>0?x=b[b.length-1]:x=null,L!==null&&L.renderEnd()};function Y(v,R,G,V){if(v.visible===!1)return;if(v.layers.test(R.layers)){if(v.isGroup)G=v.renderOrder;else if(v.isLOD)v.autoUpdate===!0&&v.update(R);else if(v.isLightProbeGrid)E.pushLightProbeGrid(v);else if(v.isLight)E.pushLight(v),v.castShadow&&E.pushShadow(v);else if(v.isSprite){if(!v.frustumCulled||v.intersectsFrustum(ie)){V&&De.setFromMatrixPosition(v.matrixWorld).applyMatrix4(Me);let le=B.update(v),fe=v.material;fe.visible&&x.push(v,le,fe,G,De.z,null,R)}}else if((v.isMesh||v.isLine||v.isPoints)&&(!v.frustumCulled||v.intersectsFrustum(ie))){let le=B.update(v),fe=v.material;if(V&&(v.boundingSphere!==void 0?(v.boundingSphere===null&&v.computeBoundingSphere(),De.copy(v.boundingSphere.center)):(le.boundingSphere===null&&le.computeBoundingSphere(),De.copy(le.boundingSphere.center)),De.applyMatrix4(v.matrixWorld).applyMatrix4(Me)),Array.isArray(fe)){let Se=le.groups;for(let Ee=0,Ve=Se.length;Ee<Ve;Ee++){let qe=Se[Ee],ve=fe[qe.materialIndex];ve&&ve.visible&&x.push(v,le,ve,G,De.z,qe,R)}}else fe.visible&&x.push(v,le,fe,G,De.z,null,R)}}let H=v.children;for(let le=0,fe=H.length;le<fe;le++)Y(H[le],R,G,V)}function ne(v,R,G,V){let{opaque:H,transmissive:le,transparent:fe}=v;E.setupLightsView(G),$===!0&&we.setGlobalState(S.clippingPlanes,G),V&&y.viewport(q.copy(V)),H.length>0&&Ce(H,R,G),le.length>0&&Ce(le,R,G),fe.length>0&&Ce(fe,R,G),y.buffers.depth.setTest(!0),y.buffers.depth.setMask(!0),y.buffers.color.setMask(!0),y.setPolygonOffset(!1)}function ue(v,R,G,V){if((G.isScene===!0?G.overrideMaterial:null)!==null)return;if(E.state.transmissionRenderTarget[V.id]===void 0){let ve=tt.has("EXT_color_buffer_half_float")||tt.has("EXT_color_buffer_float");E.state.transmissionRenderTarget[V.id]=new vi(1,1,{generateMipmaps:!0,type:ve?Ri:ri,minFilter:or,samples:Math.max(4,it.samples),stencilBuffer:a,resolveDepthBuffer:!1,resolveStencilBuffer:!1,storeMultisampledDepthBuffer:!1,storeMultisampledStencilBuffer:!1,colorSpace:dt.workingColorSpace})}let H=E.state.transmissionRenderTarget[V.id],le=V.viewport||q;H.setSize(le.z*S.transmissionResolutionScale,le.w*S.transmissionResolutionScale);let fe=S.getRenderTarget(),Se=S.getActiveCubeFace(),Ee=S.getActiveMipmapLevel();S.setRenderTarget(H),S.getClearColor(Ne),mt=S.getClearAlpha(),mt<1&&S.setClearColor(16777215,.5),S.clear(),Oe&&He.render(G);let Ve=S.toneMapping;S.toneMapping=gi;let qe=V.viewport;if(V.viewport!==void 0&&(V.viewport=void 0),E.setupLightsView(V),$===!0&&we.setGlobalState(S.clippingPlanes,V),Ce(v,G,V),W.updateMultisampleRenderTarget(H),W.updateRenderTargetMipmap(H),tt.has("WEBGL_multisampled_render_to_texture")===!1){let ve=!1;for(let xe=0,Ze=R.length;xe<Ze;xe++){let At=R[xe],{object:pt,geometry:ut,material:Mt,group:Ie}=At;if(Mt.side===zi&&pt.layers.test(V.layers)){let Pt=Mt.side;Mt.side=Xt,Mt.needsUpdate=!0,Le(pt,G,V,ut,Mt,Ie),Mt.side=Pt,Mt.needsUpdate=!0,ve=!0}}ve===!0&&(W.updateMultisampleRenderTarget(H),W.updateRenderTargetMipmap(H))}S.setRenderTarget(fe,Se,Ee),S.setClearColor(Ne,mt),qe!==void 0&&(V.viewport=qe),S.toneMapping=Ve}function Ce(v,R,G){let V=R.isScene===!0?R.overrideMaterial:null;for(let H=0,le=v.length;H<le;H++){let fe=v[H],{object:Se,geometry:Ee,group:Ve}=fe,qe=fe.material;qe.allowOverride===!0&&V!==null&&(qe=V),Se.layers.test(G.layers)&&Le(Se,R,G,Ee,qe,Ve)}}function Le(v,R,G,V,H,le){L!==null&&H.isNodeMaterial&&L.setObject(v,H),v.onBeforeRender(S,R,G,V,H,le),v.modelViewMatrix.multiplyMatrices(G.matrixWorldInverse,v.matrixWorld),v.normalMatrix.getNormalMatrix(v.modelViewMatrix),H.onBeforeRender(S,R,G,V,v,le),H.transparent===!0&&H.side===zi&&H.forceSinglePass===!1?(H.side=Xt,H.needsUpdate=!0,S.renderBufferDirect(G,R,V,H,v,le),H.side=hr,H.needsUpdate=!0,S.renderBufferDirect(G,R,V,H,v,le),H.side=zi):S.renderBufferDirect(G,R,V,H,v,le),v.onAfterRender(S,R,G,V,H,le)}function lt(v,R,G){R.isScene!==!0&&(R=Ge);let V=N.get(v),H=E.state.lights,le=E.state.shadowsArray,fe=H.state.version,Se=pe.getParameters(v,H.state,le,R,G,E.state.lightProbeGridArray),Ee=pe.getProgramCacheKey(Se),Ve=V.programs;V.environment=v.isMeshStandardMaterial||v.isMeshLambertMaterial||v.isMeshPhongMaterial?R.environment:null,V.fog=R.fog;let qe=v.isMeshStandardMaterial||v.isMeshLambertMaterial&&!v.envMap||v.isMeshPhongMaterial&&!v.envMap;V.envMap=te.get(v.envMap||V.environment,qe),V.envMapRotation=V.environment!==null&&v.envMap===null?R.environmentRotation:v.envMapRotation,Ve===void 0&&(v.addEventListener("dispose",Gt),Ve=new Map,V.programs=Ve);let ve=Ve.get(Ee);if(ve!==void 0){if(V.currentProgram===ve&&V.lightsStateVersion===fe)return st(v,Se),ve}else Se.uniforms=pe.getUniforms(v),L!==null&&v.isNodeMaterial&&L.build(v,G,Se),v.onBeforeCompile(Se,S),ve=pe.acquireProgram(Se,Ee),Ve.set(Ee,ve),V.uniforms=Se.uniforms;let xe=V.uniforms;return(!v.isShaderMaterial&&!v.isRawShaderMaterial||v.clipping===!0)&&(xe.clippingPlanes=we.uniform),st(v,Se),V.needsLights=Vt(v),V.lightsStateVersion=fe,V.needsLights&&(xe.ambientLightColor.value=H.state.ambient,xe.lightProbe.value=H.state.probe,xe.sunLights.value=H.state.sun,xe.sunLightShadows.value=H.state.sunShadow,xe.directionalLights.value=H.state.directional,xe.directionalLightShadows.value=H.state.directionalShadow,xe.spotLights.value=H.state.spot,xe.spotLightShadows.value=H.state.spotShadow,xe.rectAreaLights.value=H.state.rectArea,xe.ltc_1.value=H.state.rectAreaLTC1,xe.ltc_2.value=H.state.rectAreaLTC2,xe.pointLights.value=H.state.point,xe.pointLightShadows.value=H.state.pointShadow,xe.hemisphereLights.value=H.state.hemi,xe.sunShadowMatrix.value=H.state.sunShadowMatrix,xe.sunShadowCascade.value=H.state.sunShadowCascade,xe.directionalShadowMatrix.value=H.state.directionalShadowMatrix,xe.spotLightMatrix.value=H.state.spotLightMatrix,xe.spotLightMap.value=H.state.spotLightMap,xe.pointShadowMatrix.value=H.state.pointShadowMatrix),V.lightProbeGrid=E.state.lightProbeGridArray.length>0,V.currentProgram=ve,V.uniformsList=null,ve}function Rt(v){if(v.uniformsList===null){let R=v.currentProgram.getUniforms();v.uniformsList=mn.seqWithValue(R.seq,v.uniforms)}return v.uniformsList}function st(v,R){let G=N.get(v);G.outputColorSpace=R.outputColorSpace,G.batching=R.batching,G.batchingColor=R.batchingColor,G.instancing=R.instancing,G.instancingColor=R.instancingColor,G.instancingMorph=R.instancingMorph,G.skinning=R.skinning,G.morphTargets=R.morphTargets,G.morphNormals=R.morphNormals,G.morphColors=R.morphColors,G.morphTargetsCount=R.morphTargetsCount,G.numClippingPlanes=R.numClippingPlanes,G.numIntersection=R.numClipIntersection,G.vertexAlphas=R.vertexAlphas,G.vertexTangents=R.vertexTangents,G.toneMapping=R.toneMapping}function Et(v,R){if(v.length===0)return null;if(v.length===1)return v[0].texture!==null?v[0]:null;w.setFromMatrixPosition(R.matrixWorld);for(let G=0,V=v.length;G<V;G++){let H=v[G];if(H.texture!==null&&H.boundingBox.containsPoint(w))return H}return null}function bt(v,R,G,V,H){R.isScene!==!0&&(R=Ge),W.resetTextureUnits();let le=R.fog,fe=V.isMeshStandardMaterial||V.isMeshLambertMaterial||V.isMeshPhongMaterial?R.environment:null,Se=k===null?S.outputColorSpace:k.isXRRenderTarget===!0?k.texture.colorSpace:dt.workingColorSpace,Ee=V.isMeshStandardMaterial||V.isMeshLambertMaterial&&!V.envMap||V.isMeshPhongMaterial&&!V.envMap,Ve=te.get(V.envMap||fe,Ee),qe=V.vertexColors===!0&&!!G.attributes.color&&G.attributes.color.itemSize===4,ve=!!G.attributes.tangent&&(!!V.normalMap||V.anisotropy>0),xe=!!G.morphAttributes.position,Ze=!!G.morphAttributes.normal,At=!!G.morphAttributes.color,pt=gi;V.toneMapped&&(k===null||k.isXRRenderTarget===!0)&&(pt=S.toneMapping);let ut=G.morphAttributes.position||G.morphAttributes.normal||G.morphAttributes.color,Mt=ut!==void 0?ut.length:0,Ie=N.get(V),Pt=E.state.lights;if($===!0&&(ce===!0||v!==X)){let ht=v===X&&V.id===de;we.setState(V,v,ht)}let _i=!1;V.version===Ie.__version?(Ie.needsLights&&Ie.lightsStateVersion!==Pt.state.version||Ie.outputColorSpace!==Se||H.isBatchedMesh&&Ie.batching===!1||!H.isBatchedMesh&&Ie.batching===!0||H.isBatchedMesh&&Ie.batchingColor===!0&&H._colorsTexture===null||H.isBatchedMesh&&Ie.batchingColor===!1&&H._colorsTexture!==null||H.isInstancedMesh&&Ie.instancing===!1||!H.isInstancedMesh&&Ie.instancing===!0||H.isSkinnedMesh&&Ie.skinning===!1||!H.isSkinnedMesh&&Ie.skinning===!0||H.isInstancedMesh&&Ie.instancingColor===!0&&H.instanceColor===null||H.isInstancedMesh&&Ie.instancingColor===!1&&H.instanceColor!==null||H.isInstancedMesh&&Ie.instancingMorph===!0&&H.morphTexture===null||H.isInstancedMesh&&Ie.instancingMorph===!1&&H.morphTexture!==null||Ie.envMap!==Ve||V.fog===!0&&Ie.fog!==le||Ie.numClippingPlanes!==void 0&&(Ie.numClippingPlanes!==we.numPlanes||Ie.numIntersection!==we.numIntersection)||Ie.vertexAlphas!==qe||Ie.vertexTangents!==ve||Ie.morphTargets!==xe||Ie.morphNormals!==Ze||Ie.morphColors!==At||Ie.toneMapping!==pt||Ie.morphTargetsCount!==Mt||!!Ie.lightProbeGrid!=E.state.lightProbeGridArray.length>0)&&(_i=!0):(_i=!0,Ie.__version=V.version);let kt=Ie.currentProgram;_i===!0&&(kt=lt(V,R,H),L&&V.isNodeMaterial&&L.onUpdateProgram(V,kt,Ie));let Zt=!1,ci=!1,Wi=!1,Je=kt.getUniforms(),vt=Ie.uniforms;if(y.useProgram(kt.program)&&(Zt=!0,ci=!0,Wi=!0),V.id!==de&&(de=V.id,ci=!0),Ie.needsLights){let ht=Et(E.state.lightProbeGridArray,H);Ie.lightProbeGrid!==ht&&(Ie.lightProbeGrid=ht,ci=!0)}if(Zt||X!==v){y.buffers.depth.getReversed()&&v.reversedDepth!==!0&&(v._reversedDepth=!0,v.updateProjectionMatrix()),Je.setValue(P,"projectionMatrix",v.projectionMatrix),Je.setValue(P,"viewMatrix",v.matrixWorldInverse);let ht=Je.map.cameraPosition;ht!==void 0&&ht.setValue(P,be.setFromMatrixPosition(v.matrixWorld)),it.logarithmicDepthBuffer&&Je.setValue(P,"logDepthBufFC",2/(Math.log(v.far+1)/Math.LN2)),(V.isMeshPhongMaterial||V.isMeshToonMaterial||V.isMeshLambertMaterial||V.isMeshBasicMaterial||V.isMeshStandardMaterial||V.isShaderMaterial)&&Je.setValue(P,"isOrthographic",v.isOrthographicCamera===!0),X!==v&&(X=v,ci=!0,Wi=!0)}if(Ie.needsLights&&(Pt.state.sunShadowMap.length>0&&Je.setValue(P,"sunShadowMap",Pt.state.sunShadowMap,W),Pt.state.directionalShadowMap.length>0&&Je.setValue(P,"directionalShadowMap",Pt.state.directionalShadowMap,W),Pt.state.spotShadowMap.length>0&&Je.setValue(P,"spotShadowMap",Pt.state.spotShadowMap,W),Pt.state.pointShadowMap.length>0&&Je.setValue(P,"pointShadowMap",Pt.state.pointShadowMap,W)),H.isSkinnedMesh){Je.setOptional(P,H,"bindMatrix"),Je.setOptional(P,H,"bindMatrixInverse");let ht=H.skeleton;ht&&(ht.boneTexture===null&&ht.computeBoneTexture(),Je.setValue(P,"boneTexture",ht.boneTexture,W))}H.isBatchedMesh&&(Je.setOptional(P,H,"batchingTexture"),Je.setValue(P,"batchingTexture",H._matricesTexture,W),Je.setOptional(P,H,"batchingIdTexture"),Je.setValue(P,"batchingIdTexture",H._indirectTexture,W),Je.setOptional(P,H,"batchingColorTexture"),H._colorsTexture!==null&&Je.setValue(P,"batchingColorTexture",H._colorsTexture,W));let Wt=G.morphAttributes;if((Wt.position!==void 0||Wt.normal!==void 0||Wt.color!==void 0)&&at.update(H,G,kt),(ci||Ie.receiveShadow!==H.receiveShadow)&&(Ie.receiveShadow=H.receiveShadow,Je.setValue(P,"receiveShadow",H.receiveShadow)),(V.isMeshStandardMaterial||V.isMeshLambertMaterial||V.isMeshPhongMaterial)&&V.envMap===null&&R.environment!==null&&(vt.envMapIntensity.value=R.environmentIntensity),vt.dfgLUT!==void 0&&(vt.dfgLUT.value=Eg()),ci){if(Je.setValue(P,"toneMappingExposure",S.toneMappingExposure),Ie.needsLights&&Yt(vt,Wi),le&&V.fog===!0&&me.refreshFogUniforms(vt,le),me.refreshMaterialUniforms(vt,V,ae,j,E.state.transmissionRenderTarget[v.id]),Ie.needsLights&&Ie.lightProbeGrid){let ht=Ie.lightProbeGrid;vt.probesSH.value=ht.texture,vt.probesMin.value.copy(ht.boundingBox.min),vt.probesMax.value.copy(ht.boundingBox.max),vt.probesResolution.value.copy(ht.resolution)}mn.upload(P,Rt(Ie),vt,W)}if(V.isShaderMaterial&&V.uniformsNeedUpdate===!0&&(mn.upload(P,Rt(Ie),vt,W),V.uniformsNeedUpdate=!1),V.isSpriteMaterial&&Je.setValue(P,"center",H.center),Je.setValue(P,"modelViewMatrix",H.modelViewMatrix),Je.setValue(P,"normalMatrix",H.normalMatrix),Je.setValue(P,"modelMatrix",H.matrixWorld),V.uniformsGroups!==void 0){let ht=V.uniformsGroups;for(let ai=0,Kt=ht.length;ai<Kt;ai++){let wo=ht[ai];Be.update(wo,kt),Be.bind(wo,kt)}}return kt}function Yt(v,R){v.ambientLightColor.needsUpdate=R,v.lightProbe.needsUpdate=R,v.sunLights.needsUpdate=R,v.sunLightShadows.needsUpdate=R,v.directionalLights.needsUpdate=R,v.directionalLightShadows.needsUpdate=R,v.pointLights.needsUpdate=R,v.pointLightShadows.needsUpdate=R,v.spotLights.needsUpdate=R,v.spotLightShadows.needsUpdate=R,v.rectAreaLights.needsUpdate=R,v.hemisphereLights.needsUpdate=R}function Vt(v){return v.isMeshLambertMaterial||v.isMeshToonMaterial||v.isMeshPhongMaterial||v.isMeshStandardMaterial||v.isShadowMaterial||v.isShaderMaterial&&v.lights===!0}this.getActiveCubeFace=function(){return O},this.getActiveMipmapLevel=function(){return Z},this.getRenderTarget=function(){return k},this.setRenderTargetTextures=function(v,R,G){let V=N.get(v);V.__autoAllocateDepthBuffer=v.resolveDepthBuffer===!1,V.__autoAllocateDepthBuffer===!1&&(V.__useRenderToTexture=!1),N.get(v.texture).__webglTexture=R,N.get(v.depthTexture).__webglTexture=V.__autoAllocateDepthBuffer?void 0:G,V.__hasExternalTextures=!0},this.setRenderTargetFramebuffer=function(v,R){let G=N.get(v);G.__webglFramebuffer=R,G.__useDefaultFramebuffer=R===void 0},this.setRenderTarget=function(v,R=0,G=0){k=v,O=R,Z=G;let V=null,H=!1,le=!1;if(v){let fe=N.get(v);if(fe.__useDefaultFramebuffer!==void 0){y.bindFramebuffer(P.FRAMEBUFFER,fe.__webglFramebuffer),q.copy(v.viewport),re.copy(v.scissor),ke=v.scissorTest,y.viewport(q),y.scissor(re),y.setScissorTest(ke),de=-1;return}else if(fe.__webglFramebuffer===void 0)W.setupRenderTarget(v);else if(fe.__hasExternalTextures)W.rebindTextures(v,N.get(v.texture).__webglTexture,N.get(v.depthTexture).__webglTexture);else if(v.depthBuffer){let Ve=v.depthTexture;if(fe.__boundDepthTexture!==Ve){if(Ve!==null&&N.has(Ve)&&(v.width!==Ve.image.width||v.height!==Ve.image.height))throw new Error("THREE.WebGLRenderer: Attached DepthTexture is initialized to the incorrect size.");W.setupDepthRenderbuffer(v)}}let Se=v.texture;(Se.isData3DTexture||Se.isDataArrayTexture||Se.isCompressedArrayTexture)&&(le=!0);let Ee=N.get(v).__webglFramebuffer;v.isWebGLCubeRenderTarget?(Array.isArray(Ee[R])?V=Ee[R][G]:V=Ee[R],H=!0):v.samples>0&&W.useMultisampledRTT(v)===!1?V=N.get(v).__webglMultisampledFramebuffer:Array.isArray(Ee)?V=Ee[G]:V=Ee,q.copy(v.viewport),re.copy(v.scissor),ke=v.scissorTest}else q.copy(Fe).multiplyScalar(ae).floor(),re.copy(ge).multiplyScalar(ae).floor(),ke=$e;if(G!==0&&(V=I),y.bindFramebuffer(P.FRAMEBUFFER,V)&&y.drawBuffers(v,V),y.viewport(q),y.scissor(re),y.setScissorTest(ke),H){let fe=N.get(v.texture);P.framebufferTexture2D(P.FRAMEBUFFER,P.COLOR_ATTACHMENT0,P.TEXTURE_CUBE_MAP_POSITIVE_X+R,fe.__webglTexture,G)}else if(le){let fe=R;for(let Se=0;Se<v.textures.length;Se++){let Ee=N.get(v.textures[Se]);P.framebufferTextureLayer(P.FRAMEBUFFER,P.COLOR_ATTACHMENT0+Se,Ee.__webglTexture,G,fe)}}else if(v!==null&&G!==0){let fe=N.get(v.texture);P.framebufferTexture2D(P.FRAMEBUFFER,P.COLOR_ATTACHMENT0,P.TEXTURE_2D,fe.__webglTexture,G)}de=-1};function hi(v){let R=N.get(v);return(R.__readFormat!==v.format||R.__readType!==v.type)&&(R.__readFormat=v.format,R.__readType=v.type,R.__formatReadable=it.textureFormatReadable(v.format),R.__typeReadable=it.textureTypeReadable(v.type)),R}this.readRenderTargetPixels=function(v,R,G,V,H,le,fe,Se=0){if(!(v&&v.isWebGLRenderTarget)){Xe("WebGLRenderer.readRenderTargetPixels: renderTarget is not THREE.WebGLRenderTarget.");return}let Ee=N.get(v).__webglFramebuffer;if(v.isWebGLCubeRenderTarget&&fe!==void 0&&(Ee=Ee[fe]),Ee){y.bindFramebuffer(P.FRAMEBUFFER,Ee);try{let Ve=v.textures[Se],qe=Ve.format,ve=Ve.type;v.textures.length>1&&P.readBuffer(P.COLOR_ATTACHMENT0+Se);let xe=hi(Ve);if(xe.__formatReadable===!1){Xe("WebGLRenderer.readRenderTargetPixels: renderTarget is not in RGBA or implementation defined format.");return}if(xe.__typeReadable===!1){Xe("WebGLRenderer.readRenderTargetPixels: renderTarget is not in UnsignedByteType or implementation defined type.");return}R>=0&&R<=v.width-V&&G>=0&&G<=v.height-H&&P.readPixels(R,G,V,H,oe.convert(qe),oe.convert(ve),le)}finally{let Ve=k!==null?N.get(k).__webglFramebuffer:null;y.bindFramebuffer(P.FRAMEBUFFER,Ve)}}},this.readRenderTargetPixelsAsync=async function(v,R,G,V,H,le,fe,Se=0){if(!(v&&v.isWebGLRenderTarget))throw new Error("THREE.WebGLRenderer.readRenderTargetPixels: renderTarget is not THREE.WebGLRenderTarget.");let Ee=N.get(v).__webglFramebuffer;if(v.isWebGLCubeRenderTarget&&fe!==void 0&&(Ee=Ee[fe]),Ee)if(R>=0&&R<=v.width-V&&G>=0&&G<=v.height-H){y.bindFramebuffer(P.FRAMEBUFFER,Ee);let Ve=v.textures[Se],qe=Ve.format,ve=Ve.type;v.textures.length>1&&P.readBuffer(P.COLOR_ATTACHMENT0+Se);let xe=hi(Ve);if(xe.__formatReadable===!1)throw new Error("THREE.WebGLRenderer.readRenderTargetPixelsAsync: renderTarget is not in RGBA or implementation defined format.");if(xe.__typeReadable===!1)throw new Error("THREE.WebGLRenderer.readRenderTargetPixelsAsync: renderTarget is not in UnsignedByteType or implementation defined type.");let Ze=P.createBuffer();P.bindBuffer(P.PIXEL_PACK_BUFFER,Ze),P.bufferData(P.PIXEL_PACK_BUFFER,le.byteLength,P.STREAM_READ),P.readPixels(R,G,V,H,oe.convert(qe),oe.convert(ve),0),P.bindBuffer(P.PIXEL_PACK_BUFFER,null);let At=k!==null?N.get(k).__webglFramebuffer:null;y.bindFramebuffer(P.FRAMEBUFFER,At);let pt=P.fenceSync(P.SYNC_GPU_COMMANDS_COMPLETE,0);return P.flush(),await Uc(P,pt,4),P.bindBuffer(P.PIXEL_PACK_BUFFER,Ze),P.getBufferSubData(P.PIXEL_PACK_BUFFER,0,le),P.bindBuffer(P.PIXEL_PACK_BUFFER,null),P.deleteBuffer(Ze),P.deleteSync(pt),le}else throw new Error("THREE.WebGLRenderer.readRenderTargetPixelsAsync: requested read bounds are out of range.")},this.copyFramebufferToTexture=function(v,R=null,G=0){let V=Math.pow(2,-G),H=Math.floor(v.image.width*V),le=Math.floor(v.image.height*V),fe=R!==null?R.x:0,Se=R!==null?R.y:0;W.setTexture2D(v,0),P.copyTexSubImage2D(P.TEXTURE_2D,G,0,0,fe,Se,H,le),y.unbindTexture()},this.copyTextureToTexture=function(v,R,G=null,V=null,H=0,le=0){let fe,Se,Ee,Ve,qe,ve,xe,Ze,At,pt=v.isCompressedTexture?v.mipmaps[le]:v.image;if(G!==null)fe=G.max.x-G.min.x,Se=G.max.y-G.min.y,Ee=G.isBox3?G.max.z-G.min.z:1,Ve=G.min.x,qe=G.min.y,ve=G.isBox3?G.min.z:0;else{let vt=Math.pow(2,-H);fe=Math.floor(pt.width*vt),Se=Math.floor(pt.height*vt),v.isDataArrayTexture?Ee=pt.depth:v.isData3DTexture?Ee=Math.floor(pt.depth*vt):Ee=1,Ve=0,qe=0,ve=0}V!==null?(xe=V.x,Ze=V.y,At=V.z):(xe=0,Ze=0,At=0);let ut=oe.convert(R.format),Mt=oe.convert(R.type),Ie;R.isData3DTexture?(W.setTexture3D(R,0),Ie=P.TEXTURE_3D):R.isDataArrayTexture||R.isCompressedArrayTexture?(W.setTexture2DArray(R,0),Ie=P.TEXTURE_2D_ARRAY):(W.setTexture2D(R,0),Ie=P.TEXTURE_2D),y.activeTexture(P.TEXTURE0),y.pixelStorei(P.UNPACK_FLIP_Y_WEBGL,R.flipY),y.pixelStorei(P.UNPACK_PREMULTIPLY_ALPHA_WEBGL,R.premultiplyAlpha),y.pixelStorei(P.UNPACK_ALIGNMENT,R.unpackAlignment);let Pt=y.getParameter(P.UNPACK_ROW_LENGTH),_i=y.getParameter(P.UNPACK_IMAGE_HEIGHT),kt=y.getParameter(P.UNPACK_SKIP_PIXELS),Zt=y.getParameter(P.UNPACK_SKIP_ROWS),ci=y.getParameter(P.UNPACK_SKIP_IMAGES);y.pixelStorei(P.UNPACK_ROW_LENGTH,pt.width),y.pixelStorei(P.UNPACK_IMAGE_HEIGHT,pt.height),y.pixelStorei(P.UNPACK_SKIP_PIXELS,Ve),y.pixelStorei(P.UNPACK_SKIP_ROWS,qe),y.pixelStorei(P.UNPACK_SKIP_IMAGES,ve);let Wi=v.isDataArrayTexture||v.isData3DTexture,Je=R.isDataArrayTexture||R.isData3DTexture;if(v.isDepthTexture){let vt=N.get(v),Wt=N.get(R),ht=N.get(vt.__renderTarget),ai=N.get(Wt.__renderTarget);y.bindFramebuffer(P.READ_FRAMEBUFFER,ht.__webglFramebuffer),y.bindFramebuffer(P.DRAW_FRAMEBUFFER,ai.__webglFramebuffer);for(let Kt=0;Kt<Ee;Kt++)Wi&&(P.framebufferTextureLayer(P.READ_FRAMEBUFFER,P.COLOR_ATTACHMENT0,N.get(v).__webglTexture,H,ve+Kt),P.framebufferTextureLayer(P.DRAW_FRAMEBUFFER,P.COLOR_ATTACHMENT0,N.get(R).__webglTexture,le,At+Kt)),P.blitFramebuffer(Ve,qe,fe,Se,xe,Ze,fe,Se,P.DEPTH_BUFFER_BIT,P.NEAREST);y.bindFramebuffer(P.READ_FRAMEBUFFER,null),y.bindFramebuffer(P.DRAW_FRAMEBUFFER,null)}else if(H!==0||v.isRenderTargetTexture||N.has(v)){let vt=N.get(v),Wt=N.get(R);y.bindFramebuffer(P.READ_FRAMEBUFFER,Q),y.bindFramebuffer(P.DRAW_FRAMEBUFFER,D);for(let ht=0;ht<Ee;ht++)Wi?P.framebufferTextureLayer(P.READ_FRAMEBUFFER,P.COLOR_ATTACHMENT0,vt.__webglTexture,H,ve+ht):P.framebufferTexture2D(P.READ_FRAMEBUFFER,P.COLOR_ATTACHMENT0,P.TEXTURE_2D,vt.__webglTexture,H),Je?P.framebufferTextureLayer(P.DRAW_FRAMEBUFFER,P.COLOR_ATTACHMENT0,Wt.__webglTexture,le,At+ht):P.framebufferTexture2D(P.DRAW_FRAMEBUFFER,P.COLOR_ATTACHMENT0,P.TEXTURE_2D,Wt.__webglTexture,le),H!==0?P.blitFramebuffer(Ve,qe,fe,Se,xe,Ze,fe,Se,P.COLOR_BUFFER_BIT,P.NEAREST):Je?P.copyTexSubImage3D(Ie,le,xe,Ze,At+ht,Ve,qe,fe,Se):P.copyTexSubImage2D(Ie,le,xe,Ze,Ve,qe,fe,Se);y.bindFramebuffer(P.READ_FRAMEBUFFER,null),y.bindFramebuffer(P.DRAW_FRAMEBUFFER,null)}else Je?v.isDataTexture||v.isData3DTexture?P.texSubImage3D(Ie,le,xe,Ze,At,fe,Se,Ee,ut,Mt,pt.data):R.isCompressedArrayTexture?P.compressedTexSubImage3D(Ie,le,xe,Ze,At,fe,Se,Ee,ut,pt.data):P.texSubImage3D(Ie,le,xe,Ze,At,fe,Se,Ee,ut,Mt,pt):v.isDataTexture?P.texSubImage2D(P.TEXTURE_2D,le,xe,Ze,fe,Se,ut,Mt,pt.data):v.isCompressedTexture?P.compressedTexSubImage2D(P.TEXTURE_2D,le,xe,Ze,pt.width,pt.height,ut,pt.data):P.texSubImage2D(P.TEXTURE_2D,le,xe,Ze,fe,Se,ut,Mt,pt);y.pixelStorei(P.UNPACK_ROW_LENGTH,Pt),y.pixelStorei(P.UNPACK_IMAGE_HEIGHT,_i),y.pixelStorei(P.UNPACK_SKIP_PIXELS,kt),y.pixelStorei(P.UNPACK_SKIP_ROWS,Zt),y.pixelStorei(P.UNPACK_SKIP_IMAGES,ci),le===0&&R.generateMipmaps&&P.generateMipmap(Ie),y.unbindTexture()},this.initRenderTarget=function(v){N.get(v).__webglFramebuffer===void 0&&W.setupRenderTarget(v)},this.initTexture=function(v){v.isCubeTexture?W.setTextureCube(v,0):v.isData3DTexture?W.setTexture3D(v,0):v.isDataArrayTexture||v.isCompressedArrayTexture?W.setTexture2DArray(v,0):W.setTexture2D(v,0),y.unbindTexture()},this.resetState=function(){O=0,Z=0,k=null,y.reset(),Pe.reset()},typeof __THREE_DEVTOOLS__<"u"&&__THREE_DEVTOOLS__.dispatchEvent(new CustomEvent("observe",{detail:this}))}get coordinateSystem(){return Ti}get outputColorSpace(){return this._outputColorSpace}set outputColorSpace(e){this._outputColorSpace=e;let t=this.getContext();t.drawingBufferColorSpace=dt._getDrawingBufferColorSpace(e),t.unpackColorSpace=dt._getUnpackColorSpace()}},nn=Zh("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"),yt=383,sn=24,Ol=20,si=Math.PI*2,gt=(e=0,t=0,i=0)=>new F(e,t,i),fi=(e,t=0,i=1)=>Math.min(i,Math.max(t,e)),ot=(e,t,i)=>e+(t-e)*i,ra=e=>e*e*(3-2*e),zl=11,ar=()=>((zl=zl*16807%2147483647)-1)/2147483646,on=new Int16Array(nn.buffer.slice(nn.byteOffset,nn.byteOffset+nn.byteLength)),la={};["x","bust","car","cross","clock"].forEach((e,t)=>{let i=t*(1+yt*8),r={scale:on[i]/4096,p:new Float32Array(yt*3),q:new Float32Array(yt*4),g:new Uint8Array(yt)};for(let a=0;a<yt;a++){let n=i+1+a*8;for(let s=0;s<3;s++)r.p[a*3+s]=on[n+s]/8192;for(let s=0;s<4;s++)r.q[a*4+s]=on[n+3+s]/32767;r.g[a]=on[n+7]}la[e]=r});var Jh="#2b2742",sr="#f2effa",Si="#6442e0",lo="#b3a6f7",nr="#cfc9ee*",bg={x:[Si,nr],bust:[sr,Jh,Si],car:[Si,sr,"#d23f4c"],cross:[sr,nr],clock:[sr],tornado:[nr,Si,lo],hole:[nr,lo,Si],float:[Si,nr],meteors:[sr,nr,Si]},wg={x:[.04,-.42],bust:[.02,-.5],car:[.22,-.62],cross:[.06,-.3],clock:[.04,-.34],tornado:[.12,0],hole:[.1,.25],float:[.04,-.42],meteors:[0,0]},aa=e=>{let t=new Ke(e.replace("*",""));return t.metal=e.endsWith("*")?1:0,t},Cg=["tornado","hole","float","meteors"];async function Rg(e){let t=new to,i=new Ta,r=(s,o,l,h,u,p,c,f)=>{let _=new It(i,new va({color:new Ke(c).multiplyScalar(f)}));_.position.set(s,o,l),_.scale.set(h,u,p),t.add(_)};t.background=new Ke("#a39dcb").multiplyScalar(.6),r(0,7,1,8,.2,5,"#ffffff",9),r(-7,1.5,3,.2,7,1.6,"#ffffff",13),r(7,.5,4,.2,6,1,"#f2edff",9),r(5,3,-6,4,5,.2,"#8f83ff",5),r(-4,-1,-7,5,3,.2,"#ffffff",2.4),r(0,-7,0,12,.2,12,"#57518c",.7),r(1.5,3.2,9,3.4,1.1,.2,"#ffffff",4);let a=new no(e);if(a._allocateTargets){a._setSize(256);let s=a._allocateTargets(),o=new to,l=e.toneMapping;o.add(...t.children.map(u=>u.clone()),new It(i,new va({side:Xt})),new It(a._lodMeshes[0].geometry,a._blurMaterial),new It(a._lodMeshes[0].geometry,a._ggxMaterial)),e.setRenderTarget(s),e.toneMapping=gi;let h=e.compileAsync(o,new ii);e.toneMapping=l,e.setRenderTarget(null),await h,s.dispose()}let n=a.fromScene(t,.012).texture;return a.dispose(),n}function Pg(e,t,i){let r=t/2-.03,a=e/2-t/2,n=new pa;n.absarc(a,0,r,-Math.PI/2,Math.PI/2),n.absarc(-a,0,r,Math.PI/2,Math.PI*1.5);let s=new An(n,{depth:.07,bevelThickness:.04,bevelSize:.03,bevelSegments:i?2:3,curveSegments:i?6:10});return s.translate(0,0,-.035),s.deleteAttribute("uv"),s}var ln=()=>new Promise(e=>setTimeout(e));async function Fg(e,{calm:t=!1,phone:i=!1}={}){let r=new Tg({canvas:e,antialias:!0,alpha:!0,powerPreference:"high-performance"});r.debug.checkShaderErrors=!1,r.toneMapping=ho,r.toneMappingExposure=1.02,r.shadowMap.enabled=!0,r.shadowMap.type=ha;let a=new to,n=new ii(sn,1,4,44);n.position.z=Ol,await ln(),a.environment=await Rg(r),await ln();let s=new pd("#fff8f0",2.1),o=new fd("#b9b2ff",.12);s.castShadow=!0,s.shadow.mapSize.setScalar(i?1024:2048),s.shadow.bias=-6e-4,s.shadow.normalBias=.02,s.shadow.radius=3,s.shadow.intensity=.85,a.add(s,s.target,o);let l=new ir({roughness:.38,clearcoat:1,clearcoatRoughness:.05}),h=new ir({roughness:.3,clearcoat:.6,clearcoatRoughness:.15}),u=(Y,ne)=>{Y.onBeforeCompile=ue=>{ue.vertexShader=ue.vertexShader.replace("#include <common>",`#include <common>
attribute vec3 aLight; varying vec3 vLight; varying float vDeep;`).replace("#include <begin_vertex>",`#include <begin_vertex>
vLight = aLight; vDeep = position.z;`),ue.fragmentShader=ue.fragmentShader.replace("#include <common>",`#include <common>
varying vec3 vLight; varying float vDeep;`).replace("#include <opaque_fragment>",`outgoingLight *= vLight.x * mix(.22, 1., smoothstep(-.08, .05, vDeep)); outgoingLight += diffuseColor.rgb * vLight.y;
#include <opaque_fragment>`),ne&&(ue.fragmentShader=ue.fragmentShader.replace("#include <metalnessmap_fragment>",`#include <metalnessmap_fragment>
metalnessFactor = vLight.z * .82; roughnessFactor = mix(roughnessFactor, .26, vLight.z);`))},Y.customProgramCacheKey=()=>`piece${ne}`};u(l,!0),u(h,!1);let p=new yn(new Float32Array(yt*3).fill(1),3);p.setUsage(In);let c=new Vu([[0,.026],[.046,.026],[.062,.022],[.07,.012],[.072,0],[.072,-.03]].reverse().map(([Y,ne])=>new _e(Y,ne)),i?14:24).rotateX(Math.PI/2),f=new tl(Pg(.372,.216,i),l,yt),_=new tl(c,h,yt);for(let Y of[f,_])Y.geometry.setAttribute("aLight",p),Y.instanceColor=new yn(new Float32Array(yt*3),3),Y.instanceColor.setUsage(In);let M=new yi;for(let Y of[f,_])Y.instanceMatrix.setUsage(In),Y.castShadow=Y.receiveShadow=!0,Y.frustumCulled=!1,M.add(Y);let A=(Y,ne)=>new ir({color:Y,roughness:.2,clearcoat:1,clearcoatRoughness:.03,...ne}),d=A("#08070d"),T=A("#dedbea",{metalness:1,roughness:.16,clearcoat:0}),w=new ir({color:"#1c1440",roughness:.7}),x=A(Si,{roughness:.34}),E=A(sr,{roughness:.3}),b={},C=(Y,ne,ue,Ce)=>{let Le=b[Y]??=M.add(new yi).children.at(-1),lt=new It(ne,ue);return lt.castShadow=lt.receiveShadow=!0,Ce?.(lt),Le.add(lt),lt},m=(Y,ne,ue,Ce,Le)=>C(Y,new ou(Ce,ne.distanceTo(ue),12,28),Le,lt=>{lt.position.copy(ne).lerp(ue,.5),lt.quaternion.setFromUnitVectors(gt(0,1),ue.clone().sub(ne).normalize())});m("x",gt(-1.42,-1.72),gt(1.42,1.72),.32,w),m("x",gt(-.84,1.66),gt(-.56,1),.34,w),m("x",gt(.84,-1.66),gt(.56,-1),.34,w);{let Y=new pa;Y.moveTo(-.3,.2),Y.bezierCurveTo(-.1,.25,.2,.25,.34,.2),Y.bezierCurveTo(.38,.02,.3,-.22,.06,-.25),Y.bezierCurveTo(-.2,-.27,-.32,-.1,-.3,.2);for(let ne of[-1,1])C("bust",new An(Y,{depth:.05,bevelThickness:.035,bevelSize:.035,bevelSegments:6,curveSegments:24}),d,ue=>{ne<0&&(ue.geometry.scale(-1,1,1),ue.material=d);let Ce=ue.geometry.attributes.position;for(let Le=0;Le<Ce.count;Le++){let lt=Ce.getX(Le)+ne*.4;Ce.setX(Le,lt),Ce.setZ(Le,Ce.getZ(Le)+.92-lt*lt*.42)}if(ne<0){let Le=ue.geometry,lt=Le.attributes.position.array;for(let Rt=0;Rt<lt.length;Rt+=9)for(let st=0;st<3;st++){let Et=lt[Rt+3+st];lt[Rt+3+st]=lt[Rt+6+st],lt[Rt+6+st]=Et}}ue.geometry.computeVertexNormals(),ue.position.y=1.1});m("bust",gt(-.1,1.24,.96),gt(.1,1.24,.96),.035,d);for(let ne of[-1,1])m("bust",gt(ne*.74,1.24,.72),gt(ne*.84,1.16,-.12),.04,d)}{let Y=new pa;Y.moveTo(-1.66,.26),Y.lineTo(-.94,.86),Y.quadraticCurveTo(-.3,.95,.22,.88),Y.lineTo(1.26,.28),Y.closePath(),C("car",new An(Y,{depth:1.36,bevelThickness:.06,bevelSize:.03,bevelSegments:5,curveSegments:16}).translate(0,0,-.68),d),C("car",new Ta(4.5,.5,1.5),w,ne=>ne.position.set(0,-.14,0));for(let ne of[-1.55,1.55])for(let ue of[-.8,.8])C("car",new ku(.35,.15,20,48),new ir({color:"#1d1b29",roughness:.5,clearcoat:.5}),Ce=>{Ce.position.set(ne,-.46,ue),Ce.scale.z=1.25}),C("car",new lu(.3,.26,.3,40),T,Ce=>{Ce.position.set(ne,-.46,ue),Ce.rotation.x=Math.PI/2*Math.sign(ue)}),C("car",new $a(.08,20,12),d,Ce=>Ce.position.set(ne,-.46,ue+.15*Math.sign(ue)))}C("cross",new $a(.34,48,32),d),C("hole",new $a(.78,64,40),d),m("clock",gt(0,0,.12),gt(0,.78,.12),.1,E).parent;let S=[new yi,new yi];{let Y=b.clock,ne=Y.children[0];S[0].add(ne),S[1].add(m("clock",gt(0,-.2,.32),gt(0,1.2,.32),.07,x)),Y.add(...S),C("clock",new $a(.19,32,20),T,ue=>ue.position.z=.26);for(let ue=0;ue<12;ue++){let Ce=ue*Math.PI/6,Le=gt(Math.sin(Ce),Math.cos(Ce));m("clock",Le.clone().multiplyScalar(ue%3?1.22:1.1),Le.clone().multiplyScalar(1.28),ue%3?.035:.05,E)}}for(let Y of Object.values(b))Y.scale.setScalar(.001),Y.visible=!1;a.add(M);let z=document.createElement("canvas");z.width=z.height=128;{let Y=z.getContext("2d"),ne=Y.createRadialGradient(64,64,0,64,64,64);ne.addColorStop(0,"#8f7cffb0"),ne.addColorStop(.4,"#6f58f04d"),ne.addColorStop(1,"#5b42d800"),Y.fillStyle=ne,Y.fillRect(0,0,128,128)}let L=new It(new En(1,1),new va({map:new il(z),transparent:!0,depthWrite:!1,toneMapped:!1}));L.rotation.x=-Math.PI/2,M.add(L),await ln();let I=new yi,Q=new yi;I.add(Q),a.add(I),I.visible=!1;{let Y=[[1.02,0,7],[1.03,.06,7],[.99,.35,6.5],[.9,.85,5.6],[.83,1.12,5],[.795,1.2,4.8],[.75,1.245,4.6],[.69,1.255,4.4],[.55,1.232,4],[.38,1.205,3.4],[.2,1.19,2.6],[.001,1.185,2]],ne=[],ue=[],Ce=(le,fe,Se)=>{let Ee=Math.cos(Se),Ve=Math.sin(Se),qe=le/(Math.abs(Ee)**fe+Math.abs(Ve)**fe)**(1/fe);return[Ee*qe,Ve*qe]};for(let[le,fe,Se]of Y)for(let Ee=0;Ee<96;Ee++){let[Ve,qe]=Ce(le,Se,Ee/96*si);ne.push(Ve,fe,qe)}for(let le=0;le<Y.length-1;le++)for(let fe=0;fe<96;fe++){let Se=le*96+fe,Ee=le*96+(fe+1)%96;ue.push(Se,Se+96,Ee,Ee,Se+96,Ee+96)}let Le=new Jt;Le.setAttribute("position",new St(ne,3)),Le.setIndex(ue),Le.computeVertexNormals();let lt=new It(Le,x);lt.castShadow=lt.receiveShadow=!0,Q.add(lt);let Rt=document.createElement("canvas");Rt.width=Rt.height=512;let st=Rt.getContext("2d"),Et=new il(Rt);Et.colorSpace=ti,Et.anisotropy=8;let bt=()=>{st.clearRect(0,0,512,512),st.fillStyle="#fff",st.font="560 250px 'Mona Sans', sans-serif",st.textAlign="center",st.textBaseline="middle",st.fillText("F4",250,268),Et.needsUpdate=!0};bt(),document.fonts?.load("560 40px 'Mona Sans'").then(bt).catch(()=>{});let Yt=new En(1.1,1.1,20,20).rotateX(-Math.PI/2),Vt=Yt.attributes.position;for(let le=0;le<Vt.count;le++){let fe=Math.hypot(Vt.getX(le),Vt.getZ(le));Vt.setY(le,1.189+.064*Math.min(1,(fe/.68)**2)+.003)}Yt.computeVertexNormals();let hi=new It(Yt,new ir({map:Et,transparent:!0,roughness:.4,clearcoat:1,clearcoatRoughness:.06,polygonOffset:!0,polygonOffsetFactor:-2}));hi.receiveShadow=!0,Q.add(hi);let v=new pa,R=1.28,G=.42;v.moveTo(-R+G,-R),v.lineTo(R-G,-R),v.absarc(R-G,-R+G,G,-Math.PI/2,0),v.lineTo(R,R-G),v.absarc(R-G,R-G,G,0,Math.PI/2),v.lineTo(-R+G,R),v.absarc(-R+G,R-G,G,Math.PI/2,Math.PI),v.lineTo(-R,-R+G),v.absarc(-R+G,-R+G,G,Math.PI,Math.PI*1.5);let V=new It(new An(v,{depth:.34,bevelThickness:.09,bevelSize:.09,bevelSegments:8,curveSegments:20}).rotateX(-Math.PI/2).translate(0,-.5,0),new ir({color:sr,roughness:.42,clearcoat:.8,clearcoatRoughness:.12}));V.castShadow=V.receiveShadow=!0,I.add(V);let H=L.clone();H.material=L.material.clone(),H.material.opacity=.62,H.scale.setScalar(4.3),H.position.y=-.62,I.add(H)}let D=new Float32Array(yt*3),O=new Float32Array(yt*3),Z=new Float32Array(yt),k=new Float32Array(yt),de=new Float32Array(yt),X=new Float32Array(yt),q=new Float32Array(yt),re=new Float32Array(yt).fill(1),ke=Array.from({length:yt},()=>({a:ar(),b:ar(),c:ar(),d:gt(ar()-.5,ar()-.5,ar()-.5).normalize(),k:ot(58,104,ar())})),Ne={};for(let[Y,ne]of Object.entries(bg))Ne[Y]=ne.map(aa);let mt=new Ke("#efeaff"),Ye=new Ke(Si),j=new Ke,ae=new Ke,J={from:"x",to:"x",mix:0,cx:0,cy:0,size:500,show:!0},Te={cx:null,cy:0,size:0,mix:0},Fe={cx:0,cy:0,size:300,show:!1},ge="tornado",$e=10.2,ie=0,$=0,ce=0,Me=1,be=1,De=1,Ge=Math.min(devicePixelRatio||1,i?1.75:2),Oe=-1,je=0,P=0,ft=0,tt=0,it=0,y=0,g=-2,N=2.6,W=-1,te=0,K={x:0,y:0,in:!1,sx:0,sy:0,px:0,py:0,v:0,moved:-9},Ae=new mh,B=new xt,pe=new xt,me=new bi,Ue=new bi,he=new bi,we=gt(),ze=gt(),He=gt(),at=gt(),U=gt(),ee=gt(),oe=new xt,Pe=gt(),Be=gt(),se=gt(),ye=gt(),We=gt(1,0,0),Ct=gt(0,0,1),ct=(Y,ne,ue)=>{se.copy(ue).normalize(),Pe.copy(ne).addScaledVector(se,-ne.dot(se)).normalize(),Be.crossVectors(se,Pe),Y.setFromRotationMatrix(oe.makeBasis(Pe,Be,se))};function Gt(Y,ne,ue,Ce){let Le=ke[ne],lt=ne/(yt-1);if(Y==="box"&&(Y=ge),Y==="tornado"){let st=1-lt,Et=.16+1.5*st**1.7+(Le.a-.5)*.34*(.3+st),bt=Le.b*si+ce*ot(4.6,1.7,st),Yt=Math.sin(ce*.9+st*3.2)*.34*(.25+st);return ue.set(Math.cos(bt)*Et+Yt,-2.15+4.3*st+(Le.c-.5)*.16,Math.sin(bt)*Et),He.set(Math.cos(bt),.42,Math.sin(bt)),at.set(-Math.sin(bt),.12,Math.cos(bt)),ct(Ce,at,He),ot(.62,1.16,st)}if(Y==="hole"){if(ne%5===0){let bt=lt*si*1+ce*.5,Yt=1.02+Le.a*.14;return ue.set(Math.cos(bt)*Yt,Math.sin(bt)*Yt,-.2+Le.b*.2),He.set(Math.cos(bt)*.5,Math.sin(bt)*.5,1),at.set(-Math.sin(bt),Math.cos(bt),0),ct(Ce,at,He),.62}let st=1.06+1.42*Le.a**1.25,Et=Le.b*si+ce*1.9/st**1.5;return ue.set(Math.cos(Et)*st,(Le.c-.5)*.12,Math.sin(Et)*st),He.set(0,1,0),at.set(-Math.sin(Et),0,Math.cos(Et)),ct(Ce,at,He),Ce.premultiply(he.setFromAxisAngle(We,.42)),ue.applyAxisAngle(We,.42),ot(.6,.95,Le.c)}if(Y==="meteors"){let st=(ce*ot(.22,.5,Le.a)+Le.b)%1,Et=ot(-3.4,3.4,st);return ue.set((Le.c-.5)*4.6-Et*.5,-Et,Le.d.z*2.4),at.set(-.5,-1,0).normalize(),He.set(.3,.1,1),ct(Ce,at,He),Math.sin(st*Math.PI)**.6*ot(.5,1.5,Le.a**2)}let Rt=la[Y==="float"?"x":Y];if(ue.fromArray(Rt.p,ne*3),Ce.fromArray(Rt.q,ne*4),Y==="float"){let st=ce*.5+Le.a*9;return ue.multiplyScalar(1.12).addScaledVector(Le.d,.55+.25*Math.sin(st)),ue.y+=Math.sin(st*.8+Le.b*6)*.22,Ce.premultiply(he.setFromAxisAngle(Le.d,Math.sin(st*.5)*1.3+Le.c*2)),1}return Rt.scale}let jt=(Y,ne)=>{Y==="box"&&(Y=ge);let ue=Ne[Y],Ce=la[Y==="float"?"x":Y];return Ce?ue[Ce.g[ne]]:ue[Math.floor(ke[ne].c*2.999)]},Ra=Y=>wg[Y==="box"?ge:Y],Ar=(Y,ne)=>{q[Y]<$&&(de[Y]+=si*(Y%2?1:-1)),q[Y]=$+ne};function Qr(Y){Y=Math.min(Y,1/24),$+=Y,te+=Y;let ne=1,ue=1;Oe>=0&&(Oe+=Y,ne=Oe<.2?1:Oe<1.35?ot(1,.025,fi((Oe-.2)/.1)):1,ue=Oe<1.35?0:ra(fi((Oe-1.35)/.5)),je=ra(fi((Oe-.1)/2.1))*si,Oe>2.4&&(Oe=-1,je=0));let Ce=Y*ne;ce+=Ce;let Le=t?1:1-Math.exp(-Y*11);Te.cx===null&&Object.assign(Te,{cx:J.cx,cy:J.cy,size:J.size,mix:J.mix}),Te.cx=ot(Te.cx,J.cx,Le),Te.cy=J.hard?J.cy:ot(Te.cy,J.cy,Le),Te.size=ot(Te.size,J.size,Le),ft+=(-P*60-ft*5)*Y,P=Math.max(-.12,P+ft*Y),tt*=Math.exp(-Y*5),ie=ot(ie,J.night??0,1-Math.exp(-Y*5)),a.environmentIntensity=ot(1,.5,ie),s.intensity=ot(2.1,1.25,ie),o.intensity=ot(.12,.05,ie),L.material.opacity=0;let lt=1-Math.exp(-Y*14);K.sx=ot(K.sx,K.x,lt),K.sy=ot(K.sy,K.y,lt);let Rt=K.sx-K.px,st=K.sy-K.py;K.px=K.sx,K.py=K.sy,K.v=ot(K.v,Math.min(1,Math.hypot(Rt,st)*Me/Math.max(Y,.004)/14),.25);let Et=J.show&&Te.cy+Te.size>-60&&Te.cy-Te.size<De+60;if(M.visible=Et,W=-1,Et){let hi=Ra(J.from),v=Ra(J.to),R=ra(fi(J.mix)),G=t?0:1,V=K.in?1:0;M.rotation.x=ot(hi[0],v[0],R)+G*Math.sin($*.6)*.03+(K.lx=ot(K.lx??0,V*(K.sy/De-.5)*.34,lt*.35))+tt*.1,M.rotation.y=ot(hi[1],v[1],R)+G*Math.sin($*.42)*.09+(K.ly=ot(K.ly??0,V*(K.sx/be-.5)*.7,lt*.35))+je,M.scale.setScalar(Te.size*Me/4.4),M.position.set((Te.cx-be/2)*Me,(De/2-Te.cy+P*Te.size*.2)*Me,-tt*.8),M.updateMatrixWorld();let H=ve=>ve==="bust"?0:ve==="car"?.75:0,le=ot(H(J.from),H(J.to),R);L.material.opacity=le*(1-fi(P*.5))*(1-ie*.5);let fe=ot(J.from==="car"?1:0,J.to==="car"?1:0,R);L.scale.set(ot(2.6,6.6,fe),ot(2.2,3.6,fe),1),L.position.y=ot(-2.12,-.95,fe)-P*.9,L.visible=L.material.opacity>.01;let Se=1-Math.exp(-Y*9);for(let[ve,xe]of Object.entries(b)){let Ze=pt=>(pt==="box"?ge:pt)===ve?1:0,At=(J.from===J.to?Ze(J.from):Ze(J.from)*(1-fi(R*3))+Ze(J.to)*fi(R*3-2))*(te<1.1&&!t?0:1)*(ue<1?ra(ue)*.999:1);xe.scale.setScalar(t?Math.max(.001,At):Math.max(.001,ot(xe.scale.x,At,ue<1||At<xe.scale.x?Se*1.6:Se))),xe.visible=xe.scale.x>.02}S[0].rotation.z=-$e/12*si,S[1].rotation.z=-$e*si,B.copy(M.matrixWorld).invert(),Ae.origin.copy(n.position),Ae.direction.set((K.sx/be*2-1)*Math.tan(sn*Math.PI/360)*n.aspect,(1-K.sy/De*2)*Math.tan(sn*Math.PI/360),-1).normalize(),Ae.applyMatrix4(B),ye.set(Rt*Me,-st*Me,0).divideScalar(M.scale.x).applyQuaternion(me.copy(M.quaternion).invert()).multiplyScalar(1/Math.max(Y,.004)),ye.length()>16&&ye.setLength(16),t||($>N&&Oe<0&&(g=-3.4,N=$+6.5),g<3.4&&(g+=Y*3.4));let Ee=se.clone().copy(Ae.origin).normalize(),Ve=J.from===J.to,qe=1e9;for(let ve=0;ve<yt;ve++){let xe=ve*3,Ze=ke[ve],At,pt,ut=Ve?0:ra(fi(J.mix*1.5-ve/yt*.3-Ze.a*.2));if(ut<=0){At=Gt(J.from,ve,we,me);let Je=jt(J.from,ve);ae.copy(Je),pt=Je.metal}else if(ut>=1){At=Gt(J.to,ve,we,me);let Je=jt(J.to,ve);ae.copy(Je),pt=Je.metal}else{At=Gt(J.from,ve,we,me);let Je=Gt(J.to,ve,ze,Ue);At=ot(At,Je,ut),we.lerp(ze,ut),me.slerp(Ue,ut);let vt=Math.sin(ut*Math.PI);we.applyAxisAngle(Pa,vt*(.5+Ze.b*.9)),we.multiplyScalar(1+vt*(.12+Ze.c*.4)),me.premultiply(he.setFromAxisAngle(Ze.d,vt*1.6));let Wt=jt(J.from,ve),ht=jt(J.to,ve);ae.copy(Wt).lerp(ht,ut),pt=ot(Wt.metal,ht.metal,ut)}He.copy(Ct).applyQuaternion(me);let Mt=D[xe],Ie=D[xe+1],Pt=D[xe+2],_i=(we.x-Mt)*Ze.k*ue,kt=(we.y-Ie)*Ze.k*ue,Zt=(we.z-Pt)*Ze.k*ue,ci=He.dot(Ee);if(K.in&&ci>-.15&&Oe<0){let Je=we.x-Ae.origin.x,vt=we.y-Ae.origin.y,Wt=we.z-Ae.origin.z,ht=Je*Ae.direction.x+vt*Ae.direction.y+Wt*Ae.direction.z,ai=Math.sqrt(Math.max(0,Je*Je+vt*vt+Wt*Wt-ht*ht));if(ai<.62){let Kt=(1-ai/.62)**2*(.35+K.v);_i+=He.x*Kt*30+ye.x*Kt*5,kt+=He.y*Kt*30+ye.y*Kt*5,Zt+=He.z*Kt*30+ye.z*Kt*5,ai<.3&&K.v>.03&&Ar(ve,2.2+Ze.a*1.6),ai<.17*At+.04&&ht+ai*3<qe&&(qe=ht+ai*3,W=ve)}}if(g>-3.3&&g<3.3&&Math.abs(we.x*.8+we.y*.6-g)<.1&&Ar(ve,.28+Ze.a*.2),t)Mt=we.x,Ie=we.y,Pt=we.z,Z[ve]=de[ve],k[ve]=0;else{let Je=Math.exp(-Ce*(ue<1?.4+ue*9:10.5));O[xe]=(O[xe]+_i*Ce)*Je,O[xe+1]=(O[xe+1]+kt*Ce)*Je,O[xe+2]=(O[xe+2]+Zt*Ce)*Je,Mt+=O[xe]*Ce,Ie+=O[xe+1]*Ce,Pt+=O[xe+2]*Ce,k[ve]=(k[ve]+(de[ve]-Z[ve])*90*Ce)*Math.exp(-Ce*11),Z[ve]+=k[ve]*Ce}D[xe]=Mt,D[xe+1]=Ie,D[xe+2]=Pt,re[ve]=ot(re[ve],At,t?1:1-Math.exp(-Y*10)),X[ve]=ot(X[ve],q[ve]>$?1:0,t?1:1-Math.exp(-Y*9)),me.multiply(he.setFromAxisAngle(We,Z[ve])),ze.set(Mt,Ie,Pt),U.setScalar(Math.max(1e-4,re[ve])),f.setMatrixAt(ve,pe.compose(ze,me,U)),ee.set(ot(-.072,.072,X[ve]),0,.062).applyQuaternion(me).multiplyScalar(re[ve]).add(ze),_.setMatrixAt(ve,pe.compose(ee,me,U));let Wi=ae.r*.3+ae.g*.6+ae.b*.1;j.copy(Wi>.4?Ye:mt),ae.lerp(j,X[ve]*.94).multiplyScalar(1+(Ze.b-.5)*.1),f.instanceColor.setXYZ(ve,ae.r,ae.g,ae.b),ae.r*.3+ae.g*.6+ae.b*.1>.4?j.copy(ae).multiplyScalar(.74):j.copy(ae).lerp(mt,.16+X[ve]*.76),_.instanceColor.setXYZ(ve,j.r,j.g,j.b),p.setXYZ(ve,ot(.42,1,fi(ci*.75+.6)),X[ve]*ot(.02,.25,ie),pt*(1-X[ve]))}f.instanceMatrix.needsUpdate=_.instanceMatrix.needsUpdate=f.instanceColor.needsUpdate=_.instanceColor.needsUpdate=p.needsUpdate=!0}if(I.visible=Fe.show,Fe.show){it=ot(it,y,1-Math.exp(-Y*22));let hi=Fe.size*Me/3.75,v=(K.sx-Fe.cx)/be,R=(K.sy-Fe.cy)/De,G=K.in&&!t?1:0;I.scale.setScalar(hi),I.position.set((Fe.cx-be/2)*Me,(De/2-Fe.cy)*Me-hi*.2,0),I.rotation.x=ot(I.rotation.x,.72+G*fi(R,-.6,.6)*.5,lt*.4),I.rotation.y=ot(I.rotation.y,-.52+G*fi(v,-.7,.7)*.8+(t?0:Math.sin($*.5)*.07),lt*.4),Q.position.y=.08-it*.42}let bt=Et?M:I;s.target.position.copy(bt.position),s.position.copy(bt.position).add(we.set(-4.5,8.5,7.5));let Yt=bt.scale.x*(Et?3.6:2.4),Vt=s.shadow.camera;Math.abs(Vt.right-Yt)>.05&&(Vt.left=Vt.bottom=-Yt,Vt.right=Vt.top=Yt,Vt.near=1,Vt.far=30,Vt.updateProjectionMatrix()),Et||Fe.show?(r.render(a,n),mr=!1):mr||(r.clear(),mr=!0)}let mr=!1,Pa=gt(0,1,0);function Xr(Y=1){te=0;for(let ne=0;ne<yt;ne++){let ue=ke[ne],Ce=ue.a*si,Le=(4+ue.b*5)*Y;D.set([Math.cos(Ce)*Le,(ue.c-.5)*7*Y,Math.sin(Ce)*Le*.7-1],ne*3),O.fill(0,ne*3,ne*3+3),Z[ne]=de[ne]-8*(ue.b-.5),re[ne]=.2}}Xr(),r.setClearAlpha(0),await ln(),await r.compileAsync(a,n);{let Y=Object.values(b),ne=r.getContext();r.setSize(64,64,!1),I.visible=!0;for(let Ce of Y)Ce.visible=!0,Ce.scale.setScalar(1);r.render(a,n),I.visible=!1;for(let Ce of Y)Ce.visible=!1,Ce.scale.setScalar(.001);r.clear();let ue=ne.fenceSync(ne.SYNC_GPU_COMMANDS_COMPLETE,0);ne.flush();for(let Ce=0;ue&&Ce<60&&ne.getSyncParameter(ue,ne.SYNC_STATUS)!==ne.SIGNALED;Ce++)await new Promise(Le=>setTimeout(Le,16));ne.deleteSync(ue)}let Ii={burst(){if(!(t||Oe>=0||!M.visible)){Oe=0;for(let Y=0;Y<yt;Y++){let ne=ke[Y],ue=Y*3,Ce=Math.hypot(D[ue],D[ue+1],D[ue+2])||1,Le=7+ne.a*11;O[ue]+=D[ue]/Ce*Le+ne.d.x*5,O[ue+1]+=D[ue+1]/Ce*Le*.7+ne.d.y*5,O[ue+2]+=D[ue+2]/Ce*Le+ne.d.z*6,de[Y]+=si*Math.round(ne.b*2),q[Y]=0}}},jump(){t||(ft=7.5)},fire(Y){if(!t){tt=Y?0:1;for(let ne=0;ne<yt;ne++){let ue=ne*3,Ce=Math.hypot(D[ue],D[ue+1])||1,Le=5.5;O[ue]+=D[ue]/Ce*Le,O[ue+1]+=D[ue+1]/Ce*Le,O[ue+2]+=3*ke[ne].a,Ar(ne,.3+Ce*.22)}}},outfit(){let Y=[Si,Jh,lo,nr,"#2f6fd0","#1f9d78","#e0a52b","#d8577f"],ne=Ne.bust,ue,Ce;do ue=Math.floor(Math.random()*Y.length),Ce=Math.floor(Math.random()*Y.length);while(ue===Ce||aa(Y[Ce]).equals(ne[2]));if(Ne.bust=[ne[0],aa(Y[ue]),aa(Y[Ce])],!t)for(let Le=0;Le<yt;Le++)la.bust.g[Le]&&(de[Le]+=si,O[Le*3]+=ke[Le].d.x*3,O[Le*3+2]+=2.5)}};return{renderer:r,view:J,key:Fe,frame:Qr,scatter:Xr,force:Y=>{Cg.includes(Y)&&(ge=Y)},hour:Y=>{$e=Y},paint:Y=>{if(Ne.car[0]=aa(Y),!t)for(let ne=0;ne<yt;ne++)la.car.g[ne]||(de[ne]+=si)},act:(Y,ne)=>Ii[Y]?.(ne),press:Y=>{y=Y?1:0},pointer(Y,ne,ue){!K.in&&ue&&(K.sx=K.px=Y,K.sy=K.py=ne),K.x=Y,K.y=ne,K.in=ue,ue&&(N=Math.max(N,$+3))},get hit(){return W},get speed(){return K.v},snap(){Te.cx=null},resize(Y,ne){be=Y,De=ne,Me=2*Ol*Math.tan(sn*Math.PI/360)/ne,n.aspect=Y/ne,n.updateProjectionMatrix(),r.setPixelRatio(Ge),r.setSize(Y,ne,!1),mr=!1},lower(){return Ge<=1?!1:(Ge=Math.max(1,Ge-.35),r.setPixelRatio(Ge),r.setSize(be,De,!1),!0)}}}export{yt as N,Fg as createStage};
