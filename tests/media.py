"""Valida o instalador em diretório temporário, sem comunicação com o console."""
import json
import os
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as tmp:
    exe = Path(tmp) / 'install'
    cc = os.environ.get('HOST_CC', 'clang')
    subprocess.run([cc, '-Wall', '-Wextra', '-Werror', '-DBACKUP_HOST_TEST',
                    str(root/'media_installer.c'), '-o', str(exe)], check=True)
    def run(fail=False):
        env = os.environ.copy()
        if fail:
            env['TEST_MEDIA_FAIL'] = '1'
        return subprocess.run([exe], cwd=tmp, env=env).returncode

    app = Path(tmp)/'test-app'/'SVHB00001'
    assert run(True) != 0 and not app.exists()
    assert run() == 0
    meta = app/'sce_sys'/'param.json'
    payload = json.loads(meta.read_text())
    assert payload['titleId'] == app.name
    assert payload['applicationCategoryType'] == 65536
    assert payload['deeplinkUri'] == 'http://127.0.0.1:9056/'
    assert (meta.parent/'icon0.png').read_bytes() == (root/'notification.png').read_bytes()
    meta.write_text('existing')
    assert run() != 0 and meta.read_text() == 'existing'
    print('Media OK')
