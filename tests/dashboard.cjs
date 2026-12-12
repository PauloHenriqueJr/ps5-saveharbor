// Run with Playwright and Chrome. No console or live account is contacted.
const { chromium } = require('playwright');
const assert = require('node:assert/strict');
(async()=>{
  const browser = await chromium.launch({channel:'chrome'});
  try {
    const page = await browser.newPage({locale:'pt-BR'});
    page.setDefaultTimeout(3200);
    const errors = [];
    page.on('pageerror',e=>errors.push(e.message));
    const writes = [];
    let online = true;
    const config = {interval:60,ps4:true,ps5:true,max_mb:4096,daily:2,history_days:3,paths:['/example'],gdrive:false,gdrive_folder:'Harbor'};
    await page.route('**/*',route=>{
      const req=route.request(), path=new URL(req.url()).pathname;
      if (path==='/') return route.fulfill({path:'web/index.html',contentType:'text/html'});
      if (!online) return route.abort();
      const body=new URLSearchParams(req.postData()||'');
      if (req.method()==='POST') writes.push([path,body]);
      const data={
        '/api/status':{state:'running',version:'test',usb_root:'/mnt/usb1',usb_free:75,usb_total:100,next_in:48},
        '/api/language':{language:body.get('language')||'pt-BR'},
        '/api/config':req.method()==='GET'?config:{ok:'Settings saved'},
        '/api/gdrive/status':{configured:true,connected:true},
        '/api/restore/list':{saves:[],files:[{path:'/example/<b>text</b>',in_backup:true,versions:[{id:'old',label:'Yesterday'}]}],status:{}},
        '/api/usb':{mounts:[{root:'/mnt/usb1',mounted:true,selected:true,free:75,total:100}]},
        '/api/log':{lines:['test']},
        '/api/backup':{ok:'Backup pass requested'}
      };
      return route.fulfill({json:data[path]||{}});
    });
    await page.goto('http://localhost/');
    await page.waitForFunction(()=>document.querySelector('#percent').textContent==='75%');
    assert(await page.evaluate(()=>document.querySelectorAll('[id]').length===new Set(Array.from(document.querySelectorAll('[id]'),e=>e.id)).size));
    for (const width of [1280,375]) {
      await page.setViewportSize({width,height:820});
      for(const section of ['storage','logsec','restore','settings','gdrive','status']){
        await page.click('a[href="#'+section+'"]');
        await page.waitForSelector('#'+section+':visible');
        assert.equal(await page.locator('section:visible').count(),1);
        assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth));
      }
    }
    for (const code of ['fr','es','en','pt-BR']){
      await page.click('#language');
      await page.keyboard.press('ArrowDown');
      await page.keyboard.press('Escape');
      assert(await page.isHidden('#localeMenu'));
      await page.click('#language');
      await page.click('[data-code="'+code+'"]');
      await page.waitForSelector('#language:not([aria-busy])');
      assert(await page.isHidden('#localeMenu'));
      assert.equal(await page.getAttribute('html','lang'),code);
      assert.equal(writes.at(-1)[1].get('language'),code);
    }
    await page.click('[href="#settings"]');
    await page.fill('#interval','5');
    await page.click('[href="#gdrive"]');
    await page.check('#uploadEnabled');
    await page.click('#saveDrive');
    await page.waitForSelector('#gdMsg.ok');
    assert.equal(writes.at(-1)[1].get('gdrive'),'on');
    assert.equal(writes.at(-1)[1].get('interval'),'60');
    await page.click('[href="#restore"]');
    await page.selectOption('#rfiles select','old');
    await page.waitForTimeout(5300);
    assert.equal(await page.inputValue('#rfiles select'),'old');
    assert.equal(await page.locator('#rfiles b').count(),0);
    await page.click('[href="#status"]');
    await page.click('#backupNow');
    await page.waitForSelector('#backupMsg.ok');
    online=false;
    await page.click('[href="#storage"]');
    await page.waitForSelector('#offline:visible');
    online=true;
    await page.click('[href="#status"]');
    await page.waitForSelector('#offline',{state:'hidden'});
    // A browser fragment change resets focus to the document on Chrome.
    await page.evaluate(()=>{
      window.press=-1;
      Object.defineProperty(navigator,'getGamepads',{value:()=>[{
        mapping:'standard',axes:[0,0],
        buttons:Array.from({length:16},(_,i)=>({pressed:window.press===i}))
      }]});
    });
    await page.click('#padToggle');
    async function frame(key){
      await page.evaluate(i=>new Promise(resolve=>{
        window.press=i;
        requestAnimationFrame(()=>requestAnimationFrame(()=>resolve()));
      }),key);
    }
    await frame(-1);
    for(const key of [5,4,12,0,13,0]){
      await frame(key); await frame(-1);
    }
    await page.waitForSelector('html[lang=es]');
    assert.deepEqual(errors,[]);
    console.log('Dashboard OK');
  } finally {await browser.close();}
})().catch(e=>{console.error(e);process.exitCode=1;});
