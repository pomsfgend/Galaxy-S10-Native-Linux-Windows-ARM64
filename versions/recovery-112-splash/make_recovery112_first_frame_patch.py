import pathlib,hashlib,difflib,json
p=pathlib.Path(__file__).parent
base=p/'recovery112-baseline'; targets={'BootManager.c':'f9075730850d491fcebf348ccdbc0351a5f128fdd170ee07b75d1c1dd085a9bb','BootManagerLib.inf':'82a0a82d91845091fc1f676e9f4ffa233ff728423748b725a5f928ecac620af9'}
sha=lambda b:hashlib.sha256(b).hexdigest()
old={k:(base/k).read_bytes() for k in targets}; assert all(sha(old[k])==targets[k] for k in targets)
new={k:old[k].decode('utf-8') for k in old}
def one(s,a,b):
 assert s.count(a)==1, a
 return s.replace(a,b,1)
s=new['BootManager.c'];s=one(s,'#include "G973fMenuKeyboard.h"\n','#include "G973fMenuKeyboard.h"\n#include "G973fSplashGop.h"\n#include "G973fSplashAsset.h"\n')
point='  // Register Key Callback\n'
s=one(s,point,'''  // Optional cosmetic first keyframe. The ordinary boot graphic and all errors
  // remain authoritative. No wait or animation callback: key prompts must never
  // be overwritten by a full-screen frame. This older BDS has no proven safe
  // asynchronous draw interval before its normal UI takes ownership.
  if (!EFI_ERROR (Status) && GopProtocol != NULL) {
    gs_pixel *SplashPixels = AllocatePool (GS_PIXELS * sizeof (gs_pixel));
    if (SplashPixels != NULL) {
      G973F_SPLASH_GOP Splash;
      EFI_STATUS SplashStatus = G973fSplashBegin (&Splash, GopProtocol, SplashPixels,
                                                 GS_PIXELS, gG973fSplashAsset,
                                                 gG973fSplashAssetSize);
      if (!EFI_ERROR (SplashStatus)) {
        SplashStatus = G973fSplashTick (&Splash, 0, FALSE);
      }
      G973fSplashEnd (&Splash);
      FreePool (SplashPixels);
      if (EFI_ERROR (SplashStatus)) {
        // A failed Blt may be partial; restore the ordinary graphic, then show errors.
        EFI_STATUS RestoreStatus = DisplayBootGraphic (BG_SYSTEM_LOGO);
        DEBUG ((EFI_D_ERROR, "%a: Optional splash skipped: %r (restore %r)\\n",
                __FUNCTION__, SplashStatus, RestoreStatus));
      }
    } else {
      DEBUG ((EFI_D_ERROR, "%a: Optional splash buffer unavailable\\n", __FUNCTION__));
    }
  }

'''+point)
new['BootManager.c']=s
new['BootManagerLib.inf']=one(new['BootManagerLib.inf'],'  BootManager.c\n','  BootManager.c\n  splash_player.c\n  G973fSplashGop.c\n  G973fSplashAsset.c\n')
patch=''.join(''.join(difflib.unified_diff(old[k].decode().splitlines(keepends=True),new[k].splitlines(keepends=True),fromfile='a/'+k,tofile='b/'+k)) for k in targets)
(p/'recovery112-first-frame.patch').write_text(patch,encoding='utf-8',newline='\n')
manifest={'baseline_commit':'96d84defd36bc14748b9d5655cdb9aa9ac7e8035','before':targets,'after':{k:sha(new[k].encode()) for k in targets},'patch_sha256':sha(patch.encode()),'component_inputs':{k:sha((p/k).read_bytes()) for k in ['splash_player.c','splash_player.h','G973fSplashGop.c','G973fSplashGop.h','G973fSplashAsset.c','G973fSplashAsset.h']},'scope':'VISUAL_FIRST_FRAME_ONLY_OLDER_BASELINE_NOT_BUILT'}
(p/'recovery112-first-frame-manifest.json').write_text(json.dumps(manifest,indent=2),encoding='utf-8')
print(json.dumps(manifest,indent=2))
