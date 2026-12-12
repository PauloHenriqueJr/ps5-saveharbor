Versão de pré-teste do **SaveHarbor**. Valide com uma cópia separada dos seus saves antes de usar a restauração em dados importantes.

### Como usar

1. Aguarde o backup atual terminar e encerre a versão anterior antes de atualizar.
2. Execute `SaveHarbor_v0.2.2.elf` pelo Payload Manager ou carregador de payloads.
3. Ao iniciar, o SaveHarbor registra automaticamente o atalho **SaveHarbor** (`SVHB00001`) na aba **Mídia** da tela inicial do PS5 (mantendo o serviço de backup ativo em segundo plano).
4. Abra o painel direto pela aba **Mídia** do PS5 ou pelo navegador do celular/computador em `http://<IP-do-PS5>:9056/`.
5. Em **USB de backup**, confirme o destino. Em **Configurações**, escolha os saves (PS4/PS5) e salve. Acompanhe tudo em **Resumo** e **Log**.

### Novidades

- **Atalho nativo na aba Mídia (`SVHB00001`):** agora com linkagem de `libSceIpmi` + `libSceAppInstUtil` e fallback automático para `sceAppInstUtilAppInstallAll` quando a API por título (`Wudg3Xe3heE`) não está disponível no firmware.
- **Notificações em português por padrão:** primeira inicialização e notificações de progresso/restauração já em português brasileiro, respeitando o idioma escolhido no painel (PT-BR, EN, ES, FR).
- **Menu de idioma próprio e abas independentes:** Resumo, USB de backup, Google Drive, Configurações, Restaurar e Log.
- **Navegação por controle (DualSense / Gamepad API) e sons opcionais** no painel.
- **Nome de arquivo versionado automaticamente:** `SaveHarbor_vX.Y.Z.elf` + checksum `.sha256`.

### Limites

- O atalho na aba **Mídia** abre o painel web local (`http://127.0.0.1:9056/`) enquanto o serviço do SaveHarbor estiver em execução.
- Este binário é para backup local (USB). O envio para o Google Drive depende de uma compilação com cliente OAuth configurado nos secrets do repositório.
- Use o painel somente em rede local confiável, pois ele não exige senha.
