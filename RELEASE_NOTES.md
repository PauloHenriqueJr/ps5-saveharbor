Versão de pré-teste do **SaveHarbor**. Valide com uma cópia separada dos seus saves antes de usar a restauração em dados importantes.

### Como usar

1. Aguarde o backup atual terminar e encerre a versão anterior antes de atualizar.
2. Instale pelo **Payload Manager** usando a fonte oficial (`https://raw.githubusercontent.com/PauloHenriqueJr/ps5-saveharbor/main/payloads.json`) ou execute `SaveHarbor_v0.3.1.elf` manualmente.
3. Ao iniciar, o SaveHarbor registra automaticamente o atalho **SaveHarbor** (`SVHB00001`) na aba **Mídia** da tela inicial do PS5 (mantendo o serviço de backup ativo em segundo plano).
4. Abra o painel direto pela aba **Mídia** do PS5 ou pelo navegador do celular/computador em `http://<IP-do-PS5>:9056/`.
5. Em **USB de backup**, confirme o destino. Em **Configurações**, escolha os saves (PS4/PS5) e salve. Acompanhe tudo em **Resumo** e **Log**.

### Novidades da v0.3.1

- **Identificação do processo no PS5 (`saveharbor.elf`):** define o nome do processo via `SYS_thr_set_name` para aparecer corretamente como `saveharbor.elf` no Payload Manager e no gerenciador de processos (em vez de `payload.elf`).
- **8 idiomas completos sincronizados entre o painel e todas as notificações do PS5:** Português (Brasil), English, Español, Français, Deutsch, Italiano, 日本語 e 简体中文.
- **Atalho nativo na aba Mídia (`SVHB00001`):** validado no console com linkagem de `libSceIpmi` + `libSceAppInstUtil` e fallback automático para `sceAppInstUtilAppInstallAll`.
- **Integração oficial com o Payload Manager NG:** catálogo `payloads.json` + `payload_icons.json` com logo do SaveHarbor, autor, categoria, porta `9056` e link do repositório.
- **Painel web profissional com 6 abas independentes:** Resumo, USB de backup, Google Drive, Configurações, Restaurar e Log, com suporte opcional a controle (DualSense / Gamepad API) e sons.

### Limites

- O atalho na aba **Mídia** abre o painel web local (`http://127.0.0.1:9056/`) enquanto o serviço do SaveHarbor estiver em execução.
- Este binário é focado em backup local (USB). O envio para o Google Drive permanece opcional e depende de uma compilação com cliente OAuth configurado nos secrets do repositório.
- Use o painel somente em rede local confiável, pois ele não exige senha.
