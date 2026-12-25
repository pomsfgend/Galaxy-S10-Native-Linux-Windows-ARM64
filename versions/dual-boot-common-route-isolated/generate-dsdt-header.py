from pathlib import Path
p=Path(__file__).parent
b=(p/'g973f-up.aml').read_bytes()
assert b[:4]==b'DSDT' and int.from_bytes(b[4:8],'little')==len(b) and sum(b)%256==0
(p/'g973f_up_dsdt_data.h').write_text('/* Generated from original g973f-up.asl with iasl 20230628. */\nstatic const unsigned char g973f_up_dsdt[] = {\n'+','.join(f'0x{x:02x}' for x in b)+'\n};\n')
