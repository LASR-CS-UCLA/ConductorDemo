window.name = "_thewindow";
browser = navigator.appName;
os = navigator.platform;
ie = "Microsoft Internet Explorer";
netscape = "Netscape";
mac = "MacPPC"

if(browser == netscape && os != mac) {
   document.write('<link rel=stylesheet type="text/css" href="http://espn.go.com/insertfiles/css/main_index_nn.css" title=master>');
} else if(browser == netscape && os == mac) {
   document.write('<link rel=stylesheet type="text/css" href="http://espn.go.com/insertfiles/css/main_index_nn_mac.css" title=master>');
} else if(browser == ie && os == mac) {
   document.write('<link rel=stylesheet type="text/css" href="http://espn.go.com/insertfiles/css/main_index_ie_mac.css" title=master>');
} else {
   document.write('<link rel=stylesheet type="text/css" href="http://espn.go.com/insertfiles/css/main_index.css" title=master>');
}

ns4 = (document.layers)? true:false
ie4 = (document.all)? true:false
function target(page) {
  if (ns4) {
     document.ADspotb.document.ADfosz.src = page;
  }
  else if (ie4) {
     parent.ADfosz.document.location = page;
  }
}
if(!window.saveInnerWidth) {
window.onresize = resize;
window.saveInnerWidth = window.innerWidth;
window.saveInnerHeight = window.innerHeight;
}
function resize() {
if (saveInnerWidth < window.innerWidth ||
saveInnerWidth > window.innerWidth ||
saveInnerHeight > window.innerHeight ||
saveInnerHeight < window.innerHeight )
{
window.history.go(0)
}
}

function show(tab) {
if (browser == netscape) {
document.layers[tab].visibility = 'visible';
}
else if (browser == ie) {
document.all[tab].style.visibility = 'visible';
}
}
function hide(tab) {
if (browser == netscape) {
document.layers[tab].visibility = 'hidden';
}
else if (browser == ie) {
document.all[tab].style.visibility = 'hidden';
}
}
function display(tab, tabCookieSport) {
for (var i = 0; i < tabs.length; i++) {
if (tabs[i] == tab) {
show(tabs[i]);
show(datas[i]);
}
else {
hide(tabs[i]);
hide(datas[i]);
}
}
}
function displayAir(tab, tabCookieAir) {
for (var i = 0; i < airs.length; i++) {
if (airs[i] == tab) {
show(airs[i]);
show(times[i]);
}
else {
hide(airs[i]);
hide(times[i]);
}
}
}