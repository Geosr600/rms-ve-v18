const char * MainJS1 = R"====(
let tabPW2sM = [];
let tabPW2sT = [];
let tabActOuvre = [];
let LastPW_M = 0;
let LastPVA_M = 0;
let LastPW_T = 0;
let LastPVA_T = 0;
let LastActOuvre = [];
let PuisMaxS_M = 0;
let PuisMaxI_M = 0;
let PuisMaxS_T = 0;
let PuisMaxI_T = 0;
let initUxIx2 = false;
let TabVal = [];
let TabCoul = [];
let myTimeout;
let myActionTimeout;
let ActionForce = [];
let Pva_valide = false;
let BordsInverse = [".Baccueil"];
let DispAutres = [];
async function LoadData() {
    const REFRESH_INTERVAL=2000;
    const ERROR_RETRY_INTERVAL=10000;
    GID('LED').style.display = 'block';
    try {
        const response = await fetch('/ajax_data');
        if (!response.ok) {
            throw new Error(`Erreur HTTP: ${response.status} ${response.statusText}`);
        }
        const DuRMS = await response.text();
        const groupes = DuRMS.split(GS);
        const G0 = groupes[0].split(RS);
        const G1 = groupes[1].split(RS);
        const G2 = groupes.length > 2 ? groupes[2].split(RS) : []; // Initialisation sûre de G2
        GID('date').innerHTML = G0[1];
        Source_data = G0[2];
        const G3 = groupes[3].split(RS).join('|').replace('\x1C', '').split('|'); //MC demande d'Hervé pb avec FS
        const safe = (v, d) => isNaN(v) ? "0" : v.toFixed(d);
        let Tension_M = parseFloat(G3[0]);
        let Intensite_M = parseFloat(G3[1]);
        let Tension_M1 = parseFloat(G3[2]);
        let Intensite_M1 = parseFloat(G3[3]);
        let Tension_M2 = parseFloat(G3[4]);
        let Intensite_M2 = parseFloat(G3[5]);
        let Tension_M3 = parseFloat(G3[6]);
        let Intensite_M3 = parseFloat(G3[7]);
        const valid = (v, seuil) => !isNaN(v) && v > seuil;
        let mode_triphase = valid(Tension_M1, 200) && valid(Tension_M2, 100) && valid(Tension_M3, 100);
        let texteIntensite = "";
        let texteTension = "";
        let labelIntensite = "";
        let labelTension = "";
        if (mode_triphase) {
          texteIntensite =
            `<span class='phase1'>${safe(Intensite_M1,2)}A</span> / ` +
            `<span class='phase2'>${safe(Intensite_M2,2)}A</span> / ` +
            `<span class='phase3'>${safe(Intensite_M3,2)}A</span>`;
          texteTension =
            `<span class='phase1'>${safe(Tension_M1,1)}V</span> / ` +
            `<span class='phase2'>${safe(Tension_M2,1)}V</span> / ` +
            `<span class='phase3'>${safe(Tension_M3,1)}V</span>`;
          labelIntensite = "Intensité triphasée " + Source_data;
          labelTension = "Tension triphasée";
        } else {
          if (!isNaN(Tension_M1) && Tension_M1 > 0) {
            Tension_M1 = Tension_M;
            Intensite_M1 = Intensite_M;
          }
          texteIntensite = `<span class='phase1'>${safe(Intensite_M1,2)} A</span>`;
          texteTension = `<span class='phase1'>${safe(Tension_M1,1)} V</span>`;
          labelIntensite = "Intensité monophasée " + Source_data;
          labelTension = "Tension monophasée";
        }
        if (!isNaN(Tension_M1) && Tension_M1 > 0) {
          document.getElementById("IntensiteMaison").innerHTML = texteIntensite;
          document.getElementById("TensionMaison").innerHTML = texteTension;
          document.getElementById("IntensiteLabel").innerText = labelIntensite;
          document.getElementById("TensionLabel").innerText = labelTension;
        }
        if (!initUxIx2) {
            initUxIx2 = true;
        }
        const elementsMaison = ['PwS_M', 'PwI_M', 'PVAS_M', 'PVAI_M', 'EAJS_M', 'EAJI_M', 'EAS_M', 'EAI_M'];
        for (let i = 0; i < elementsMaison.length; i++) {
            GID(elementsMaison[i]).innerHTML = LaVal(G1[i]);
        }
        PuisMaxS_M = Math.max(PuisMaxS_M, G1[0]);
        PuisMaxI_M = Math.max(PuisMaxI_M, G1[1]);
        GID('PMS_M').innerHTML = LaVal(PuisMaxS_M);
        GID('PMI_M').innerHTML = LaVal(PuisMaxI_M);
        LastPW_M = parseFloat(G1[0]) - parseFloat(G1[1]);
        LastPVA_M=parseFloat(G1[8]);             // HP2 - show I_charge on first graph second curve
        const Tarif = ["NON_DEFINI", "PLEINE", "CREUSE", "BLEU", "BLANC", "ROUGE"];
        const couleur = ["#666" , "#f00", "#0f0", "#00bfff", "#fff", "#f00"];
        const tarif = ["", "H.<br>pleine", "H.<br>creuse", "Tempo<br>Bleu", "Tempo<br>Blanc", "Tempo<br>Rouge"];
        let idx_jour = 0;
        for (let i = 0; i < Tarif.length; i++) {
            if (G0[3].includes(Tarif[i])) {
                idx_jour = i;
                break; // Sortir dès que le tarif est trouvé
            }
        }
        GID('couleurTarif_jour').style.backgroundColor = couleur[idx_jour];
        GID('couleurTarif_jour').innerHTML = tarif[idx_jour];
        let tempo = parseInt(G0[4], 16) || 0;
        tempo = Math.floor(tempo / 4); // La valeur est 1 (Bleu), 2 (Blanc), ou 3 (Rouge)
        let idx_j1 = -2; // Correspond à l'index "NON_DEFINI" (-2 + 2 = 0)
        let txtJ = "";
        if (tempo > 0 && tempo <= 3) {
            idx_j1 = tempo + 2;
            txtJ = "Tempo<br>J+1";
        } else {
             idx_j1 = 0; // Utiliser la couleur NON_DEFINI si la valeur est inattendue ou 0
        }
        GID('couleurTarif_J1').style.backgroundColor = couleur[idx_j1];
        GID('couleurTarif_J1').innerHTML = txtJ;
        Pva_valide = (G0[6] === '1'); // Conversion explicite en chaîne pour la comparaison
        if (biSonde && groupes.length >= 3 && F.nomSondeFixe !== "") {
            const elementsTriac = ['PwS_T', 'PwI_T', 'PVAS_T', 'PVAI_T', 'EAJS_T', 'EAJI_T', 'EAS_T', 'EAI_T'];
            for (let i = 0; i < elementsTriac.length; i++) {
                GID(elementsTriac[i]).innerHTML = LaVal(G2[i]);
            }
            const PwS_T = parseInt(G2[0], 10) ;
            const PwI_T = parseInt(G2[1], 10) ;
            PuisMaxS_T = Math.max(PuisMaxS_T, PwS_T);
            PuisMaxI_T = Math.max(PuisMaxI_T, PwI_T);
            GID('PMS_T').innerHTML = LaVal(PuisMaxS_T);
            GID('PMI_T').innerHTML = LaVal(PuisMaxI_T);
            LastPW_T = parseFloat(G2[0]) - parseFloat(G2[1]);
            LastPVA_T = parseFloat(G2[2]) - parseFloat(G2[3]);
        }
        AdaptationSource();
        if (!Pva_valide) {
            const collection = document.getElementsByClassName('VA');
            for (let i = 0; i < collection.length; i++) {
                collection[i].style.display = "none";
            }
        }
        GID('LED').style.display = 'none';
        setTimeout(LoadData, REFRESH_INTERVAL);
    } catch (error) {
        console.error("Erreur lors du chargement des données:", error);
        GID('LED').style.display = 'none';
        setTimeout(LoadData, ERROR_RETRY_INTERVAL);
    }
}
async function LoadHisto10mn() {
    try {
        const response = await fetch('/ajax_data10mn');
        if (!response.ok) {
            throw new Error(`Erreur HTTP: ${response.status} lors du chargement 10mn.`);
        }
        const retour = await response.text();
        let groupes = retour.split(GS);
        tabPW2sM = groupes[1].split(',').filter(s => s.length > 0); // Filtre pour retirer la dernière entrée vide
        if (biSonde && groupes.length >= 3) {
            tabPW2sT = groupes[2].split(',').filter(s => s.length > 0);
        }
        const groupesActionneurs = groupes.slice(3); // Commence à l'index 3 (après Pmax, M, T)
        if (groupesActionneurs.length > 0) {
            for (const groupe of groupesActionneurs) {
                const Act = groupe.split(ES);
                const i = parseInt(Act[0], 10);
                if (!isNaN(i) && i >= 0 && Act[1]) {
                    tabActOuvre[i] = Act[1].split(RS).filter(s => s.length > 0);
                }
            }
        }
        await LoadHisto1an();
    } catch (error) {
        console.error("Erreur LoadHisto10mn:", error);
    }
}
async function LoadHisto48h() {
    const REFRESH_INTERVAL_48H = 300000; // 5 minutes
    try {
        const response = await fetch('/ajax_histo48h');
        if (!response.ok) {
            throw new Error(`Erreur HTTP: ${response.status} lors du chargement 48h.`);
        }
        const retour = await response.text();
        const groupes = retour.split(GS);
        if (groupes.length < 1) {
             throw new Error("Format de données 48h invalide.");
        }
        const Pmaxi = groupes[0].split(RS);
        PuisMaxS_M = parseInt(Pmaxi[0], 10) ;
        PuisMaxI_M = parseInt(Pmaxi[1], 10) ;
        PuisMaxS_T = parseInt(Pmaxi[2], 10) ;
        PuisMaxI_T = parseInt(Pmaxi[3], 10) ;
        let tabPWM = groupes[1].split(',').filter(s => s.length > 0);
        if (Graphes_Select[2]) Plot('SVG_PW48hM', tabPWM, Koul[Coul_W][3], `Puissance Active ${F.nomSondeMobile} sur 48h en W`, '', '');
        if (biSonde && groupes.length >= 3 && Graphes_Select[3]) {
            let tabPWT = groupes[2].split(',').filter(s => s.length > 0);
            GID('SVG_PW48hT').style.display = "block";
            Plot('SVG_PW48hT', tabPWT, Koul[Coul_W][3], `Puissance Active ${F.nomSondeFixe} sur 48h en W`, '', '');
        }
        const lesTempBlock = groupes[3];
        if (lesTempBlock) {
            const lesTemp = lesTempBlock.split("|");
            for (let c = 0; c < 4; c++) {
                if (lesTemp[c] && Graphes_Select[4+c]) {
                    const tabTemperature = lesTemp[c].split(',');
                    const lastTemp = parseFloat(tabTemperature[tabTemperature.length - 1], 10);
                    if (lastTemp > -100 && typeof Plot === 'function' && typeof GID === 'function') {
                        tabTemperature.pop(); // Retirer la dernière valeur non significative
                        GID('SVG_Temp48h' + c).style.display = "block";
                        let nomT=[F.nomTemperature0,F.nomTemperature1,F.nomTemperature2,F.nomTemperature3];
                        Plot('SVG_Temp48h' + c, tabTemperature, Koul[Coul_Temp + c][3], `${nomT[c]} sur 48h `, '', '');
                    }
                }
            }
        }
        const groupesOuvertures = groupes.slice(4);
        if (groupesOuvertures.length > 0 && Graphes_Select[9]) {
            Plot_ouvertures(groupesOuvertures);
        }
    } catch (error) {
        console.error("Erreur LoadHisto48h:", error);
    } finally {
        setTimeout(LoadHisto48h, REFRESH_INTERVAL_48H);
    }
}
async function LoadHisto1an() {
    try {
        const response = await fetch('/ajax_histo1an');
        if (!response.ok) {
            throw new Error(`Erreur HTTP: ${response.status} lors du chargement 1an.`);
        }
        let retour = await response.text();
        retour=JSON.parse(retour);
        const tabJWh = retour.EnergieJour;
        let tabJourWh=[];
        let j=-1;
        let lastDay="";
        for (let i=0;i<tabJWh.length;i++){ //On ne garde que les valeurs de fin de journée
            let ValJour=tabJWh[i].split(",");
            if (ValJour[0] !=lastDay) { //Nouvelle valeur
                j++;
            }
            lastDay=ValJour[0];
            tabJourWh[j]=ValJour.slice(0,5); //Date + Souti+Inject+Conso+Produit
        }
        if (Graphes_Select[10]) PlotWhJour(tabJourWh);
        await LoadHisto48h();
    } catch (error) {
        console.error("Erreur LoadHisto1an:", error);
    }
}
)====";
const char * MainJS2 = R"====(
function SetParaFixe() {
  GH("nomSondeMobile",F.nomSondeMobile);
  Graphes_Nom[0]=F.nomSondeMobile +" / 10 mn";
  Graphes_Nom[2]=F.nomSondeMobile +" / 48 h";
  if (biSonde){
    GH("nomSondeFixe",F.nomSondeFixe);
    GH("nomSfixePpos",F.nomSfixePpos);
    GH("nomSfixePneg",F.nomSfixePneg);
    Graphes_Nom[1]=F.nomSondeFixe +" / 10 mn";
    Graphes_Nom[3]=F.nomSondeFixe +" / 48 h";
  }
  Graphes_Dispo[4]=F.Source_Temp0!="tempNo";
  Graphes_Dispo[5]=F.Source_Temp1!="tempNo";
  Graphes_Dispo[6]=F.Source_Temp2!="tempNo";
  Graphes_Dispo[7]=F.Source_Temp3!="tempNo";
  Graphes_Nom[4]=F.nomTemperature0;
  Graphes_Nom[5]=F.nomTemperature1;
  Graphes_Nom[6]=F.nomTemperature2;
  Graphes_Nom[7]=F.nomTemperature3;
  GID("B_graph").style.display = "flex";
  GID("date").style.display = "block";
  GID("foot").style.display = "block";
  GID("routeur").style.display = "none";
  LoadParaVar();
}
function SetParaVar() {
  Set_Couleurs();
  setInterval(Refresh_2s, 2000);
  GID("TabMesures").style.display = "block";
  LoadData();
  LoadHisto10mn();
  EtatActions(0, 0);
  let S = "";
  if (V.IP_RMS){
    for (let c = 1; c < V.IP_RMS.length; c++) {
      S += "<div class='autreRMS'><div>" + V.IP_RMS[c] + "</div><div>" +nomRMS[c] + "</div><div id='autreRid" + c + "' onclick='autreRclick(" + c + ");' style='cursor:pointer;' ></div></div>";
      S += "<div class='autreRif' id='autreRif" + c + "'></div>";
    }
  }
  GH("autresRMS", S);
  const IPextDisp = int2ip(F.RMSextIP);
  let IdsxSource = -1;
  if(V.IP_RMS){
    for (let c = 1; c < V.IP_RMS.length; c++) {
      if (V.IP_RMS[c] === IPextDisp) IdsxSource = c;
      autreRaffiche(c);
    }
  }
  S = 'Source : ';
  if (F.Source === "Ext") {
    S += 'ESP distant ' + IPextDisp;
    if (IdsxSource > -1) S += " " + nomRMS[IdsxSource];
    GID("donneeDistante").style.display = "block";
  } else {
    S += 'ESP local';
  }
  GH('source', S);
}
function autreRclick(c) {
  if (DispAutres[c] == "true") {
    DispAutres[c] = "false";
  } else {
    DispAutres[c] = "true";
  }
  autreRaffiche(c);
}
function autreRaffiche(c) {
  let S = "";
  let fleche = "⬆️";
  if (DispAutres[c] == "true") {
    S += "<iframe src='http://" + V.IP_RMS[c] + "' ></iframe>";
  } else {
    fleche = "⬇️";
  }
  GH("autreRif" + c, S);
  GH("autreRid" + c, fleche);
  localStorage.setItem("DispAutres", JSON.stringify(DispAutres));
}
var cadrageMax =1;
var cadrageMax2 = 100;
var echellePID = 100; // Échelle fixe pour le PID par défaut
var divise = 0; // utilisé pour diviser par 100 les donnés de I_charge stockées en 1/100A
var Vmax2 = 0; // valeur maxi de la courbe VA
var memeEchelle = true; // 2ème courbe a la même échelle
var echelleAutoY2 = false; // 2ème courbe sans échelle automatique
function Plot(SVG, Tab, couleur1, titre1, couleur2, titre2) {
  let Vmax = 0;
  const TabY0 = [];
  const TabY1 = [];
  couleur1 = "#" + couleur1;
  couleur2 = "#" + couleur2;
  const dX = 900 / Tab.length;
  const d = new Date();
  let dI = 1;
  let label = 'heure';
  let pixelTic = 72;
  let dTextTic = 4;
  let moduloText = 24;
  const H0 = d.getHours() + d.getMinutes() / 60;
  let H00 = 4 * Math.floor(H0 / 4);
  let X0 = 18 * (H00 - H0);
  let Y0 = 250;
  let X,Y,Y2;
  let Yamp = 230;
  let dy = 2;
  let dispVA = false;
  switch (SVG) {
    case 'SVG_PW48hM':
      break;
    case 'SVG_PW48hT':
      break;
    case 'SVG_Temp48h':
      break;
    case 'SVG_PW2sM':
      label = 'mn';
      pixelTic = 90;
      X0 = 0;
      dTextTic = 1;
      moduloText = -100;
      H00 = 0;
      dI = 2; //2 courbes PW et I_charge en A
      echelleAutoY2 = true;
      memeEchelle = false;
      divise = 100; // HP8 premier groupe de courbe, divise données ampère par 100
	    GID(SVG + '_L').style.color = couleur2;
      GID(SVG + '_L').style.display = 'block';
      dispVA = GID(SVG + '_C').checked; //Plot courbe VA
      localStorage.setItem(SVG + '_LS', dispVA);
      break;
    case 'SVG_PW2sT':
      label = 'mn';
      pixelTic = 90;
      X0 = 0;
      dTextTic = 1;
      moduloText = -100;
      H00 = 0;
      dI = 2; //2 courbes PW et PVA triac, même échelle
      echelleAutoY2 = false;
      memeEchelle = true;
      GID(SVG + '_L').style.color = couleur2;
      GID(SVG + '_L').style.display = 'block';
      dispVA = GID(SVG + '_C').checked; //Plot courbe VA
      localStorage.setItem(SVG + '_LS', dispVA);
      divise = 1; //HP8 deuxième groupe de courbe, pas de division
      break;
  }
  const c1 = '"' + couleur1 + '"';
  const c2 = '"' + couleur2 + '"';
  const cT = "#" + Koul[Coul_Graphe][1];
  const Mois = ['Jan', 'Fev', 'Mars', 'Avril', 'Mai', 'Juin', 'Juil', 'Ao&ucirc;t', 'Sept', 'Oct', 'Nov', 'Dec'];
  if (divise > 0) { // HP8 on est dans le cas des courbe 2s
	  if (memeEchelle && dispVA) {
      for (let i = 1; i < Tab.length; i++) {
        const val = parseFloat(Tab[i]);
        Tab[i] = Math.min(val, 10000000);
        Tab[i] = Math.max(Tab[i], -10000000);
        Vmax = Math.max(Math.abs(Tab[i]), Vmax); // Utilise Vmax pour les deux courbes
      }
	  } else { // sinon la courbe principale seule
		  for (let i = 0; i < Tab.length; i = i + 2) {
			  const val = parseFloat(Tab[i]);
			  Tab[i] = Math.min(val, 10000000);
			  Tab[i] = Math.max(Tab[i], -10000000);
			  Vmax = Math.max(Math.abs(Tab[i]), Vmax);
		  }
	  }
	  if (echelleAutoY2 && !memeEchelle && dispVA) {
      for (let i = 1; i < Tab.length; i = i + 2) {
        const val = parseFloat(Tab[i]);
        Tab[i] = Math.min(val, 10000000);
        Tab[i] = Math.max(Tab[i], -10000000);
        Vmax2 = Math.max(Math.abs(Tab[i] / divise), Vmax2); // HP8 les valeurs de Tab[i] sont I_charge*100 -> on divise par 100 pour le avoir maximum sur la courbe qui est en  I_charge
      }
	  }
  } else{ // tous les autres cas
		for (let i = 0; i < Tab.length; i++) {
			if (i % 2 === 0 || dI === 1 || dispVA) {
			  const val = parseFloat(Tab[i]);
			  Tab[i] = Math.min(val, 10000000);
			  Tab[i] = Math.max(Tab[i], -10000000);
			  Vmax = Math.max(Math.abs(Tab[i]), Vmax);
			}
	  }
  }
  let S=PlotCommun(SVG,cT,Vmax,label);
  for (let x = 1000 + X0; x > 100; x = x - pixelTic) {
    X = x;
    Y2 = Y0 + 6;
    S += "<line x1='" + X + "' y1='" + Y0 + "' x2='" + X + "' y2='" + Y2 + "' style='stroke:" + cT + ";stroke-width:2' />";
    X = X - 8;
    Y2 = Y0 + 22;
    if (SVG === 'SVG_Wh1an') {
      X = X + 8;
      S += "<text x='" + X + "' y='" + Y2 + "' style='font-size:16px;fill:" + cT + ";'>" + Mois[H00] + "</text>";
    } else {
      S += "<text x='" + X + "' y='" + Y2 + "' style='font-size:16px;fill:" + cT + ";'>" + H00 + "</text>";
    }
    H00 = (H00 - dTextTic + moduloText) % moduloText;
  }
  if (dI == 2 && Pva_valide && dispVA && !memeEchelle) {
    S += "<line x1='150' y1='20' x2='150' y2='480' style='stroke:" + couleur2 + ";stroke-width:2;stroke-dasharray:5 5;' />";
    for (let y = 0; y <= 10; y = y + dy) {
      Y2 = Y0 - Yamp * y / 10;
      if (Y2 <= 480) {
        let T = echellePID * y / 10;
        T = T.toString();
        S += "<text x='155' y='" + (Y2 + 7) + "' style='font-size:14px;fill:" + couleur2 + ";'>" + T + "</text>";
      }
    }
  }
  if (dI == 2 && Pva_valide && dispVA) {
    S += "<text x='450' y='40' style='font-size:18px;fill:" + couleur2 + ";'>" + titre2 + "</text>";
    S += "<polyline points='";
    let j = 0;
    for (let i = 1; i < Tab.length; i = i + dI) {
      let valeurPID = Tab[i] /divise; // HP8 on met la bonne valeur de I_charge pour calculer  Y
      if (!echelleAutoY2 && !memeEchelle) {
        valeurPID = Math.max(0, Math.min(100, valeurPID));
      }
      Y = Y0 - Yamp * valeurPID / echellePID;
      X = 100 + dX * i;
      S += X + "," + Y + " ";
      TabY1[j] = parseFloat(Tab[i] / divise); //HP8 on met la bonne valeur de I_charge dans le tableau
      j++;
    }
    S += "' style='fill:none;stroke:" + couleur2 + ";stroke-width:2' />";
  }
  S += "<text x='450' y='18' style='font-size:18px;fill:" + couleur1 + ";'>" + titre1 + "</text>";
  S += "<polyline points='";
  let j = 0;
  for (let i = 0; i < Tab.length; i = i + dI) {
    Y = Y0 - Yamp * Tab[i] / cadrageMax;
    X = 100 + dX * i;
    S += X + "," + Y + " ";
    TabY0[j] = parseFloat(Tab[i]);
    j++;
  }
  S += "' style='fill:none;stroke:" + couleur1 + ";stroke-width:2' />";
  S += "</svg>";
  GID(SVG).innerHTML = S;
  TabVal["S_" + SVG] = [TabY0, TabY1];
  TabCoul["S_" + SVG] = [couleur1, couleur2];
}
function PlotWhJour(tabWh){
  if (tabWh.length>0){
    let couleur1="#"+ Koul[Coul_W][3];
    let couleur2="#"+ Koul[Coul_VA][3];
    const cT = "#" + Koul[Coul_Graphe][1];
    let cWh1=  Koul[Coul_Wh][3];
    let cWh2="#" + cWh1.substring(4,6) + cWh1.substring(2,4) + cWh1.substring(0,2) ;//couleur injectée
    cWh1="#" + cWh1;//Couleur soutirée
    let Y0 = 250,Yamp = 230;
    let X,Y;
    let Vmax=1;
    for (let i = 0; i < tabWh.length; i++) {
      for (let j=1;j<=4;j++) {
        let val = parseInt(tabWh[i][j]);
        val = Number.isNaN(val) ? 0 : val;
        if (val>=0){
          Vmax=Math.max(Vmax,val);
        } else {
          Vmax=Math.max(Vmax,-val);
        }
      }
    }
    let S=PlotCommun("SVG_WhJour",cT,Vmax,"Date");
    const dX = 900 / tabWh.length;
    const step=Math.floor(tabWh.length/10);
    const dX2=0.9*dX;
    let Sconso="",Sprod="";
    for (let i = 0; i < tabWh.length; i++) {
      let  H1=Yamp * tabWh[i][1] / cadrageMax; //Soutire
      Y = Y0 - H1;
      X = 100 + dX * i;
      S +="<rect width='" +dX2 +"' height='"+H1 + "' x='"+ X +"' y='"+Y+"'  fill='"+cWh1+"A0' />";
      let  H2=Yamp * tabWh[i][2] / cadrageMax; //Injecté
      S +="<rect width='" +dX2 +"' height='"+H2 + "' x='"+ X +"' y='"+Y0+"'  fill='"+cWh2+"A0' />";
      if (Sconso!="" || tabWh[i][3] !=0){ //Données seconde sonde
        let Y3=Y0-Yamp * tabWh[i][3] / cadrageMax;
        Sconso += X+"," + Y3+" ";
      }
      if (Sprod!="" || tabWh[i][4] !=0){ //Données seconde sonde
        let Y4=Y0-Yamp * tabWh[i][4] / cadrageMax;
        Sprod += X+"," + Y4+" ";
      }
      if (i%step==0){
        let Y5=Y0+50;
        let X2=X+12;
        S += `<text x='${X2}' y='${Y5}'  transform='rotate(-90,${X2},${Y5})' style='font-size:12px;fill:${cT};'>${tabWh[i][0]}</text>`; //La Date
      }
    }
    S += `<text x='110' y='18' style='font-size:18px;fill:${cWh1};'>Energie Soutirée </text>`;
    S += `<text x='550' y='18' style='font-size:18px;fill:${cWh2};'>Energie Injectée</text>`;
    if (Sconso!=""){
      S += `<polyline points='${Sconso}' style='fill:none;stroke:${couleur1};stroke-width:2' />`;
      S += `<text x='300' y='18' style='font-size:18px;fill:${couleur1};'>${F.nomSondeFixe} / ${F.nomSfixePpos}</text>`;
    }
    if (Sprod!=""){
      S += `<polyline points='${Sprod}' style='fill:none;stroke:${couleur2};stroke-width:2' />`;
      S += `<text x='690' y='18' style='font-size:18px;fill:${couleur2};'>${F.nomSondeFixe} / ${F.nomSfixePneg}</text>`;
    }
    S += "</svg>";
    GID("SVG_WhJour").innerHTML = S;
    let TabWh = tabWh[0].map((_, c) => tabWh.map(ligne => ligne[c])); //Transposition matrice
    TabVal["S_SVG_WhJour"] =TabWh;
    TabCoul["S_SVG_WhJour" ] = [cT,cWh1, cWh2,couleur1, couleur2];
  }
}
function PlotCommun(SVG,cT,Vmax,label){
  let Y0 = 250,Yamp = 230;
  let dy = 2;
  let Y2;
  cadrageMax = 1;
  Vmax=Math.min(Vmax,10000000);
  let cadrage1 = 1000000;
  const cadrage2 = [10, 8, 5, 4, 2, 1];
  for (let m = 0; m < 7; m++) {
    for (let i = 0; i < cadrage2.length; i++) {
      X = cadrage1 * cadrage2[i];
      if ((Vmax) <= X) cadrageMax = X;
    }
    cadrage1 = cadrage1 / 10;
  }
  if (divise > 0) { // dans le cas des courbes 2s
	  cadrageMax2 = 100; // Par défaut échelle fixe 0-100
	  if (memeEchelle) {
      cadrageMax2 = cadrageMax;
      echellePID = cadrageMax;
	  } else if (echelleAutoY2) {
      cadrageMax2 = 1;
      cadrage1 = 1000000;
      for (let m = 0; m < 7; m++) {
        for (let i = 0; i < cadrage2.length; i++) {
          X = cadrage1 * cadrage2[i];
          if ((Vmax2) <= X) cadrageMax2 = X;
        }
        cadrage1 = cadrage1 / 10;
      }
		echellePID = cadrageMax2; // Utilise l'échelle calculée
	  }
  }
  const style = 'background:linear-gradient( #' + Koul[Coul_Graphe][5] + ',#' + Koul[Coul_Graphe][3] + ',#' + Koul[Coul_Graphe][5] + ');border-color:#' + Koul[Coul_Tab][5] + ';';
  let S = "<svg viewbox='0 0 1030 500' style='" + style + "' height='500' width='100%' id='S_" + SVG + "' onmousemove ='DispVal(this,event);' >";
  S += "<line x1='100' y1='20' x2='100' y2='480' style='stroke:" + cT + ";stroke-width:2' />"; //Axe vertical
  S += "<line x1='100' y1='" + Y0 + "' x2='1000' y2='" + Y0 + "' style='stroke:" + cT + ";stroke-width:2' />"; //Axe horizontal
 for (let y = -10; y <= 10; y = y + dy) { // pointillé horizont
    Y2 = Y0 - Yamp * y / 10;
    if (Y2 <= 480) {
      S += "<line x1='100' y1='" + Y2 + "' x2='1000' y2='" + Y2 + "' style='stroke:" + cT + ";stroke-width:1;stroke-dasharray:2 10;' />";
      Y2 = Y2 + 7;
      let T = cadrageMax * y / 10; T = T.toString();
      X = 90 - 9 * T.length;
      S += "<text x='" + X + "' y='" + Y2 + "' style='font-size:16px;fill:" + cT + ";'>" + T + "</text>";
    }
  }
  Y2 = Y0 - 3;
  S += "<text x='980' y='" + Y2 + "' style='font-size:14px;fill:" + cT + ";'>" + label + "</text>";  //Label axe X
  return S;
}
function DispVal(t, evt) {
  const ClientRect = t.getBoundingClientRect();
  const largeur_svg = ClientRect.right - ClientRect.left - 4;
  let x = Math.round(evt.clientX - ClientRect.left - 2);
  x = x * 1030 / largeur_svg;
  const p = Math.floor((x - 100) * TabVal[t.id][0].length / 900);
  if (p >= 0 && p < TabVal[t.id][0].length) {
    let S = "";
    for (let j = 0; j < TabVal[t.id].length; j++) {
      if (TabVal[t.id][j].length > 0) {
        S += "<div style='color:" + TabCoul[t.id][j] + ";'>" + TabVal[t.id][j][p] + "</div>";
      }
    }
    x = evt.pageX;
    GID("info").style.left = x + "px";
    x = ClientRect.top + 10 + window.scrollY;
    GID("info").style.top = x + "px";
    x = evt.pageY - x;
    GID("info_txt").style.top = x + "px";
    x = ClientRect.height - 20;
    GID("info").style.height = x + "px";
    GH("info_txt", S);
    GID("info").style.display = "block";
    if (myTimeout !== null) clearTimeout(myTimeout);
    myTimeout = setTimeout(stopAffiche, 5000); // Référence de fonction
  }
}
function stopAffiche() {
  GID("info").style.display = "none";
}
function Plot_ouvertures(Gr) {
  GID("SVG_Ouvertures").style.display = "block";
  const d = new Date();
  const label = 'heure';
  const pixelTic = 72;
  const dTextTic = 4;
  const moduloText = 24;
  const H0 = d.getHours() + d.getMinutes() / 60;
  let H00 = 4 * Math.floor(H0 / 4);
  let X0 = 18 * (H00 - H0);
  const Hmax = 50 + 150 * Gr.length;
  let Y0 = Hmax - 50;
  let X,Y,Y2,Y00;
  const Couls = ["#" + Koul[Coul_Ouvre][3], "#" + Koul[Coul_Ouvre + 1][3], "#" + Koul[Coul_Ouvre + 2][3], "#" + Koul[Coul_Ouvre + 3][3]];
  const LesVals = [];
  const LesCouls = [];
  const cT = "#" + Koul[Coul_Graphe][1];
  const style = 'background:linear-gradient(#' + Koul[Coul_Graphe][5] + ',#' + Koul[Coul_Graphe][3] + ',#' + Koul[Coul_Graphe][5] + ');border-color:#' + Koul[Coul_Tab][5] + ';';
  let S = "<svg viewbox='0 0 1030 " + Hmax + "' height='" + Hmax + "' style='" + style + "' width='100%' id='S_Ouvertures' onmousemove ='DispVal(this,event);'>";
  S += "<line x1='100' y1='" + Y0 + "' x2='1000' y2='" + Y0 + "' style='stroke:" + cT + ";stroke-width:2' />";
  for (let x = 1000 + X0; x > 100; x = x - pixelTic) {
     X = x;
     Y2 = Y0 + 6;
    S += "<line x1='" + X + "' y1='" + Y0 + "' x2='" + X + "' y2='" + Y2 + "' style='stroke:" + cT + ";stroke-width:2' />";
    X = X - 8;
    Y2 = Y0 + 22;
    S += "<text x='" + X + "' y='" + Y2 + "' style='font-size:16px;fill:" + cT + ";'>" + H00 + "</text>";
    H00 = (H00 - dTextTic + moduloText) % moduloText;
  }
  Y2 = Y0 - 3;
  S += "<text x='980' y='" + Y2 + "' style='font-size:14px;fill:" + cT + ";'>" + label + "</text>";
  for (let i = 0; i < Gr.length; i++) {
    const tableau = Gr[i].split(RS);
    Y00 = (i + 1) * 150;
    Y2 = Y00 - 110;
    S += "<text x='450' y='" + Y2 + "' style='font-size:18px;fill:" + Couls[i % 4] + ";'>" + tableau.pop() + "</text>";
    S += "<line x1='100' y1='" + Y00 + "' x2='1000' y2='" + Y00 + "' style='stroke:" + cT + ";stroke-width:1;' />";
    Y2 = Y00 - 100;
    S += "<line x1='100' y1='" + Y2 + "' x2='1000' y2='" + Y2 + "' style='stroke:" + cT + ";stroke-width:1;stroke-dasharray:5 10;' />";
    Y2 = Y00 + 7;
    S += "<text x='80' y='" + Y2 + "' style='font-size:16px;fill:" + cT + ";'>0</text>";
    Y2 = Y00 - 93;
    S += "<text x='55' y='" + Y2 + "' style='font-size:16px;fill:" + cT + ";'>100%</text>";
    Y2 = Y00 - 100;
    S += "<line x1='100' y1='" + Y00 + "' x2='100' y2='" + Y2 + "' style='stroke:" + cT + ";stroke-width:1;' />";
    S += "<polyline points='";
    for (let j = 0; j < tableau.length; j++) {
       Y = Y00 - tableau[j];
       X = 100 + 1.5 * j;
      S += X + "," + Y + " ";
    }
    S += "' style='fill:none;stroke:" + Couls[i % 4] + ";stroke-width:2' />";
    LesVals.push(tableau);
    LesCouls.push(Couls[i % 4]);
  }
  S += "</svg>";
  TabVal["S_Ouvertures"] = LesVals;
  TabCoul["S_Ouvertures"] = LesCouls;
  GID("SVG_Ouvertures").innerHTML = S;
}
function Plot_ouvertures_2s() {
  const label = 'mn';
  const pixelTic = 90;
  let X0 = 0;
  const dTextTic = 1;
  const moduloText = -100;
  let H00 = 0;
  const Hmax = 50 + 150 * nomActions[0].length;
  let Y0 = Hmax - 50;
  let X,Y,Y2,Y00;
  const Couls = ["#" + Koul[Coul_Ouvre][3], "#" + Koul[Coul_Ouvre + 1][3], "#" + Koul[Coul_Ouvre + 2][3], "#" + Koul[Coul_Ouvre + 3][3]];
  const LesVals = [];
  const LesCouls = [];
  const cT = "#" + Koul[Coul_Graphe][1];
  const style = 'background:linear-gradient(#' + Koul[Coul_Graphe][5] + ',#' + Koul[Coul_Graphe][3] + ',#' + Koul[Coul_Graphe][5] + ');border-color:#' + Koul[Coul_Tab][5] + ';';
  let S = "<svg viewbox='0 0 1030 " + Hmax + "' height='" + Hmax + "' style='" + style + "' width='100%' id='S_Ouvertures_2s' onmousemove ='DispVal(this,event);'>";
  S += "<line x1='100' y1='" + Y0 + "' x2='1000' y2='" + Y0 + "' style='stroke:" + cT + ";stroke-width:2' />";
  for (let x = 1000 + X0; x > 100; x = x - pixelTic) {
    X = x;
    Y2 = Y0 + 6;
    S += "<line x1='" + X + "' y1='" + Y0 + "' x2='" + X + "' y2='" + Y2 + "' style='stroke:" + cT + ";stroke-width:2' />";
    X = X - 8;
    Y2 = Y0 + 22;
    S += "<text x='" + X + "' y='" + Y2 + "' style='font-size:16px;fill:" + cT + ";'>" + H00 + "</text>";
    H00 = (H00 - dTextTic + moduloText) % moduloText;
  }
  Y2 = Y0 - 3;
  S += "<text x='980' y='" + Y2 + "' style='font-size:14px;fill:" + cT + ";'>" + label + "</text>";
  for (let i = 0; i < nomActions[0].length; i++) {
    GID("SVG_Ouvertures_2s").style.display = "block";
    const idxAction = parseInt(nomActions[0][i][0], 10);
    if (tabActOuvre[idxAction] && tabActOuvre[idxAction].length > 0) {
        tabActOuvre[idxAction].shift();
    } else {
        tabActOuvre[idxAction] = [];
    }
    const lastOuvre = LastActOuvre[idxAction] !== undefined ? LastActOuvre[idxAction] : 0;
    tabActOuvre[idxAction].push(lastOuvre);
    Y00 = (i + 1) * 150;
    Y2 = Y00 - 110;
    S += "<text x='450' y='" + Y2 + "' style='font-size:18px;fill:" + Couls[i % 4] + ";'>" + nomActions[0][i][1] + "</text>";
    S += "<line x1='100' y1='" + Y00 + "' x2='1000' y2='" + Y00 + "' style='stroke:" + cT + ";stroke-width:1;' />";
    Y2 = Y00 - 100;
    S += "<line x1='100' y1='" + Y2 + "' x2='1000' y2='" + Y2 + "' style='stroke:" + cT + ";stroke-width:1;stroke-dasharray:5 10;' />";
    Y2 = Y00 + 7;
    S += "<text x='80' y='" + Y2 + "' style='font-size:16px;fill:" + cT + ";'>0</text>";
    Y2 = Y00 - 93;
    S += "<text x='55' y='" + Y2 + "' style='font-size:16px;fill:" + cT + ";'>100%</text>";
    Y2 = Y00 - 100;
    S += "<line x1='100' y1='" + Y00 + "' x2='100' y2='" + Y2 + "' style='stroke:" + cT + ";stroke-width:1;' />";
    if (tabActOuvre[idxAction] && tabActOuvre[idxAction].length > 0) {
      S += "<polyline points='";
      for (let j = 0; j < tabActOuvre[idxAction].length; j++) {
        Y = Y00 - tabActOuvre[idxAction][j];
        X = 100 + 3 * j;
        S += X + "," + Y + " ";
      }
      S += "' style='fill:none;stroke:" + Couls[i % 4] + ";stroke-width:2' />";
      LesVals.push(tabActOuvre[idxAction]);
      LesCouls.push(Couls[i % 4]);
    }
  }
  S += "</svg>";
  TabVal["S_Ouvertures_2s"] = LesVals;
  TabCoul["S_Ouvertures_2s"] = LesCouls;
  GID("SVG_Ouvertures_2s").innerHTML = S;
}
)====";
const char * MainJS3 = R"====(
const REFRESH_INTERVAL_ACTIONS = 3500; // 3.5 secondes
async function EtatActions(Force, NumAction) {
    if (myActionTimeout !== null) {
        clearTimeout(myActionTimeout);
        myActionTimeout = null; // Réinitialiser le timeout
    }
    try {
        const url = `/ajax_etatActions?Force=${Force}&NumAction=${NumAction}`;
        const response = await fetch(url);
        if (!response.ok) {
            throw new Error(`Erreur HTTP: ${response.status} lors du chargement des actions.`);
        }
        const retour = await response.text();
        if (typeof GS === 'undefined' || typeof RS === 'undefined') {
             throw new Error("Séparateurs GS ou RS non définis.");
        }
        const message = retour.split(GS);
        const LesTemp = message[0].split("|");
        Source_data = message[1];
        let T_html = "";
        for (let c = 0; c < Math.min(4, LesTemp.length); c++) {
            const tempValue = parseFloat(LesTemp[c]);
            if (tempValue > -100) {
                const Temper = tempValue.toFixed(1);
                const nom=F[`nomTemperature${c}`];
                T_html += `<div class='item_temp_nom ce'>${nom}</div><div class='item_temp_val ce'>${Temper}°C</div>`;
            }
        }
        let S_html = "";
        const nombreActions = parseInt(message[3], 10) || 0; // Ajout d'une valeur par défaut
        if (nombreActions > 0) {
            ActionForce.length = 0;
            for (let i = 0; i < nombreActions; i++) {
                const data = message[i + 4].split(RS);
                if (data.length < 5) continue; // Sauter les lignes mal formatées
                ActionForce[i] = data[3];
                let ouvre = 0;
                S_html += `<div class='item_val ce'>${data[1]}</div>`; // Nom de l'action
                if (data[2] === "On" || data[2] === "Off") {
                    S_html += `<div class='item_val ce'>${data[2]}</div>`;
                    if (data[2] === "On") ouvre = 100;
                } else {
                    const pourcentage = parseFloat(data[2]);
                    const W = 1 + 1.99 * pourcentage;
                    S_html += `<div class='item_val ce'>
                        <div class='jaugeBack item_val'>
                            <div class='jauge' style='width:${W}px'></div>
                            <div class='ce w100'>${data[2]}%</div>
                        </div>
                    </div>`;
                    ouvre = parseInt(data[2], 10);
                }
                LastActOuvre[parseInt(data[0], 10)] = ouvre;
                S_html += `<div class='ce item_val'>${Hdeci2Hmn(data[4])}</div>`;
                const forceValue = parseInt(ActionForce[i], 10) || 0;
                const stOn = (forceValue > 0) ? "style='background-color:#f66;'" : "";
                const stOff = (forceValue < 0) ? "style='background-color:#f66;'" : "";
                const minText = (forceValue === 0) ? "&nbsp;&nbsp;" : `${Math.abs(forceValue)} min`;
                S_html += `
                    <div class='item_F ce'><input type='button' onclick='EtatActions(1, ${data[0]});' value='On' ${stOn}></div>
                    <div class='item_F ce'><small>${minText}</small></div>
                    <div class='item_F ce'><input type='button' onclick='EtatActions(-1, ${data[0]});' value='Off' ${stOff}></div>
                `;
            }
        }
        S_html = S_html + T_html;
        if (S_html !== "") {
            const header = "<div class='item_Act ce'>Etat Action(s)</div><div class='item_H ce'>H<div class='fsize10'>ouverture équivalente</div></div><div class='item_Force ce'> Forçage</div>";
                GH("etatActions", header + S_html);
                setBoColorQuery("th", "#" + Koul[Coul_Tab][5]);
                setBoColorQuery("td", "#" + Koul[Coul_Tab][5]);
                GID("etatActions").style.display = "grid";
        }
    } catch (error) {
        console.error("Erreur EtatActions:", error);
    } finally {
        myActionTimeout = setTimeout(() => { EtatActions(0, 0); }, REFRESH_INTERVAL_ACTIONS);
    }
}
function Refresh_2s() {
  if (tabPW2sM.length > 0) {
    tabPW2sM.shift();
    tabPW2sM.shift();
    tabPW2sM.push(LastPW_M);
    tabPW2sM.push(LastPVA_M);
    if (biSonde) {
        tabPW2sT.shift();
        tabPW2sT.shift();
        tabPW2sT.push(LastPW_T);
        tabPW2sT.push(LastPVA_T);
    }
    GH("nomSondeMobile", F.nomSondeMobile);
    if (biSonde) GH("nomSondeFixe", F.nomSondeFixe)
    let Nom_simul = F.nomSondeMobile;
    if (Source_data === "NotDef") Nom_simul = "(Puissance simulée. Source inconnue)";
    if (Graphes_Select[0]) Plot('SVG_PW2sM', tabPW2sM, Koul[Coul_W][3], 'Puissance Active ' + Nom_simul + ' sur 10 mn en W', Koul[Coul_VA][3], 'Intensité Charge sur 10 mn en A'); // HP8 ajout I_charge en A, change titre courbe
    if (biSonde && Graphes_Select[1]) {
      if (Source_data !== "NotDef") Nom_simul = GID("nomSondeFixe").innerHTML;
      GID('SVG_PW2sT').style.display = "block";
      Plot('SVG_PW2sT', tabPW2sT, Koul[Coul_W][3], 'Puissance Active ' + Nom_simul + ' sur 10 mn en W', Koul[Coul_VA][3], 'Puissance Apparente sur 10 mn en VA');
    }
    if (tabActOuvre.length > 0 && Graphes_Select[8]) Plot_ouvertures_2s();
  }
}
function Force(NumAction, Force) {
  if (myActionTimeout !== null) clearTimeout(myActionTimeout);
  EtatActions(Force, NumAction);
}
function AdaptationSource() {
  let col4="auto";
  let col5="auto";
  if (biSonde) {
    if ( F.nomSfixePpos=="") {
      GID('nomSfixePpos').innerHTML = '';
      GID('nomSfixePpos').style.padding = '0px';
      GID('PwS_T').innerHTML = '';
      GID('PVAS_T').innerHTML = '';
      GID('EAJS_T').innerHTML = '';
      GID('EAS_T').innerHTML = '';
      GID('PMS_T').innerHTML = '';
      col4="0px";
    }
    if ( F.nomSfixePneg=="") {
      GID('nomSfixePneg').innerHTML = '';
      GID('nomSfixePneg').style.padding = '0px';
      GID('PwI_T').innerHTML = '';
      GID('PVAI_T').innerHTML = '';
      GID('EAJI_T').innerHTML = '';
      GID('EAI_T').innerHTML = '';
      GID('PMI_T').innerHTML = '';
      col5="0px";
    }
    const collection = document.getElementsByClassName('grid-container2M');
    for (let i = 0; i < collection.length; i++) {
      collection[i].style.gridTemplateColumns = "auto auto auto "+col4 +" " + col5 +" auto";
    }
  }
}
var Graphes_Nom=["Pw / 10 mn","Pw T","Pw / 48h","Pw 48h T","Temperature 0","Temperature 1","Temperature 2","Temperature 3","Ouvertures / 10mn","Ouvertures / 48h","Wh Jour"];
var Graphes_Dispo=[true,true,true,true,true,true,true,true,true,true,true]; //Il y a des données
var Graphes_Select=[true,true,true,true,true,true,true,true,true,true,true]; //Affichage choisi par la personne
var Graphes_Ordre=[0,1,2,3,4,5,6,7,8,9,10]; //11 graphiques différents
function Init() {
  SetHautBas();
  let VA_M = "true";
  let VA_T = "true";
  for (let i = 0; i < 8; i++) {
    DispAutres[i] = "false"; // Initialiser avec 'false' string pour correspondre à localStorage
  }
  if (localStorage.getItem("DispAutres") !== null) DispAutres= JSON.parse(localStorage.getItem("DispAutres"));
  if (localStorage.getItem("SVG_PW2sM_LS") !== null) {
    VA_M = localStorage.getItem("SVG_PW2sM_LS");
    VA_T = localStorage.getItem("SVG_PW2sT_LS");
  }
  let Graphes=[
            `<p id="SVG_PW2sM"></p>
            <div class="choixG">
              <div class="choix" id="SVG_PW2sM_L">
                <label for="SVG_PW2sM_C">I charge</label> <!-- HP8 changed label from VA -->
                <input type="checkbox" id="SVG_PW2sM_C">
              </div>
            </div>`,
            `<p id="SVG_PW2sT"></p>
            <div class="choixG">
              <div class="choix" id="SVG_PW2sT_L">
                <label for="SVG_PW2sT_C">VA</label>
                <input type="checkbox" id="SVG_PW2sT_C">
              </div>
            </div>`,
            `<p id="SVG_PW48hM"></p>`,
            `<p id="SVG_PW48hT"></p>`,
            `<p class="SVG_Temp48h" id="SVG_Temp48h0"></p>`,
            `<p class="SVG_Temp48h" id="SVG_Temp48h1"></p>`,
            `<p class="SVG_Temp48h" id="SVG_Temp48h2"></p>`,
            `<p class="SVG_Temp48h" id="SVG_Temp48h3"></p>`,
            `<p id="SVG_Ouvertures_2s"></p>`,
            `<p id="SVG_Ouvertures"></p>`,
            `<p id="SVG_WhJour"></p>`
  ];
  let Ordre_g= JSON.parse(localStorage.getItem("TableauGraphiques"));
  if (Ordre_g!=null) {
      Graphes_Ordre=Ordre_g;
      if(Graphes_Ordre.length>11) Graphes_Ordre.pop(); //Retrait SVG_Wh1an
  }
  let Ordre_gS= JSON.parse(localStorage.getItem("TableauGraphiquesSelected"));
  if (Ordre_gS!=null) {
      Graphes_Select= Ordre_gS;
      if(Graphes_Select.length>11) Graphes_Select.pop(); //Retrait SVG_Wh1an
  }
  let G="";
  for (let i=0;i<Graphes_Ordre.length;i++){
    G +=Graphes[Graphes_Ordre[i]]; //Zones positionnes pour chaque Graphe
  }
  GH("LesGraphes",G);
  Graphes_Dispo[1]=biSonde;
  Graphes_Dispo[3]=biSonde;
  let S = '';
  if (biSonde) {
    S = '<div class="grid-container2M">';
    S += '<div class="item1 ce" id="nomSondeMobile">Maison</div>';
    S += '<div class="item2 ce" id="nomSondeFixe">Triac/SSR</div>';
    S += '<div class="item3 ce" id="couleurTarif_jour">Tarif</div>';
    S += '<div class="item4 ce">Soutirée</div>';
    S += '<div class="item5 ce">Injectée</div>';
    S += '<div class="item6 ce" id="nomSfixePpos">Conso.</div>';
    S += '<div class="item7 ce" id="nomSfixePneg">Produite</div>';
    S += '<div id="couleurTarif_J1" class="item14 ce">Tarif J1</div>';
    S += '<div class="item8 W">Puissance Active <small>(Pw)</small></div>';
    S += '<div class="item9 W" id="PwS_M"></div>';
    S += '<div class="item10 W" id="PwI_M"></div>';
    S += '<div class="item11 W" id="PwS_T"></div>';
    S += '<div class="item12 W" id="PwI_T"></div>';
    S += '<div class="item13 W">W</div>';
    S += '<div class="VA le">Puissance Apparente</div>';
    S += '<div class="VA" id="PVAS_M"></div>';
    S += '<div class="VA" id="PVAI_M"></div>';
    S += '<div class="VA" id="PVAS_T"></div>';
    S += '<div class="VA" id="PVAI_T"></div>';
    S += '<div class="VA">VA</div>';
    S += '<div class="W le">Puissance Active Max du jour</div>';
    S += '<div class="W" id="PMS_M"></div>';
    S += '<div class="W" id="PMI_M"></div>';
    S += '<div class="W" id="PMS_T"></div>';
    S += '<div class="W" id="PMI_T"></div>';
    S += '<div class="W">W</div>';
    S += '<div class="Wh le">Energie Active du jour</div>';
    S += '<div class="Wh" id="EAJS_M"></div>';
    S += '<div class="Wh" id="EAJI_M"></div>';
    S += '<div class="Wh" id="EAJS_T"></div>';
    S += '<div class="Wh" id="EAJI_T"></div>';
    S += '<div class="Wh">Wh</div>';
    S += '<div class="Wh le">Energie Active Totale</div>';
    S += '<div class="Wh" id="EAS_M"></div>';
    S += '<div class="Wh" id="EAI_M"></div>';
    S += '<div class="Wh" id="EAS_T"></div>';
    S += '<div class="Wh" id="EAI_T"></div>';
    S += '<div class="Wh">Wh</div>';
    S += '</div>';
  } else {
    S = '<div class="grid-container1">';
    S += '<div class="item1 ce" id="nomSondeMobile">Maison</div>';
    S += '<div class="item31 ce" id="couleurTarif_jour">Tarif</div>';
    S += '<div class="item4 ce">Soutirée</div>';
    S += '<div class="item5 ce">Injectée</div>';
    S += '<div id="couleurTarif_J1" class="item14 ce">Tarif J1</div>';
    S += '<div class="item8 W">Puissance Active <small>(Pw)</small></div>';
    S += '<div class="item9 W" id="PwS_M"></div>';
    S += '<div class="item10 W" id="PwI_M"></div>';
    S += '<div class="item13 W">W</div>';
    S += '<div class="VA le">Puissance Apparente</div>';
    S += '<div class="VA" id="PVAS_M"></div>';
    S += '<div class="VA" id="PVAI_M"></div>';
    S += '<div class="VA">VA</div>';
    S += '<div class="W le">Puissance Active Max du jour</div>';
    S += '<div class="W" id="PMS_M"></div>';
    S += '<div class="W" id="PMI_M"></div>';
    S += '<div class="W">W</div>';
    S += '<div class="Wh le">Energie Active du jour</div>';
    S += '<div class="Wh" id="EAJS_M"></div>';
    S += '<div class="Wh" id="EAJI_M"></div>';
    S += '<div class="Wh">Wh</div>';
    S += '<div class="Wh le">Energie Active Totale</div>';
    S += '<div class="Wh" id="EAS_M"></div>';
    S += '<div class="Wh" id="EAI_M"></div>';
    S += '<div class="Wh">Wh</div>';
    S += '</div>';
  }
  GH("TabMesures", S);
  LoadParaFixe();
  GID("SVG_PW2sM_C").checked = (VA_M === "true") ? true : false;
  GID("SVG_PW2sT_C").checked = (VA_T === "true") ? true : false;
}
function ListeGraph(){
  let Gnom=`<div>Choix des graphiques</div><div id="B_Graph_in">`;
  for (let i=0;i<Graphes_Ordre.length;i++){
    let Ord=Graphes_Ordre[i];
    if (Graphes_Dispo[Ord]){
      let chk="";
      if (Graphes_Select[Ord]) chk="checked";
        Gnom +=`<input type='checkbox' onchange="Gr_Select();" id="GraphCheck${Ord}" ${chk}><div>${Graphes_Nom[Ord]}</div><div onclick="decalG(${i},-1);">⬆️</div><div onclick="decalG(${i},1);">⬇️</div>`;
    }
  }
  Gnom +=`</div><input type="button" value="Valider" onclick="Gr_Select();location.reload();" >`;
  GH("B_Graph",Gnom);
  GID("B_Graph").style= 'background:linear-gradient( #' + Koul[Coul_Graphe][5] + ',#' + Koul[Coul_Graphe][3] + ',#' + Koul[Coul_Graphe][5] + ');';
  GID("B_Graph").style.display="block";
}
function decalG(i,s){
  let j=parseInt(i);
  let Modulo = Graphes_Ordre.length;
  let dispo=false;
  while (!dispo){
      if (s<0) {
        j--;
      } else {
        j++;
      }
      j=(j+Modulo)%Modulo;
      dispo=Graphes_Dispo[j];
  }
  let k=Graphes_Ordre[i];
  Graphes_Ordre[i]=Graphes_Ordre[j];
  Graphes_Ordre[j]=k;
  localStorage.setItem("TableauGraphiques", JSON.stringify(Graphes_Ordre));
  Gr_Select();
  ListeGraph();
}
function Gr_Select(){
  for (let i=0;i<Graphes_Ordre.length;i++){
    let Ord=Graphes_Ordre[i];
    if (Graphes_Dispo[Ord]){
      Graphes_Select[Ord]= GID("GraphCheck" + Ord).checked ? true : false;
    }
  }
  localStorage.setItem("TableauGraphiquesSelected",JSON.stringify(Graphes_Select));
}
)====";
const char * Favicon = R"====(
<svg xmlns="http://www.w3.org/2000/svg" width="64" height="64" viewBox="0 0 64 64">
  <rect width="64" height="64" fill="#00ff7f"/>
  <circle cx="52" cy="10" r="5" fill="#fcea2b"/>
  <rect x="4" y="12" width="24" height="20"
        fill="#1f3d5a" stroke="#000" stroke-width="2"/>
  <g stroke="#92d3f5" stroke-width="1.5">
    <line x1="12" y1="12" x2="12" y2="32"/>
    <line x1="20" y1="12" x2="20" y2="32"/>
    <line x1="4" y1="18" x2="28" y2="18"/>
    <line x1="4" y1="25" x2="28" y2="25"/>
  </g>
  <line x1="16" y1="32" x2="16" y2="40"
        stroke="#000" stroke-width="2"/>
  <rect x="38" y="10" width="16" height="30" rx="3"
        fill="#2c3e50" stroke="#000" stroke-width="2"/>
  <rect x="42" y="15" width="8" height="8"
        fill="#92d3f5"/>
  <path d="M47 25 L44 31 L48 31 L45 37"
        stroke="#fcea2b" stroke-width="2"
        fill="none"/>
  <path d="M38 28 C30 28,28 36,24 40"
        fill="none" stroke="#000" stroke-width="3"/>
  <rect x="10" y="42" width="22" height="10" rx="3"
        fill="#ffffff" stroke="#000" stroke-width="1.5"/>
  <circle cx="15" cy="52" r="2"/>
  <circle cx="27" cy="52" r="2"/>
</svg>
)====";
const char * Favicon192 = R"====(
<svg xmlns="http://www.w3.org/2000/svg" width="192" height="192" viewBox="0 0 64 64">
  <rect width="64" height="64" fill="SpringGreen"/>
  <circle cx="52" cy="10" r="5" fill="#fcea2b"/>
  <g stroke="#000" stroke-width="1">
    <line x1="52" y1="1" x2="52" y2="4"/>
    <line x1="52" y1="16" x2="52" y2="19"/>
    <line x1="43" y1="10" x2="46" y2="10"/>
    <line x1="58" y1="10" x2="61" y2="10"/>
  </g>
  <rect x="6" y="6" width="18" height="12" fill="#2c3e50"/>
  <g stroke="#92d3f5" stroke-width="1">
    <line x1="6" y1="10" x2="24" y2="10"/>
    <line x1="6" y1="14" x2="24" y2="14"/>
    <line x1="12" y1="6" x2="12" y2="18"/>
    <line x1="18" y1="6" x2="18" y2="18"/>
  </g>
  <rect x="28" y="12" width="10" height="22" rx="2" fill="#2c3e50"/>
  <rect x="30" y="14" width="6" height="6" fill="#92d3f5"/>
  <path d="M33 24 C33 32, 24 32, 20 36" fill="none" stroke="#000" stroke-width="2"/>
  <rect x="12" y="36" width="18" height="8" rx="2" fill="#ffffff"/>
  <rect x="14" y="34" width="6" height="4" fill="#92d3f5"/>
  <rect x="22" y="34" width="6" height="4" fill="#92d3f5"/>
  <rect x="16" y="40" width="4" height="4" fill="#000"/>
</svg>
)====";
const char * Manifest = R"====(
{
  "name": "Routeur F1ATB",
  "short_name": "Routeur",
  "start_url": "/",
  "display": "standalone",
  "icons": [
    {
      "src": "/favicon192.ico",
      "sizes": "192x192",
      "type": "image/svg+xml"
    },
    {
      "src": "/favicon.ico",
      "sizes": "64x64",
      "type": "image/svg+xml"
    }
  ]
}
)====";