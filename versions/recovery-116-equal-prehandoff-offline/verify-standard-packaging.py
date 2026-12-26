from pathlib import Path
import hashlib, json, struct
import sys
root=Path(sys.argv[1])
img=(root/'Mu-beyond1lte.img').read_bytes()
assert img[:8]==b'ANDROID!'
kernel_size,kernel_addr,ramdisk_size,ramdisk_addr,second_size,second_addr,tags_addr,page_size,header_version,os_version=struct.unpack_from('<10I',img,8)
assert header_version==1 and page_size>0 and second_size==0
align=lambda n:(n+page_size-1)//page_size*page_size
kernel=(root/'Build/beyond1ltePkg/beyond1lte-kernel').read_bytes()
shim=(root/'BootShim/BootShim.bin').read_bytes()
fd=(root/'Build/beyond1ltePkg/DEBUG_CLANGPDB/FV/SILICIUM_UEFI.fd').read_bytes()
dtb=(root/'Resources/DTBs/beyond1lte.dtb').read_bytes()
ramdisk=(root/'Resources/ramdisk').read_bytes()
assert kernel==shim+fd+dtb
assert kernel_size==len(kernel) and img[page_size:page_size+kernel_size]==kernel
ramdisk_off=page_size+align(kernel_size)
assert ramdisk_size==len(ramdisk) and img[ramdisk_off:ramdisk_off+ramdisk_size]==ramdisk
assert len(img)==ramdisk_off+align(ramdisk_size)
assert not any(img[page_size+kernel_size:ramdisk_off])
assert not any(img[ramdisk_off+ramdisk_size:])
receipt={'scope':'read-only offline structural consistency, not signing/acceptance/runtime, not deployable proof','magic':'ANDROID!','header_version':header_version,'page_size':page_size,'kernel_size':kernel_size,'ramdisk_size':ramdisk_size,'second_size':second_size,'total_bytes':len(img),'sha256':hashlib.sha256(img).hexdigest(),'checks':{'exact_shim_fd_dtb':True,'exact_ramdisk':True,'zero_padding':True,'expected_size_no_extra_payload':True}}
(root/'structural-verification.json').write_text(json.dumps(receipt,indent=2)+'\n')
print(json.dumps(receipt,indent=2))


