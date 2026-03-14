import { Component, OnInit } from '@angular/core';
import { Observable, shareReplay } from 'rxjs';
import { SystemApiService } from '../services/system.service';
import { LayoutService } from './service/app.layout.service';
import { SystemInfo as ISystemInfo } from 'src/app/generated';

@Component({
  selector: 'app-menu',
  templateUrl: './app.menu.component.html'
})
export class AppMenuComponent implements OnInit {
  public info$!: Observable<ISystemInfo>;

  model: any[] = [];

  constructor(public layoutService: LayoutService,
    private systemService: SystemApiService,
  ) {
    this.info$ = this.systemService.getInfo().pipe(shareReplay({ refCount: true, bufferSize: 1 }))
  }

  ngOnInit() {
    this.model = [
      {
        label: 'メニュー',
        items: [
          { label: 'ダッシュボード', icon: 'pi pi-fw pi-home', routerLink: ['/'] },
          { label: 'Swarm', icon: 'pi pi-fw pi-sitemap', routerLink: ['swarm'] },
          { label: 'ログ', icon: 'pi pi-fw pi-list', routerLink: ['logs'] },
          { label: 'システム', icon: 'pi pi-fw pi-wave-pulse', routerLink: ['system'] },
          { separator: true },

          { label: 'プール', icon: 'pi pi-fw pi-server', routerLink: ['pool'] },
          { label: 'ネットワーク', icon: 'pi pi-fw pi-wifi', routerLink: ['network'] },
          { label: 'テーマ', icon: 'pi pi-fw pi-palette', routerLink: ['design'] },
          { label: '設定', icon: 'pi pi-fw pi-cog', routerLink: ['settings'] },
          { label: '更新', icon: 'pi pi-fw pi-sync', routerLink: ['update'] },
          { separator: true },

          { label: 'ホワイトペーパー', icon: 'pi pi-fw pi-bitcoin', command: () => window.open('/bitcoin.pdf', '_blank') },
        ]
      }
    ];
  }
}
