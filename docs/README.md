# A21s (SM-A217) — port do kernel 6.1 NonGKI

Documentação de análise gerada em **2026-12-11** a partir da árvore privada
`SaneHyuke/android_kernel_samsung_a21s-6.1` (branch `bringup/a21s-non-gki`,
HEAD `8c77b10`) e comparada com as referências 4.19 e 5.10 da mesma família.

> **Persistência:** esta pasta foi copiada para o pendrive Ventoy em
> `E:\A21s-docs\` porque o Windows será substituído pelo Mint 22.3.
> Depois de instalar, copie de volta para `docs/` no clone do repositório e
> faça commit (instruções no fim do `MINT-22.3-SETUP.md`).

---

## Índice

| Arquivo | Para que serve |
|---|---|
| [MINT-22.3-SETUP.md](MINT-22.3-SETUP.md) | Instalar o ambiente, autenticar no GitHub, clonar, compilar e gravar no aparelho |
| [A21S-6.1-PORTING-CHECKLIST.md](A21S-6.1-PORTING-CHECKLIST.md) | Checklist por driver: origem, destino, Kconfig/defconfig, DTS, APIs e critério de pronto |
| [A21S-HARDWARE-INVENTORY.md](A21S-HARDWARE-INVENTORY.md) | Mapa de hardware do A21s: nós DTS, endereços, compatibles e o que cada um exige |
| [A21S-6.1-API-NOTES.md](A21S-6.1-API-NOTES.md) | Mudanças de API 4.19/5.10 → 6.1 que quebram a compilação, com o que já foi verificado nesta árvore |
| [appendix/A21S-DEFCONFIG-DIFF.md](appendix/A21S-DEFCONFIG-DIFF.md) | Lista bruta dos 1317 símbolos ausentes + 8 novos (material de consulta, não copiar) |

---

## Estado em uma tela

| Item | Estado |
|---|---|
| Compila `Image.gz` + `exynos3830.dtb` + módulos | ✅ |
| Boot validado no aparelho | ❌ nunca testado em hardware |
| Display DPU30 + painéis | 🟡 driver pronto, **nenhum painel A21S habilitado** no defconfig |
| Touch | ✅ Himax 83112, Novatek NT36525 e Synaptics TD4150 `=y` |
| PMIC principal S2MPU12 | ✅ |
| Carga / bateria / MUIC / USBPD / haptic (S2MU106) | ❌ |
| Fingerprint eT5xx (ET520) | ❌ |
| Sensores (SSP + ISG5320A) | 🟡 fonte ISG5320A existe, mas desligada; SSP sem driver |
| NFC (sec-nfc / PN547) | ❌ |
| Áudio (SMA1303 + AUD3004X + ABOX) | ❌ |
| Wi-Fi / Bluetooth (SCSC) | ❌ |
| Modem / GNSS (CPIF / S5000AP) | ❌ |
| Câmera (fimc-is + 6 sensores) | ❌ |

### Bloqueios P0 (antes de portar qualquer driver novo)

1. **Habilitar pelo menos um painel A21S** no defconfig. Os Kconfigs existem,
   mas nenhum `CONFIG_EXYNOS_DECON_LCD_*_A21S` está `=y`.
   O stock define três `decon_board` (HX83104, NT36575, TD4150) e escolhe em
   runtime pelo `panel_type`/`lcdtype` do bootloader.
2. **Resolver os placeholders dos overlays.** Os `.dts`/`.dtbo` de
   `arch/arm64/boot/dts/samsung/a21s/` ainda têm
   `phandle = <0xffffffff>` e `target = <0xffffffff>`. Nenhum nó novo fará
   probe enquanto isso não for resolvido contra a base `exynos3830.dts`.
3. **Defconfig é boot-minimal** (490 linhas contra 5992 da referência 4.19).
   Adicionar por bloco/subsistema, nunca colando o diff bruto.
4. **Sem validação em hardware.** O único marco é
   `8abf84f a21s: first successful 6.1 Image link` — link de compilação,
   não boot.

---

## Ordem recomendada de trabalho

Baseada no que já existe na árvore e no que o aparelho precisa para virar uso diário.

| Ordem | Bloco | Por quê |
|---|---|---|
| 1 | Boot com display + DTS resolvido | Sem tela não há como depurar nada no aparelho |
| 2 | S2MU106: charger, fuelgauge, MUIC, USBPD, haptic, sec_battery, ABC, thermistor | Energia, bateria e vibração; dependência de vários outros blocos |
| 3 | Fingerprint eT5xx | Isolado, baixo risco, alto valor percebido |
| 4 | Sensores: ISG5320A + SSP core + firmware | Também relativamente isolado |
| 5 | NFC sec-nfc/PN547 | Pequeno e isolado |
| 6 | Áudio: codecs SMA1303/AUD3004X primeiro, ABOX depois | ABOX é o item caro; separar permite validar I2S antes |
| 7 | SCSC core/platform → WLAN → BT | Maior risco de API (`cfg80211` 4.19 → 6.1) |
| 8 | CPIF modem + GNSS | Precisa de firmware/secure world e RIL |
| 9 | Câmera fimc-is | 902 arquivos, V4L2/media, firmware; deixar por último |

Detalhes, arquivos de origem/destino e critérios de "pronto" estão no
[A21S-6.1-PORTING-CHECKLIST.md](A21S-6.1-PORTING-CHECKLIST.md).

---

## Referências usadas

| Ref | Commit | Papel |
|---|---|---|
| `SaneHyuke/android_kernel_samsung_a21s-6.1` (privado), `bringup/a21s-non-gki` | `8c77b10` | Árvore alvo (base ACK `android14-6.1-2026-09_r1`) |
| `DozNaka/KawaKernel-A217X`, branch `A12` | `5e3a9ee` (4.19.162) | Árvore **real do A21s**: board DTS, defconfig e drivers vendor completos |
| `rsuntk/android_kernel_samsung_exynos850-5.10`, `android13-5.10-lts` | `07c045e` (5.10.276) | Mesma geração, APIs mais próximas do 6.1 |

Método: `git ls-tree` / `git show` em clones parciais (`--filter=blob:none`),
porque `drivers/gpu/drm/nouveau/nvkm/subdev/i2c/aux.c` é nome reservado no
Windows. Nada foi compilado nem gravado no aparelho nesta análise.

---

## Evidências e limites desta análise

- O repositório é **privado** (a URL pública responde 404); o acesso foi feito
  com as credenciais já cacheadas nesta máquina Windows.
- Branch `bringup/a21s-non-gki`, HEAD `8c77b10`
  (`a21s: panel: fix gpio request error log argument order`, 2026-12-10),
  com 137 commits desde 2026-12-07.
- O marco `8abf84f a21s: first successful 6.1 Image link` é **link de
  compilação**, não boot.
- Não há, no histórico, nenhum log de boot, `dmesg`, foto de tela ou teste de
  hardware. Portanto "compila" ≠ "funciona".
- Nada foi compilado nem gravado no aparelho durante esta análise; os dados
  vêm de `git show`/`git ls-tree` e de parse dos DTS.
- O checkout no Windows falha por causa de
  `drivers/gpu/drm/nouveau/nvkm/subdev/i2c/aux.c` (nome reservado). No Linux
  isso não acontece.

---

## Regras que valem para todo o port

1. **Uma fonte não basta.** Pinagem, regulador, IRQ e endereço I2C precisam de
   duas fontes independentes: DTS stock do próprio A21s, kernel 4.19/5.10 do
   mesmo modelo (Kawa) e/ou Samsung Open Source da build exata.
2. **Nunca copiar de M12/A13/A12s por "SoC parecido".** O A21s tem S2MU106,
   eT5xx, ISG5320A e câmeras diferentes.
3. **Não ligar `status = "okay"` para testar.** GPIO/regulador errado pode
   danificar o aparelho.
4. **Firmware proprietário** (sensorhub, SCSC, modem, câmera, ABOX `ext-bin`)
   deve ir em `/vendor`, não embutido no `Image`.
5. **Um subsistema por PR**, sem refactor misturado, para permitir `git bisect`.
