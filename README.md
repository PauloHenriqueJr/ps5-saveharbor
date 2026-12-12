<p align="center">
  <img src="notification.png" alt="Logo do SaveHarbor" width="128" height="128" />
</p>

<h1 align="center">SaveHarbor</h1>

<p align="center">
  Backup automático, restauração e painel web/console para saves de PS4 e PS5 em consoles PlayStation 5 desbloqueados.
</p>

<p align="center">
  <a href="https://github.com/PauloHenriqueJr/ps5-saveharbor/releases"><strong>Baixar última versão (Releases)</strong></a> ·
  <a href="https://github.com/PauloHenriqueJr/ps5-saveharbor/actions"><strong>Compilação e testes</strong></a>
</p>

---

## Principais recursos

- **Atalho nativo na aba Mídia do PS5 (`SVHB00001`):** ao iniciar, o SaveHarbor registra automaticamente um atalho na tela inicial do PS5 (aba **Mídia**) com a logo do projeto, abrindo o painel direto na TV enquanto o serviço de backup roda em segundo plano.
- **Painel web completo na porta `9056`:** acessível pela aba Mídia no PS5 ou por qualquer celular, tablet ou computador na mesma rede em `http://<IP-do-PS5>:9056/`, com seis abas independentes (**Resumo**, **USB de backup**, **Google Drive**, **Configurações**, **Restaurar** e **Log**).
- **Multi-idioma integrado (8 idiomas):** seletor de idioma em **Português (Brasil)**, **English**, **Español**, **Français**, **Deutsch**, **Italiano**, **日本語** e **简体中文**. O idioma escolhido é salvo no console e aplicado automaticamente a todas as notificações do PS5 (padrão inicial em Português do Brasil).
- **Backup incremental inteligente:** copia apenas o que mudou para o SSD/pendrive USB selecionado (identificado por marcador `PS5SavesBackup.id`, sem risco de gravar em outro disco), adiando jogos em execução e tentando novamente assim que o jogo fecha.
- **Nome real dos jogos, busca e download em `.zip`:** a aba **Restaurar** exibe o título real dos jogos de PS5/PS4, oferece busca e filtro por plataforma e permite **baixar qualquer save em `.zip`** direto no celular ou PC pela rede local.
- **Snapshots diários e restauração:** mantenha até 10 snapshots diários em `<usb>/backup_daily/YYYY-MM-DD` e restaure saves de PS4/PS5 direto pelo painel.
- **Pausar/Retomar, modo discreto e logs exportáveis:** pause ou retome o backup pelo painel, ative o **modo discreto** para ocultar notificações durante a jogatina e filtre, copie ou baixe o log em `.txt`.
- **Suporte a controle (DualSense / Gamepad API) e sons opcionais** na interface.
- **Envio opcional para o Google Drive:** suporta autenticação OAuth (*TVs and Limited Input devices*) em compilações com credenciais configuradas.

---

## Como instalar

### Opção 1 — Pelo Payload Manager NG (recomendado)

Para que o SaveHarbor apareça no **Payload Manager** com **logo oficial**, **porta `9056`**, **categoria**, **autor** e **atualização automática**, adicione a fonte abaixo nas configurações de fontes do Payload Manager:

```text
https://raw.githubusercontent.com/PauloHenriqueJr/ps5-saveharbor/main/payloads.json
```

Depois basta atualizar o catálogo e instalar o **SaveHarbor** direto pelo gerenciador.

### Opção 2 — Instalação manual

1. Baixe `SaveHarbor_vX.Y.Z.elf` (e, opcionalmente, o arquivo `.sha256` para verificação) na aba [Releases](https://github.com/PauloHenriqueJr/ps5-saveharbor/releases).
2. Envie o ELF para o PS5 (via Payload Manager ou carregador de payloads).
3. Encerre qualquer versão anterior antes de iniciar a nova versão.

---

## Como usar

1. **Execute o `SaveHarbor_vX.Y.Z.elf`:** você verá a notificação do SaveHarbor no PS5 com o endereço do painel (`http://<IP-do-PS5>:9056/`).
2. **Abra o painel:**
   - **No PS5:** acesse a aba **Mídia** na tela inicial e abra o app **SaveHarbor** (`SVHB00001`), ou execute o ELF uma segunda vez para reabrir o painel mantendo o serviço ativo.
   - **No celular ou computador:** abra `http://<IP-do-PS5>:9056/` no navegador.
3. **Selecione o USB de backup:** na aba **USB de backup**, escolha a unidade externa onde os backups serão salvos.
4. **Configure o que salvar:** na aba **Configurações**, ative backup de saves de PS4/PS5, intervalo entre backups, limite por jogo e snapshots diários, depois salve.
5. **Acompanhe e restaure:** use **Resumo** e **Log** para acompanhar o andamento e a aba **Restaurar** para recuperar saves quando precisar.

> **Segurança:** o painel local na porta `9056` não possui autenticação. Utilize-o apenas na sua rede doméstica confiável.

---

## Google Drive (opcional)

Os binários públicos sem credenciais OAuth mantêm o backup por USB 100% funcional e exibem o motivo da indisponibilidade na aba **Google Drive**.

Para gerar uma compilação com suporte ao Google Drive:
1. Crie um cliente OAuth do tipo **TVs and Limited Input devices** no Google Cloud com a API do Google Drive habilitada.
2. Configure os secrets `GDRIVE_CLIENT_ID` e `GDRIVE_CLIENT_SECRET` no GitHub Actions (ou crie um arquivo local `gdrive_credentials.mk` ignorado pelo git).
3. Compile novamente e faça login pelo código exibido na aba **Google Drive**.

---

## Compilação e testes

Requisitos para compilar o ELF: [ps5-payload-sdk](https://github.com/ps5-payload-dev/sdk) (`v0.44` ou compatível) e Clang/LLD.

```bash
export PS5_PAYLOAD_SDK=/caminho/para/ps5-payload-sdk
make
```

Para executar a suíte de testes automatizados no host (Linux com `clang`, `libcurl-dev` e `python3`):

```bash
make test
```

---

## Créditos e licença

O **SaveHarbor** é um fork independente baseado no [PS5SavesBackup](https://github.com/Sabissimo/PS5SavesBackup) de Sabissimo, derivado do [PS5Save](https://github.com/heni0xyz/PS5Save) de heni0xyz, com montagem de saves baseada no [Playstation-5-Save-Mounter](https://github.com/n0llptr/Playstation-5-Save-Mounter) e registro de atalho em Mídia inspirado no [ps5-payload-manager](https://github.com/itsPLK/ps5-payload-manager) e no [ftpsrv](https://github.com/ps5-payload-dev/ftpsrv).

Mantém compatibilidade com os caminhos de configuração (`/data/homebrew/PS5SavesBackup/backup.conf`) e marcador USB (`PS5SavesBackup.id`) de instalações anteriores.

Distribuído sob a licença **GNU General Public License v3.0** ([COPYING](COPYING)).
