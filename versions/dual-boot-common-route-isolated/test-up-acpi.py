import pathlib,subprocess
p=pathlib.Path(__file__).parent
subprocess.run(['gcc','-std=c11','-Wall','-Wextra','-Werror','test_up_acpi_builder.c','-o','/tmp/g973-up-acpi-builder-test'],check=True,cwd=p)
subprocess.run(['/tmp/g973-up-acpi-builder-test'],check=True,cwd=p)
for name in ['fixture-fadt.bin','fixture-madt.bin','fixture-gtdt.bin','fixture-xsdt.bin','fixture-rsdp.bin','fixture-dsdt.aml']:
 r=subprocess.run(['iasl','-d',name],cwd=p,text=True,capture_output=True)
 (p/(name+'.log')).write_text(r.stdout+r.stderr+f'\nRC={r.returncode}\n')
 print(name,'iASL RC',r.returncode)
