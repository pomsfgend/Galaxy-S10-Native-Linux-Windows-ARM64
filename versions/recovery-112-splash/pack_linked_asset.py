import pathlib,hashlib,json
p=pathlib.Path(__file__).parent
b=(p/'splash180.bin').read_bytes(); assert hashlib.sha256(b).hexdigest()=='23857e157eb297dd5b96627b3288ed80543916a14be5a08799cc035e38ceee30'
c='#include <stdint.h>\n#include <stddef.h>\nconst uint8_t gG973fSplashAsset[] = {\n'+''.join('  '+','.join('0x%02x'%x for x in b[i:i+24])+',\n' for i in range(0,len(b),24))+'};\nconst size_t gG973fSplashAssetSize=sizeof(gG973fSplashAsset);\n'
(p/'G973fSplashAsset.c').write_text(c,encoding='ascii')
(p/'G973fSplashAsset.h').write_text('#ifndef G973F_SPLASH_ASSET_H\n#define G973F_SPLASH_ASSET_H\n#include <stdint.h>\n#include <stddef.h>\nextern const uint8_t gG973fSplashAsset[];\nextern const size_t gG973fSplashAssetSize;\n#endif\n',encoding='ascii')
(p/'ASSET-SOURCE-before-build.json').write_text(json.dumps({x:hashlib.sha256((p/x).read_bytes()).hexdigest() for x in ['G973fSplashAsset.c','G973fSplashAsset.h','pack_linked_asset.py','splash180.bin']},indent=2))
print('asset source saved',len(b),len(c))
