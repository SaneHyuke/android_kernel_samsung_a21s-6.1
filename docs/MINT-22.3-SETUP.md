# Ambiente no Linux Mint 22.3 — A21s 6.1

Passo a passo para sair do Windows e continuar o port no Mint 22.3
(base Ubuntu 24.04, clang 18 nos repositórios).

> **Faça isto antes de formatar:** confira se `E:\A21s-docs\` existe no
> pendrive Ventoy (esta pasta foi copiada para lá). Se você ainda precisa do
> Odin para gravar o aparelho, **não apague o único Windows** sem ter um plano
> B (dual boot, VM ou outro PC). O `heimdall` no Linux funciona, mas o suporte
> a modelos Samsung novos é irregular.

---

## 0. O que vai ser instalado

| Item | Para quê |
|---|---|
| `build-essential`, `bc`, `bison`, `flex` | build do kernel |
| `libssl-dev`, `libelf-dev`, `libncurses-dev` | Kconfig, módulos assinados, menuconfig |
| `python3`, `git`, `curl`, `wget`, `ca-certificates` | scripts e clone |
| `zip`, `unzip`, `cpio`, `rsync`, `zstd`, `tar`, `gzip` | empacotamento |
| `device-tree-compiler` | `dtc` (DTB e DTBO com `-@`) |
| `ccache`, `dwarves`, `kmod` | cache, pahole/BTF, `depmod` |
| `clang`, `lld`, `llvm` | fallback de toolchain (clang 18) |
| `gh` | login no GitHub para o repositório privado |
| `adb`, `fastboot` (ou `android-sdk-platform-tools`) | logs e flash |
| `heimdall-flash` | alternativa ao Odin no Linux (com cautela) |

Espaço em disco: **60 GB livres** é confortável (fonte ~5 GB + build ~20 GB).
Com 8 GB de RAM, use `JOBS=4` ou `JOBS=6`; `-j$(nproc)` em CPU com muitos
núcleos pode estourar a memória.

---

## 1. Atualizar e instalar dependências

```bash
sudo apt update
sudo apt full-upgrade -y

sudo apt install -y \
  build-essential bc bison flex libssl-dev libelf-dev libncurses-dev \
  python3 git curl wget ca-certificates zip unzip cpio rsync zstd \
  device-tree-compiler ccache dwarves kmod \
  clang lld llvm gh

# ferramentas de Android (se algum pacote acima não existir, use estes)
sudo apt install -y adb fastboot || sudo apt install -y android-sdk-platform-tools
sudo apt install -y heimdall-flash
```

Verificação rápida:

```bash
clang --version
ld.lld --version
dtc --version
make --version | head -n1
zip -v | head -n1
python3 --version
```

O `clang` do Mint 22.3 é o 18. O `build_kernel.sh` aceita clang ≥ 17; o ideal
continua sendo o AOSP `clang-r614150`, que o projeto usa no CI.

---

## 2. Configurar git e autenticar no GitHub (repo privado)

O repositório é privado. O cache de credenciais do Windows **não** vai junto.

### Opção A — GitHub CLI (recomendado)

```bash
gh auth login
# GitHub.com → HTTPS → Login with a web browser
gh auth setup-git
gh auth status
```

### Opção B — token pessoal (PAT)

1. Crie um token clássico em <https://github.com/settings/tokens> com escopo
   `repo`.
2. Configure:

```bash
git config --global user.name  "SaneHyuke"
git config --global user.email "seu-email@exemplo.com"
git config --global credential.helper store   # grava em texto puro; use gh se puder
```

No primeiro `git clone`, usuário `SaneHyuke` e senha = **o token**, não a senha
da conta.

### Opção C — chave SSH

Se você já tem `~/.ssh/id_ed25519`, copie a pasta do Windows para o Mint e
adicione a chave em GitHub → Settings → SSH keys. Depois use a URL
`git@github.com:SaneHyuke/...`.

---

## 3. Toolchain AOSP (clang-r614150)

O repositório `SaneHyuke/toolchains` é público e tem o script de download.

```bash
mkdir -p ~/android/a21s
cd ~/android/a21s

git clone https://github.com/SaneHyuke/toolchains.git
~/android/a21s/toolchains/fetch-clang.sh clang-r614150

export CLANG_DIR="$HOME/android/a21s/toolchains/clang/host/linux-x86/clang-r614150"
export PATH="$CLANG_DIR/bin:$PATH"
clang --version
```

O download tem ~3,8 GB. Se falhar (rate limit/rede), use o clang do sistema:

```bash
sudo apt install -y clang lld llvm
# não defina CLANG_DIR; o build_kernel.sh usa o clang do PATH
```

Adicione o `CLANG_DIR` ao `~/.bashrc` se quiser persistir:

```bash
echo 'export CLANG_DIR="$HOME/android/a21s/toolchains/clang/host/linux-x86/clang-r614150"' >> ~/.bashrc
echo 'export PATH="$CLANG_DIR/bin:$PATH"' >> ~/.bashrc
```

---

## 4. Clonar o kernel

No Linux o checkout completo funciona (o problema do `aux.c` é só do Windows).

```bash
cd ~/android/a21s
git clone https://github.com/SaneHyuke/android_kernel_samsung_a21s-6.1.git kernel
cd kernel
git switch bringup/a21s-non-gki
git log -1 --oneline
```

Se o `git switch` reclamar, confirme que a branch existe:

```bash
git branch -a
```

---

## 5. Compilar

```bash
cd ~/android/a21s/kernel
chmod +x build_kernel.sh tools/pack_anykernel.sh
JOBS=$(nproc) ./build_kernel.sh
```

Se tiver 8 GB de RAM e muitos núcleos:

```bash
JOBS=4 ./build_kernel.sh
```

O script:

1. aplica `exynos850-a21snsxx_defconfig`;
2. compila `Image.gz`, `exynos/exynos3830.dtb` e módulos;
3. compila os 5 `.dtbo` de `arch/arm64/boot/dts/samsung/a21s/` com `dtc -@`;
4. instala módulos em `out/a21s/modules` e gera `a21s-modules.tar.gz`;
5. empacota o AnyKernel3 em `out/a21s/`.

Saídas principais:

| Arquivo | Uso |
|---|---|
| `out/a21s/A21S-AnyKernel3.zip` | flash via recovery |
| `out/a21s/A21S-AnyKernel3.tar.gz` | pacote alternativo |
| `out/a21s/a21s-modules.tar.gz` | módulos |
| `arch/arm64/boot/Image.gz` | kernel |
| `arch/arm64/boot/dts/exynos/exynos3830.dtb` | DTB base |
| `arch/arm64/boot/dts/samsung/a21s/*.dtbo` | overlays |

### Build manual (equivalente)

```bash
export ARCH=arm64
export LLVM=1
export LLVM_IAS=1
export DTC_FLAGS="-@"

make ARCH=arm64 LLVM=1 exynos850-a21snsxx_defconfig
make ARCH=arm64 LLVM=1 -j"$(nproc)" Image.gz exynos/exynos3830.dtb modules

scripts/dtc/dtc $DTC_FLAGS -I dts -O dtb \
  -o arch/arm64/boot/dts/samsung/a21s/a21s_eur_open_w00_r01.dtbo \
  arch/arm64/boot/dts/samsung/a21s/a21s_eur_open_w00_r01.dts

make ARCH=arm64 LLVM=1 INSTALL_MOD_PATH=out/a21s/modules modules_install
```

---

## 6. Gravar no aparelho

Pré-requisitos: bootloader destravado, OEM unlock habilitado, dados serão
apagados no primeiro destrave.

### AnyKernel3 (recovery)

1. Copie `out/a21s/A21S-AnyKernel3.zip` para o cartão SD / armazenamento.
2. Boot no recovery (TWRP ou equivalente para SM-A217F).
3. Flash do zip, reboot.

### Odin tar (Windows/VM)

O workflow do GitHub tem a opção `odin.tar`, mas exige um `boot.img` **já
atualizado com este kernel** — `Image.gz` sozinho não serve.

### Heimdall (Linux)

```bash
sudo apt install -y heimdall-flash
heimdall print-pit --no-reboot     # só leia, não grave ainda
```

Confirme o nome da partição de boot no PIT antes de qualquer flash. O suporte
do Heimdall a Exynos 850/A21s pode variar; se falhar, use Odin em Windows/VM.
**Não flash PIT/bootloader sem certeza.**

### Logs

```bash
adb devices
adb shell dmesg | grep -iE 's2mu106|et5xx|scsc|cpif|sma1303|isg5320|fimc|panel'
adb shell su -c 'cat /sys/fs/pstore/console-ramoops-0'
```

Em Samsung, `dmesg` pode exigir root. `pstore`/ramoops é o caminho para panic
sem UART.

---

## 7. Restaurar esta documentação no repositório

Depois de montar o pendrive (o label pode ser `Ventoy`, `USB`, etc.):

```bash
ls /media/$USER
cp -r "/media/$USER/Ventoy/A21s-docs/." ~/android/a21s/kernel/docs/
cd ~/android/a21s/kernel
git status
git add docs
git commit -m "docs: add A21s 6.1 porting analysis and Mint setup guide"
git push origin bringup/a21s-non-gki
```

Se preferir não commitar direto na branch de bringup:

```bash
git switch -c docs/a21s-porting
git add docs
git commit -m "docs: add A21s 6.1 porting analysis and Mint setup guide"
git push -u origin docs/a21s-porting
```

Depois abra o PR no GitHub.

---

## 8. Checklist pós-instalação

- [ ] `gh auth status` mostra a conta correta
- [ ] `git clone` do repositório privado funciona
- [ ] `clang --version` ≥ 17 (ideal: `clang-r614150`)
- [ ] `ld.lld`, `llvm-ar`, `llvm-nm`, `dtc`, `zip`, `depmod` no `PATH`
- [ ] `./build_kernel.sh` termina sem erro
- [ ] `out/a21s/A21S-AnyKernel3.zip` existe e tem tamanho plausível
- [ ] os 5 `.dtbo` foram gerados
- [ ] `dtc -I dtb -O dts ... | grep ffffffff` não retorna nada (depois de resolver os phandles)
- [ ] `docs/` restaurado e commitado

---

## 9. Solução de problemas

| Sintoma | Causa | Solução |
|---|---|---|
| `ERROR: clang toolchain not found` | `CLANG_DIR` inválido e clang fora do PATH | exportar `CLANG_DIR` ou `sudo apt install clang lld llvm` |
| `clang: command not found` após exportar | caminho errado | `ls $CLANG_DIR/bin/clang` |
| `ld.lld: not found` | `lld` não instalado | `sudo apt install lld` |
| `dtc: not found` | falta `device-tree-compiler` | `sudo apt install device-tree-compiler` |
| `No space left on device` | build + fonte + módulos | liberar ≥ 60 GB ou usar `O=../build-a21s` |
| build morre por OOM | `-j$(nproc)` com pouca RAM | `JOBS=4 ./build_kernel.sh` |
| `git clone` pede senha e falha | repo privado sem auth | `gh auth login` + `gh auth setup-git` |
| `Permission denied (publickey)` | SSH sem chave cadastrada | usar HTTPS/PAT ou cadastrar a chave |
| `make: *** No rule to make target 'exynos/exynos3830.dtb'` | defconfig/target errado | conferir `ARCH=arm64` e o nome do DTS |
| tela preta após flash | DTB/DTBO com phandle não resolvido ou painel errado | voltar boot stock, revisar §15 do API-NOTES |
| `aux.c` | só acontece no Windows | no Linux não é problema |

---

## 10. Observações específicas do Mint

- O Mint 22.3 usa um kernel HWE recente (6.14 na base Ubuntu 24.04.3) no host;
  isso **não** interfere no build cruzado arm64.
- Não é preciso Secure Boot desligado para compilar; só para carregar módulos
  assinados no host, o que não é o caso.
- `ccache` é opcional. Para usar:
  ```bash
  export CCACHE_DIR="$HOME/.ccache-a21s"
  export CC="ccache clang"
  ```
  Mas o `build_kernel.sh` já passa `LLVM=1`; só ative se souber o que está
  fazendo.
- O filesystem ext4 é case-sensitive. Nomes de arquivo do kernel são OK.
- Se for dual boot, o Windows continua disponível para Odin; se for instalar
  por cima, providencie um plano B para flash.

---

## 11. Próximos passos depois do build

1. Commit desta documentação.
2. P0: habilitar o painel correto e resolver os phandles dos overlays.
3. Primeiro boot com display e log via `pstore`.
4. Seguir a ordem do [README](README.md): S2MU106 → fingerprint → sensores →
   NFC → áudio → SCSC → CPIF → câmera.

O detalhe de cada driver está em
[A21S-6.1-PORTING-CHECKLIST.md](A21S-6.1-PORTING-CHECKLIST.md).
