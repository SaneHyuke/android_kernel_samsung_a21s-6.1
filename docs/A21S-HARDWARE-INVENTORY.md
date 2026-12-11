# A21s (SM-A217) — inventário de hardware

Extraído do overlay stock `a21s_eur_open_w00_r01.dts` (7503 linhas) da
referência 4.19 `DozNaka/KawaKernel-A217X` @ `A12`, e conferido contra a base
`arch/arm64/boot/dts/exynos/exynos3830.dts` da árvore 6.1.

Status: ✅ driver presente e habilitado · 🟡 fonte presente, desligada/incompleta
· ❌ ausente · 🔒 depende de firmware proprietário ou secure world.

> **Atenção:** os overlays stock são decompilados e mantêm
> `phandle = <0xffffffff>` / `target = <0xffffffff>`. O endereço I2C está no
> nome do nó, mas **o barramento (i2c/hsi2c/spi) não está resolvido** — só será
> possível mapear depois de resolver os `target` contra a base ou de cruzar com
> o DTBO original. Ver §10.

---

## 1. Plataforma

| Item | Valor |
|---|---|
| SoC | Samsung Exynos 850 (Exynos 3830), 8× Cortex-A55 |
| Modelo | SM-A217F / SM-A217M / SM-A217F-DS (A21s) |
| Board DTS 6.1 | `arch/arm64/boot/dts/exynos/exynos3830.dts` |
| Overlays | `arch/arm64/boot/dts/samsung/a21s/a21s_eur_open_w00_r{00,01,02,03,06}.dts` |
| Base 6.1 | ACK `android14-6.1-2026-09_r1` (NonGKI) |
| PMIC principal | S2MPU12 (`samsung,s2mpu12mfd`) — já portado ✅ |
| PMIC de carga | S2MU106 (MFD + charger + fuelgauge + USBPD + haptic) ❌ |
| PMIC de câmera | S2MPB03 (`samsung,s2mpb03pmic`, I2C 0x56) ❌ |

Todos os 5 overlays definem os mesmos blocos de hardware; mudam detalhes de
revisão de placa (painel/touch). Não são 5 aparelhos diferentes.

---

## 2. Energia, carga e bateria

| Nó no overlay | Endereço | Compatible | Observação | Status |
|---|---|---|---|---|
| `s2mpu12mfd@00` | 0x00 | `samsung,s2mpu12mfd` | PMIC principal (buck/LDO) | ✅ |
| `s2mu106@3D` | 0x3D | `samsung,s2mu106mfd` | MFD: IRQ, charger, fuelgauge, USBPD, haptic | ❌ |
| `s2mu106-fuelgauge@3B` | 0x3B | `samsung,s2mu106-fuelgauge` | Medidor de carga | ❌ |
| `usbpd-s2mu106@3C` | 0x3C | `s2mu106-usbpd` | USB Power Delivery | ❌ |
| `s2mu106-haptic` | filho de `s2mu106@3D` | `sec,s2mu106-haptic` | Vibrador (não é `dc_vibrator`) | ❌ |
| `s2mu106-charger` | — | `samsung,s2mu106-charger` | Carga | ❌ |
| `battery` | — | `samsung,sec-battery` | Bateria / sysfs | ❌ |
| `s2mpb03_pmic@56` | 0x56 | `samsung,s2mpb03pmic` | Reguladores da câmera | ❌ |
| `sec_abc` | — | `samsung,sec_abc` | Always-on Boot Cause / diagnóstico | ❌ |
| `abc_hub` | — | `samsung,abc_hub` | Hub ABC | ❌ |
| `sec_thermistor@0` | — | `samsung,sec-thermistor` | Temperatura da bateria/placa | ❌ |
| `usb_notifier` | — | `samsung,usb-notifier` | Notificação de USB para o userspace | ❌ |

> `drivers/leds/leds-s2mu106.c` existe na referência, mas o nó de LED não foi
> localizado pelo parser neste overlay. Confirmar antes de portar.

**Ponto crítico:** o A21s usa **S2MU106**, não S2MPS18. A árvore 6.1 tem apenas
`include/linux/mfd/samsung/s2mps18-private.h`, sem driver. Não investir no
S2MPS18 sem confirmar a variante pela revisão da placa.

---

## 3. Display e touch

| Item | Detalhe | Status |
|---|---|---|
| Controlador | DPU30 / DECON (`samsung,exynos9-decon`) | ✅ |
| Painéis suportados | EA8076, TD4150, HX83104, NT36575 (variantes `_A21S`) | 🟡 drivers existem, nenhum `=y` |
| `decon_board` no stock | `decon_board_hx83104`, `decon_board_nt36575`, `decon_board_td4150` (os três definidos) | — |
| Seleção do painel | runtime, por `panel_type` / `lcdtype` do bootloader | — |
| Backlight | `lm36274@11` (`panel_i2c`) | ✅ driver (`leds-lm36274` + `panel_i2c`) |
| Handover do bootloader | `exynos,fb_handover` (reserved-memory `bootloader_fb`) | ✅/🟡 |
| Touch Synaptics | `synaptics_tcm@0`, `synaptics,tcm-spi`, SPI | ✅ `=y` |
| Touch Himax | `himax_ts@1`, `himax,hxcommon`, SPI | ✅ `=y` |
| Touch Novatek | `novatek@2`, `novatek,NVT-ts-spi`, SPI | ✅ `=y` |
| Critérios Novatek | `novatek-mp-criteria-7214@0` | — |

Os três drivers de touch ficam `status = "okay"` no stock; o probe por chip
select elimina os ausentes. O mesmo vale para os `decon_board`.

Os símbolos 6.1 atuais são `CONFIG_TOUCHSCREEN_HIMAX_83112`,
`CONFIG_TOUCHSCREEN_NT36525`, `CONFIG_TOUCHSCREEN_SYNAPTICS_TD4150` — **não**
os nomes antigos do 4.19. Não re-portar touch.

---

## 4. Sensores

| Nó | Endereço | Compatible | Detalhe | Status |
|---|---|---|---|---|
| `isg5320a@28` | 0x28 | `isg5320a` | Grip sensor principal, via I2C-GPIO | 🟡 fonte existe, `# ... is not set` |
| `isg5320a_sub@2C` | 0x2C | `isg5320a_sub` | Grip secundário | 🟡 |
| Sensorhub / SSP | — | integrado aos nós acima | `os-type = "sensorhub/shub_nacho_a21s.bin"` | ❌ core SSP |
| Acelerômetro | — | SSP | LSM6DSL | ❌ |
| Giroscópio | — | SSP | LSM6DSL | ❌ |
| Magnetômetro | — | SSP | AK09918C | ❌ |
| Proximidade | — | SSP | GP2AP110S | ❌ |

Propriedades relevantes no overlay: `ssp-acc-position`, `ssp-mag-position`,
`ssp-prox-thresh`, `ssp-prox-mode-thresh`, `ssp-prox-setting-thresh`,
`ssp-mag-array`.

Firmware: `shub_nacho_a21s.bin` (e `shub_nacho_bl.bin` para o bootloader do
sensorhub). É blob proprietário: preferir `/vendor/firmware` a
`EXTRA_FIRMWARE`.

Não existe nó `ssp@...` separado: o sensorhub é exposto pelos nós `isg5320a*`
na árvore do A21s.

---

## 5. NFC

| Nó | Endereço | Compatible | Status |
|---|---|---|---|
| `sec-nfc@27` | 0x27 | `sec-nfc` | ❌ |

Driver de referência: `drivers/nfc/{sec_nfc.c,pn547.c,pn547.h}` +
`drivers/nfc/nfc_logger/` (opcional, depende do HAL).

---

## 6. Áudio

| Nó | Endereço / barramento | Compatible | Detalhe | Status |
|---|---|---|---|---|
| `sma1303@1e` | 0x1E | `siliconmitus,sma1303` | Amplificador de alto-falante | ❌ |
| `aud3004x@07` | 0x07 em `acpm_mfd_bus@11A50000` | `codec,aud3004x` | Codec principal | ❌ |
| `sound` | — | `samsung,exynos3830-madera` | Card ASoC / ABOX | ❌ |
| `audio-codec-dummy` | — | `snd-soc-dummy` | Codec dummy | ✅ upstream |
| `ext-bin@0` … `ext-bin@7` | — | `samsung,abox-ext-bin` | Blobs de DSP (8 partições) | ❌ 🔒 |
| `sec-audio-debug` | — | `samsung,audio-debug` | Debug de áudio | ❌ |

O bloco de áudio tem duas camadas: codecs (SMA1303 + AUD3004X, viável em
semanas) e ABOX/Madera (mailbox, DMA, EL3 e `ext-bin`, caro). Separar os PRs.

---

## 7. Modem e GNSS

| Nó | Compatible | Observação | Status |
|---|---|---|---|
| `cpif` | `samsung,exynos-cp` | Interface do CP (S5000AP) | ❌ |
| `cp_mailbox` | `samsung,exynos-cp-mailbox` | Mailbox AP↔CP | ❌ |
| `cp_shmem` | `samsung,exynos-cp-shmem` | Link SHMEM (não PCIe) | ❌ |
| `gnss_mailbox` | `samsung,exynos-gnss-mailbox` | Mailbox do GNSS | ❌ |
| `gnssif` | `samsung,exynos-gnss` | Interface GNSS | ❌ |
| `argos` | `samsung,argos` | Coletor de logs do CP | ❌ |

O nó `scsc_wifibt@119C0000` (Wi-Fi/BT) **já está na base 6.1**, não no overlay.
O modem também usa regiões reservadas (`cp_rmem`, `gnss_rmem`) que já existem na
base. O CPIF vendor não é substituível por `remoteproc`.

---

## 8. Câmera

### 8.1 Módulos de sensor (`samsung,sensor-module`)

| Nó | Endereço | Papel |
|---|---|---|
| `is_sensor_gm2@3D` | 0x3D | Traseira principal — S5KGM2 |
| `is_sensor_hi1336@D3` | 0xD3 | Traseira — HI1336 |
| `is_sensor_gc02m1@6E` | 0x6E | Traseira — GC02M1 |
| `is_sensor_gc02m1_macro@A4` | 0xA4 | Macro — GC02M1 |
| `is_sensor_4ha@5A` | 0x5A | Traseira — 4HA |
| `is_sensor_sr846@42` | 0x42 | Frontal — SR846 |

### 8.2 CIS (drivers de sensor)

| Nó | Compatible |
|---|---|
| `is-gm2@3D` | `samsung,exynos-is-cis-gm2` |
| `is-hi1336@D3` | `samsung,exynos-is-cis-hi1336` |
| `is-gc02m1@6E` | `samsung,exynos-is-cis-gc02m1` |
| `is-gc02m1-macro@A4` | `samsung,exynos-is-cis-gc02m1-macro` |
| `is-4ha@5A` | `samsung,exynos-is-cis-4ha` |

### 8.3 Periféricos

| Nó | Compatible | Papel |
|---|---|---|
| `is-actuator@18` | `samsung,exynos-is-actuator-fp5529` | Autofoco FP5529 |
| `fimc-is-flash-s2mu106@17` | `samsung,sensor-flash-s2mu106` | Flash via S2MU106 |
| `rear_eeprom@B0` | `samsung,rear-eeprom-i2c` | EEPROM traseira |
| `rear_eeprom@A8` | `samsung,rear3-eeprom-i2c` | EEPROM traseira 3 |
| `rear_eeprom@A4` | `samsung,rear4-eeprom-i2c` | EEPROM traseira 4 |
| `front_eeprom@A2` | `samsung,front-eeprom-i2c` | EEPROM frontal |

Status geral: ❌. Depende do `fimc-is`/ISP Pablo (902 arquivos), de V4L2/media
e de firmware. É o maior bloco restante.

---

## 9. Diversos

| Nó | Compatible | Papel | Status |
|---|---|---|---|
| `input_booster` | `input_booster` | Boost de CPU por input | 🟡 verificar se é só header |
| `secgpio_dvs` | `samsung,exynos850-secgpio-dvs` | DVFS de GPIO | 🟡 |
| `oscclk` | `samsung,exynos3830-oscclk` | Clock de oscilador | ✅ |
| `gpio_keys` | `gpio-keys` | Teclas físicas | ✅ |
| `android/firmware` | `android,firmware` | Metadados Android | ✅ |
| `vbmeta` | `android,vbmeta` | Metadados AVB | ✅ |
| `exynos_rgt` | `samsung,exynos-rgt` | Rate group table | ✅ |
| `secure_camera*` | `exynos9820-ion` | Heaps ION seguros | ✅/🟡 |

---

## 10. Barramentos da base 6.1

Controladores já descritos em `exynos3830.dts`:

| Tipo | Endereços |
|---|---|
| I2C | `i2c@13830000`, `@13840000`, `@13850000`, `@13860000`, `@13870000`, `@13880000`, `@13890000` |
| HSI2C | `hsi2c@11D00000`, `@11D20000`, `@138A0000`, `@138B0000`, `@138C0000` |
| SPI | `spi@11D00000`, `@11D20000`, `@13940000` |
| ACPM MFD | `acpm_mfd_bus@11A50000` |
| Wi-Fi/BT | `scsc_wifibt@119C0000` (`samsung,scsc_wifibt`) — já na base |

**Como resolver o barramento de cada nó:** os overlays stock têm
`fragment@N { target = <0xffffffff>; __overlay__ { ... } }`. O `target` é o
phandle do controlador. É preciso remapear os phandles na ordem do DTB stock ou
trocar por labels (`&i2c_3 { ... }`) usando a base `exynos3830.dts`.
Sem isso, os nós sobem no barramento errado (ou não sobem).

---

## 11. O que o 6.1 já tem vs. o que falta

| Bloco | Fonte 6.1 | Falta |
|---|---|---|
| Clocks/ACPM/CAL/PM domains | ✅ `drivers/soc/samsung/*`, `drivers/clk/*` | — |
| S2MPU12 | ✅ MFD + regulator | — |
| DPU30 + painéis | ✅ `drivers/video/fbdev/exynos/*` | habilitar painel + DTS |
| Touch | ✅ `drivers/input/touchscreen/*` | — |
| USB DWC3/typec | ✅ | integração com S2MU106 USBPD |
| GPU Mali | ✅ | — |
| ISG5320A | 🟡 fonte sem SSP core | habilitar + firmware |
| S2MU106 | ❌ | tudo |
| eT5xx | ❌ | tudo |
| NFC | ❌ | tudo |
| Áudio | ❌ (só ASoC core) | codecs + ABOX |
| SCSC | ❌ (nó DTS já existe) | driver core/WLAN/BT |
| CPIF/GNSS | ❌ | driver + firmware |
| Câmera | ❌ | fimc-is + CIS + periféricos |
