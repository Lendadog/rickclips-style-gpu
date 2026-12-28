#pragma once
inline int comparar_quadros(Historia& h, const Pedido& p) {
 if(p.itens.empty())erro("Use comparar PASTA A:54 ou quadro PASTA A:54 --saida foto.png");
 auto opt=corta(p.itens[0],':');if(opt.size()!=2)erro("Use CENA:quadro");
 auto& cl=cena(h,opt[0]);int q=std::stoi(opt[1]);if(q<cl.q0||q>cl.q1)erro("Quadro fora da cena");
 bool teste=p.acao=="comparar";
 auto out=teste&&!p.saida.empty()?p.saida:p.pasta/"_obra-gpu"/"amostras";fs::create_directories(out);
 auto nome=cl.nome+fmt("-%04d",q);
 auto t=agora();Mundo w=monta(cl);double preparacao=agora()-t;
 printf("Cena %s Q%d | montagem %.4f s | %d threads\n",cl.nome.c_str(),q,preparacao,nucleos());fflush(stdout);
 int num=teste&&p.itens.size()>1?limita(std::stoi(p.itens[1]),1,11):1;
 int base=p.raios?p.raios:4;if(base<1||base>16)erro("Use de 1 a 16 raios");
 double init=0;
 if(teste||placa::ligada()){t=agora();placa::motor();init=agora()-t;}
 string referencia;
 std::ostringstream log;log<<"modo,rodada,segundos,cena,quadro,base,borda,threads,preparo_s,inicializacao_s,raios_gpu,recortes_cpu,pixels_filtro\n";
 for(int i=0;i<num;i++)for(int j=0;j<(teste?2:1);j++){
    bool gpu=teste?((i+j)%2==1):placa::ligada();
    string modo=gpu?"GPU":"CPU";
    if(teste)_putenv_s("RICK_DEVICE",gpu?"gpu":"cpu");
    if(gpu){auto& m=placa::motor();m.raios=0;m.resgates=0;m.pixels=0;}
    t=agora();
    auto imagem=quadro_pronto(cl,w,q,1.,{base,2*base},false);
    double dur=agora()-t;
    auto r=gpu?placa::motor().raios.load():0, a=gpu?placa::motor().resgates.load():0, f=gpu?placa::motor().pixels.load():0;
    printf("%s %d: %.4f s. GPU: %llu raios, %llu pixels filtrados, %llu retestes CPU.\n",modo.c_str(),i+1,dur,(unsigned long long)r,(unsigned long long)f,(unsigned long long)a);fflush(stdout);
    log<<modo<<","<<i+1<<","<<dur<<","<<cl.nome<<","<<q<<","<<base<<","<<2*base<<","<<nucleos()<<","<<preparacao<<","<<(gpu?init:0)<<","<<r<<","<<a<<","<<f<<"\n";
    if(!i){
     auto dst=(!teste&&!p.saida.empty())?p.saida:out/(nome+"-"+modo+".png");
     grava_imagem(dst,imagem);
     if(teste){
       if(!gpu)referencia=em_bytes(imagem);
       else{
         auto b=em_bytes(imagem);size_t dif=0;int pico=0;
         if(b.size()!=referencia.size())erro("Tamanho diferente");
         for(size_t z=0;z<b.size();z+=3){
           int m=0;
           for(int c=0;c<3;c++)m=max(m,std::abs(int((unsigned char)referencia[z+c])-int((unsigned char)b[z+c])));
           if(m)dif++;pico=max(pico,m);
         }
         if(!grava_arquivo(out/(nome+"-pixels.csv"),fmt("pixels,diferentes,maximo\n%llu,%llu,%d\n",(unsigned long long)b.size()/3,(unsigned long long)dif,pico)))erro("Erro ao salvar medidas");
       }
     }
    }
    if(teste&&!grava_arquivo(out/(nome+"-tempos.csv"),log.str()))erro("Erro ao gravar tempos");
 }
 return 0;
}