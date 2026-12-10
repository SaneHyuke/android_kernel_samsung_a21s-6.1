### AnyKernel3 Ramdisk Mod Script
## osm0sis @ xda-developers

### AnyKernel setup
# global properties
properties() { '
kernel.string=A21s 6.1 (NonGKI) for Samsung Galaxy A21s (SM-A217 / Exynos 850)
do.devicecheck=1
do.modules=0
do.systemless=1
do.cleanup=1
do.cleanuponabort=0
device.name1=a21s
device.name2=a21snsxx
device.name3=SM-A217F
device.name4=SM-A217M
device.name5=SM-A217N
supported.versions=
supported.patchlevels=
supported.vendorpatchlevels=
'; } # end properties


### AnyKernel install
## boot files attributes
boot_attributes() {
set_perm_recursive 0 0 755 644 $RAMDISK/*;
set_perm_recursive 0 0 750 750 $RAMDISK/init* $RAMDISK/sbin;
} # end attributes

# boot shell variables
BLOCK=auto;
IS_SLOT_DEVICE=auto;
RAMDISK_COMPRESSION=auto;
PATCH_VBMETA_FLAG=auto;

# import functions/variables and setup patching - see for reference (DO NOT REMOVE)
. tools/ak3-core.sh;

# boot install
split_boot;

if [ -f "$AKHOME/Image.gz" ]; then
  ui_print "Installing Image.gz...";
  mv -f "$AKHOME/Image.gz" "$SPLITIMG/kernel";
elif [ -f "$AKHOME/Image" ]; then
  ui_print "Installing Image...";
  mv -f "$AKHOME/Image" "$SPLITIMG/kernel";
else
  abort "No kernel image found in package!";
fi

flash_boot;
## end boot install
