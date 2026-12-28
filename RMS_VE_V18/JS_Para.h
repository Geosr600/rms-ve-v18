const char * ParaJS1 = "const SrcAbsentes='" SOURCES_ABSENTES "', CartesAbsentes='" CARTES_ABSENTES "', LedsAbsentes='" LEDS_ABSENTES "';\n"  // GB02
R"====(
var refTempIP = [];
var BordsInverse = [".Bparametres", ".Bgeneraux"];
function Init() {
    let S = "";
    const NbCanauxTemp = 4;
    for (let i = 0; i < NbCanauxTemp; i++) {
        S += "<div class='form cadre'>";
        S += '<div class="ligne">';
        S += `<label for="srcTemp${i}">Canal : ${i}</label>`;
        S += `<select id="srcTemp${i}" onclick="checkDisabled();">
                  <option value="tempNo" selected>Pas de mesure</option>
                  <option value="tempInt">Capteur DS18B20 Interne</option>
                  <option value="tempExt">Capteur DS18B20 ESP Externe</option>
                  <option value="tempMqtt">MQTT</option>
              </select>`;
        S += '</div>';
        S += "</div>";
        S += `<div class='form ligneTemperature' id='ligneTemperature${i}'>`;
        S += "<div class='ligne'>";
        S += `<label for='nomTemperature${i}'>Nom Température : </label>`;
        S += `<input type='text' name='nomTemperature${i}' id='nomTemperature${i}'>`;
        S += "</div>";
        S += `<div class='ligne' id='ligneoffsetTemp${i}'>`;
        S += `<label for='offsetTemp${i}'>Offset mesure température (°C) :</label>`;
        S += `<input type='number' name='offsetTemp${i}' id='offsetTemp${i}'>`;
        S += "</div>";
        S += `<div class='ligne' id='ligneTopicT${i}'>`;
        S += `<label for='TopicT${i}'>MQTT Topic Température :</label>`;
        S += `<input type='text' name='TopicT${i}' id='TopicT${i}'>`;
        S += "</div>";
        S += `<div class='ligne' id='ligneIPtemp${i}'>`;
        S += `<label for='refTempIP${i}'>Adresse IP ESP-RMS externe :</label>`;
        S += `<select id='refTempIP${i}'></select>`;
        S += "</div>";
        S += `<div class='ligne' id='canalEXTtemp${i}'>`;
        S += `<label for='canalEXT${i}'>Canal Température ESP-RMS externe :</label>`;
        S += `<select id='canalEXT${i}'>
                  <option value="0">Canal 0</option>
                  <option value="1">Canal 1</option>
                  <option value="2">Canal 2</option>
                  <option value="3">Canal 3</option>
              </select>`;
        S += "</div>";
        S += "</div>";
    }
    GH("Sources_Temp", S);
    S = "<div class='ligne'><div class='nomR'><strong>Nom</strong></div><div class='nomR'><strong>Adresse IP</strong></div></div>";
    const NbRouteurs = 8;
    for (let i = 0; i < NbRouteurs; i++) {
        S += `<div class='ligne' id='Routeur_${i}' style='display:none;'>`;
        let bg = (i === 0) ? "style='background-color:#bbb;'" : ""; // Fond gris pour le premier élément
        S += `<div id='RMS_Nom${i}' class='nomR'></div><input type='text' id='RMS_IP${i}' ${bg} title='adresse au format IPv4 :xxx.xxx.xxx.xxx'>`;
        S += "</div>";
    }
    GH("Routeurs", S);
    SetHautBas();
    LoadParaFixe()
}
function SetParaFixe() {
    const cookieName = "CleAcces=";
    const ca = document.cookie.split(';');
    for (let i = 0; i < ca.length; i++) {
        let c = decodeURIComponent(ca[i]).trim();
        if (c.indexOf(cookieName) === 0) {
            GID("CleAcces").value = c.substring(cookieName.length);
            break; // Arrêter après avoir trouvé le cookie
        }
    }
    GID("dhcp").checked = F.dhcpOn == 1;
    GID("gateway").value =int2ip( F.Gateway);
    GID("masque").value = int2ip(F.masque);
    GID("dns").value = int2ip(F.dns);
    GID("hostname").value = F.hostname;
    GID("ModeP" + F.ModePara).checked = true;
    GID("ModeW").value = F.ModeReseau;
    GID("sources").value = F.Source;
    GID("RMSextIP").value = int2ip(F.RMSextIP);
    GID("RMSextIPauto").checked = F.RMSextIPauto == 1;
    GID("EnphaseUser").value = F.EnphaseUser;
    GID("EnphasePwd").value = F.EnphasePwd;
    GID("EnphaseSerial").value = F.EnphaseSerial;
    GID("TopicP").value = F.TopicP;
    GID("MQTTRepet").value = F.MQTTRepet;
    GID("MQTTIP").value = int2ip(F.MQTTIP);
    GID("MQTTPort").value = F.MQTTPort;
    GID("MQTTUser").value = F.MQTTUser;
    GID("MQTTPwd").value = F.MQTTPwd;
    GID("MQTTPrefix").value = F.MQTTPrefix;
    GID("MQTTPrefixEtat").value = F.MQTTPrefixEtat;
    GID("MQTTdeviceName").value = F.MQTTdeviceName;
    GID("subMQTT").checked = F.subMQTT == 1;
    GID("nomRouteur").value = F.nomRouteur;
    GID("nomSondeFixe").value = F.nomSondeFixe;
    GID("nomSondeMobile").value = F.nomSondeMobile;
    GID("nomSfixePpos").value=F.nomSfixePpos;
    GID("nomSfixePneg").value=F.nomSfixePneg;
    GID("CalibU").value = F.CalibU;
    GID("CalibI").value = F.CalibI;
    GID("TempoRTEon").checked = F.TempoRTEon == 1;
    GID("WifiSleep").checked = F.WifiSleep == 1;
    GID("ComSurv").value = F.ComSurv;
    GID("Serie").value = F.pSerial;
    GID("Serial2V").value =F.Serial2V;
    GID("pTriac").value = F.pTriac;
    GID("ESP").value = F.ESP32_Type;
    GID("pLED").value = F.LEDgroupe;
    GID("rotationOLED").value = F.rotationOLED;
    GID("Rot").value = F.rotation;
    GID("DurEcran").value = F.DurEcran;
    GID("clickPresence").value = F.clickPresence;
    GID("NumPageBoot").value = F.NumPageBoot;
    GID("pUxI").value = F.pUxI;
    GID("PTemp").value = F.pTemp;
    GID("EstimCACSI").checked = (F.ReacCACSI == 100)? true:false;
    const NbCanauxTemp = 4;
    for (let c = 0; c < NbCanauxTemp; c++) {
        GID(`nomTemperature${c}` ).value = F[`nomTemperature${c}`];
        GID(`srcTemp${c}`).value = F[`Source_Temp${c}`];
        GID(`TopicT${c}`).value = F[`TopicT${c}`];
        refTempIP[c] = F[`refTempIP${c}`];
        GID(`canalEXT${c}`).value = F[`canalTempExterne${c}`];
       GID(`offsetTemp${c}`).value = F[`offsetTemp${c}`]/100;
    }
    Set_Couleurs();
    LoadParaVar();
    GID("LesParas").style.display="block";
    let Pay='<form action="https://www.paypal.com/donate" method="post" target="_top">';
      Pay +='<input type="hidden" name="hosted_button_id" value="Z35E9D5D9N9DN">';
      Pay +='<input class="don" type="image" src="https://pics.paypal.com/00/s/MGY1NzdhY2YtYTRkNi00YzIwLWI2YzQtNWI3YjM3ZmFiNWUx/file.PNG"';
      Pay +=' style="border:0;" name="submit" title="PayPal - The safer, easier way to pay online!" alt="Bouton Faites un don avec PayPal">';
      Pay +='<img alt="" class="donNone" style="border:0;"  src="https://www.paypal.com/fr_FR/i/scr/pixel.gif" width="1" height="1">';
    Pay +='</form>';
    if (F.ModeReseau != 2) GH("donEnv",Pay);
}
function SendValues() {
  GID("attente").style = "visibility: visible;";
  F.dhcpOn = GID("dhcp").checked ? 1 : 0;
  F.TempoRTEon = GID("TempoRTEon").checked ? 1 : 0;
  F.ComSurv = GID("ComSurv").value;
  F.Serial2V = GID("Serial2V").value;
  F.subMQTT = GID("subMQTT").checked ? 1 : 0;
  F.WifiSleep = GID("WifiSleep").checked ? 1 : 0;
  F.hostname =GID("hostname").value;
  F.pSerial = GID("Serie").value;
  F.pTriac = GID("pTriac").value;
  F.ModePara = document.querySelector('input[name="ModeP"]:checked').value;
  F.ModeReseau = GID("ModeW").value;
  F.ESP32_Type = GID("ESP").value;
  F.LEDgroupe = GID("pLED").value;
  F.rotationOLED = GID("rotationOLED").value;
  F.rotation = GID("Rot").value;
  F.DurEcran = GID("DurEcran").value;
  F.clickPresence = GID("clickPresence").value;
  F.NumPageBoot = GID("NumPageBoot").value;
  F.pUxI = GID("pUxI").value;
  F.pTemp = GID("PTemp").value;
  F.ReacCACSI = GID("EstimCACSI").checked ? 100 : 0;
  F.Source=GID("sources").value;
  if (F.ModePara == 0) { //Non Expert
    F.subMQTT = 0; F.WifiSleep = 1;
  }
  F.RMSextIP = ip2int(GID("RMSextIP").value);
  F.RMSextIPauto = GID("RMSextIPauto").checked ? 1 : 0;
  F.Gateway = ip2int(GID("gateway").value);
  F.masque = ip2int(GID("masque").value);
  F.dns = ip2int(GID("dns").value);
  F.EnphaseUser = GID("EnphaseUser").value ;
  F.EnphasePwd = GID("EnphasePwd").value ;
  F.EnphaseSerial = GID("EnphaseSerial").value ;
  F.nomRouteur =GID("nomRouteur").value.trim() ;
  F.nomSondeFixe = GID("nomSondeFixe").value.trim();
  F.nomSfixePpos = GID("nomSfixePpos").value.trim();
  F.nomSfixePneg = GID("nomSfixePneg").value.trim();
  F.nomSondeMobile = GID("nomSondeMobile").value.trim();
  F.MQTTRepet = GID("MQTTRepet").value;
  F.MQTTIP = ip2int(GID("MQTTIP").value);
  F.MQTTPort = GID("MQTTPort").value;
  F.MQTTUser = GID("MQTTUser").value.trim();
  F.MQTTPwd = GID("MQTTPwd").value.trim();
  F.MQTTPrefix = GID("MQTTPrefix").value.trim();
  F.MQTTPrefixEtat = GID("MQTTPrefixEtat").value.trim();
  F.MQTTdeviceName = GID("MQTTdeviceName").value.trim();
  F.TopicP= GID("TopicP").value.trim();
  F.nomRouteur = GID("nomRouteur").value.trim();
  F.nomSondeFixe = GID("nomSondeFixe").value.trim();
  F.nomSondeMobile = GID("nomSondeMobile").value.trim();
  F.CalibU = GID("CalibU").value;
  F.CalibI = GID("CalibI").value;
  F.CleAccesRef = GID("CleAcces").value.trim()
  for (var c = 0; c < 4; c++) {
    var QS = GID(`srcTemp${c}`).value;
    F["Source_Temp" +c] = (F.ModePara == 0) ? "tempNo" : QS;
    F["nomTemperature" +c] = GID(`nomTemperature${c}`).value.trim();
    F["TopicT"+c] = GID(`TopicT${c}`).value.trim();
    F["refTempIP"+c] = GID(`refTempIP${c}`).value;
    F["canalTempExterne"+c] = GID(`canalEXT${c}`).value;
    F["offsetTemp"+c] = GID(`offsetTemp${c}`).value * 100;
  }
  F.RMS_IP0 = ip2int(GID("adrIP").value);
  F.IP_Fixe = F.RMS_IP0;
  for (let i = 1; i < 8; i++) {
    let Vip = (F.ModePara == 0) ? 0 : ip2int(GID("RMS_IP" + i).value.trim());
    F["RMS_IP"+i] = Vip;
  }
  document.cookie = "CleAcces=" + encodeURIComponent(F.CleAccesRef) + ";max-age=31536000;path=/"; // Ajout de la durée et du chemin
  if ((GID("dhcp").checked || checkIP("adrIP") && checkIP("gateway")) && (!GID("MQTTRepet").checked || checkIP("MQTTIP"))) {
    fetch("/ParaNew", {
      method: "POST",                     // méthode HTTP
      headers: {
        "Content-Type": "application/json" // indique qu'on envoie du JSON
      },
      body: JSON.stringify(F)          // conversion de l'objet JS en texte JSON
    })
      .then(response => {
        if (!response.ok) throw new Error("Erreur HTTP " + response.status);
        return response.json();             // transforme la réponse JSON en objet JS
      })
      .then(resultat => {
        console.log("Réponse du serveur :", resultat);
        location.reload();
      })
      .catch(error => {
        console.error("Erreur d'envoi :", error);
      });
  }
}
)====";
const char * ParaJS2 = R"====(
function SendRAZ() {
    if (confirm("Confirmez la remise à zéro des historiques")) {
        const xhttp = new XMLHttpRequest();
        xhttp.onreadystatechange = function () {
            if (this.readyState === 4 && this.status === 200) {
            }
        };
        xhttp.open('GET', '/ajaxRAZhisto', true);
        xhttp.send();
    }
}
function checkDisabled() {
    GID("RMS_IP0").style.backgroundColor = "#888";
    GID("RMS_IP0").readOnly = true;
    F.ModeReseau = GID("ModeW").value;
    const selectedMode = document.querySelector('input[name="ModeP"]:checked');
    F.ModePara = selectedMode ? selectedMode.value : '0';
    const pESP = GID("ESP").value;
    if (GID("sources").value =="Linky") GID("Serial2V").value=9600; //vitesse Linky en mode standard
    GID("Vport_serie").style.display = (GID("Serie").value>0) ? "table-row": "none";
    GID("Bwifi").style.display = (F.ESP32_Type != 10) ? "inline-block" : "none";
    const ipSettingsVisible = !(GID("dhcp").checked || F.ModeReseau == 2);
    GID("infoIP").style.display = ipSettingsVisible ? "table" : "none";
    GID("dhcp").style.visibility = (F.ModeReseau == 2) ? "hidden" : "visible";
    GID("ipreset").style.display = (F.ModeReseau == 2) ? "none" : "inherit";
    const isESPTypeEcran = ((pESP >= 4 && pESP<=9 ) || pESP==101);
    GID("rotation").style.display = isESPTypeEcran ? "table-row" : "none";
    GID("dureeOn").style.display = isESPTypeEcran ? "table-row" : "none";
    GID("Click35").style.display = isESPTypeEcran && GID("DurEcran").value>0  ? "table-row" : "none";
    GID("L_NumPageBoot").style.display = isESPTypeEcran  ? "table-row" : "none";
    GID("l_wifi_0").style.display = (F.ModeReseau == 2) ? "none" : "table-row";
    GID("l_wifi_1").style.display = (F.ModeReseau == 2 || F.ModePara == 0) ? "none" : "table-row";
    GID("l_wifi_2").style.display = (F.ModeReseau == 2 || F.ModePara == 0 || F.ESP32_Type == 10) ? "none" : "table-row";
    GID("listerouteurs").style.display = (F.ModeReseau == 2 || F.ModePara == 0) ? "none" : "block";
    const isDisabledAP = (F.ModeReseau == 2);
    const isDisabledExpert = (F.ModePara == 0 || F.ModeReseau == 2);
    for (let i = 5; i < 11; i++) {
        if (GID("sources").options[i]) {
            GID("sources").options[i].disabled = isDisabledAP;
        }
    }
    if (GID("sources").options[11]) {
        GID("sources").options[11].disabled = isDisabledExpert;
    }
    MasqueAbsents("sources", SrcAbsentes);
    MasqueAbsents("ESP", CartesAbsentes);
    MasqueAbsents("pLED", LedsAbsentes);
    GID("RotOLED").style.display = (GID("pLED").value < 10) ? "none" : "table-row";
    for (let i = 0; i < 4; i++) {
        const srcTemp = GID('srcTemp' + i);
        if (srcTemp) {
            const optExt = srcTemp.querySelector('option[value="tempExt"]');
            if (optExt) optExt.disabled = isDisabledAP;
            const optMqtt = srcTemp.querySelector('option[value="tempMqtt"]');
            if (optMqtt) optMqtt.disabled = isDisabledAP;
        }
    }
    GID("donEnv").style.display = isDisabledAP ? "none" : "inline-block";
    if (F.ModeReseau == 2) {
        GH("localIP", " : 192.168.4.1");
    } else {
        GH("localIP", "auto (DHCP) : " + V.localIP);
    }
    if (F.ModeReseau ==2 && F.Horloge == 0) {
        F.Horloge = 2;
    }
    const isMqttVisible = (GID("MQTTRepet").value != 0 || GID("sources").value == "Pmqtt" || GID("subMQTT").checked) && F.ModePara > 0;
    GID("Zmqtt").style.display = isMqttVisible ? "block" : "none";
    const isExpertMode = (F.ModePara > 0);
    GID("LesSourcesTemp").style.display = isExpertMode ? "block" : "none";
    GID("pTemp").style.display = isExpertMode ? "table-row" : "none";
    GID("SurvCom").style.display = isExpertMode ? "block" : "none";
    for (let c = 0; c < 4; c++) {
        const srcValue = GID(`srcTemp${c}`).value;
        const isMqtt = srcValue === "tempMqtt";
        const isExt = srcValue === "tempExt";
        const isInt = srcValue === "tempInt";
        const isNo = srcValue === "tempNo";
        GID('ligneTemperature' + c).style.display = isNo ? "none" : "table";
        GID('ligneTopicT' + c).style.display = isMqtt ? "table-row" : "none";
        GID('ligneIPtemp' + c).style.display = isExt ? "table-row" : "none";
        GID('canalEXTtemp' + c).style.display = isExt ? "table-row" : "none";
        GID('ligneoffsetTemp' + c).style.display = isInt ? "table-row" : "none";
        if (isMqtt) {
             GID("Zmqtt").style.display = "block"; // Utilisation de "block" pour écraser le "none" potentiel
        }
    }
    GID('ligneTopicP').style.display = (GID("sources").value == "Pmqtt") ? "table-row" : "none";
    F.Source = GID("sources").value;
    if (F.Source != 'Ext') V.Source_data = F.Source;
    AdaptationSource();
}
function checkIP(id) {
    const S = GID(id).value;
    const Table = S.split(".");
    let valide = true;
    if (Table.length !== 4) {
        valide = false;
    } else {
        for (const part of Table) {
            const num = parseInt(part, 10);
            if (isNaN(num) || num > 255 || num < 0) {
                valide = false;
                break;
            }
        }
    }
    GID(id).style.color = valide ? "black" : "red";
    return valide;
}
function MasqueAbsents(id, absents) {
    const liste = absents.split(",");
    for (const o of GID(id).options) {
        if (o.value !== "" && liste.includes(o.value)) {
            o.disabled = true;
            o.hidden = !o.selected;
        }
    }
}
function AdaptationSource() {
    const isSourceDual = (V.Source_data === 'UxIx2' || ((V.Source_data === 'ShellyEm' || V.Source_data === 'ShellyPro') && GID("EnphaseSerial").value != 3));
    GID('ligneFixe').style.display = isSourceDual ? "table-row" : "none";
    GID('ligneFixe1').style.display = isSourceDual ? "table-row" : "none";
    GID('ligneFixe2').style.display = isSourceDual ? "table-row" : "none";
    const isSourceUxI = (V.Source_data === 'UxI' && F.Source === 'UxI');
    GID('Zcalib').style.display = isSourceUxI ? "table" : "none";
    GID('Analog').style.display = isSourceUxI ? "table-row" : "none";
    GID('CACSI').style.display = (F.Source === 'Linky') ? "table" : "none";
    let txtExt = "ESP-RMS";
    let lab_enphaseShelly = "Numéro série passerelle IQ Enphase : <span class='fsize10'><br>Pour firmvare Envoy-S V7 seulement</span>";
    switch (F.Source) {
        case 'Enphase':
            txtExt = "Enphase-Envoy";
            break;
        case 'SmartG':
            txtExt = "SmartGateways";
            break;
        case 'HomeW':
            txtExt = "HomeWizard";
            break;
        case 'ShellyEm':
        case 'ShellyPro':
            txtExt = "Shelly (Pro) Em ";
            lab_enphaseShelly = `<div class='shem'><strong>Shelly (Pro) Em , Shelly 3EM-63 Gen3</strong><br>
                                 Monophasé : Puissance maison sur voie 0,1 ou 2<br>
                                 Triphasé : voie 3</div>
                                 <div class='shem'><Strong>Shelly Em Gen3</strong><br>
                                 Puissance maison sur voie 0 = 30, voie 1 = 31<br>
                                 Triphasé 3EM-63 : voie = 63</div>`;
            break;
    }
    GH('labExtIp', txtExt);
    GH('label_enphase_shelly', lab_enphaseShelly);
    const isExternalSource = ['Ext', 'Enphase', 'SmartG', 'HomeW', 'ShellyEm', 'ShellyPro'].includes(F.Source);
    GID('ligneExt').style.display = isExternalSource ? "table-row" : "none";
    GID('ligneExtIPauto').style.display = F.Source === 'Enphase' ? "table-row" : "none";
    GID('ligneEnphaseUser').style.display = (F.Source === 'Enphase') ? "table-row" : "none";
    GID('ligneEnphasePwd').style.display = (F.Source === 'Enphase') ? "table-row" : "none";
    GID('ligneEnphaseSerial').style.display = (F.Source === 'Enphase' || F.Source === 'ShellyEm' || F.Source === 'ShellyPro') ? "table-row" : "none";
}
function SetParaVar() {
     GID("adrIP").value = int2ip(V.IP_Fixe); //Valeur actuelle et non enregistré en fichier F.IP_Fixe
    let Soptions = "";
    if(V.IP_RMS){
        for (let c = 0; c < nb_ESP; c++) {
            GID(`RMS_IP${c}`).value = V.IP_RMS[c];
            GH(`RMS_Nom${c}`, nomRMS[c]);
            GID(`Routeur_${c}`).style.display = "table-row";
            if (c > 0) {
                Soptions += `<option value=${c}>${V.IP_RMS[c]} ${nomRMS[c]}</option>`;
            }
            const d = c + 1;
            if (c < 7) {
                GH("RMS_Nom" + d, "<small>Ajoutez une adresse IP de routeur ----></small>");
                GID("Routeur_" + d).style.display = "table-row";
            }
        }
    }
    for (let i = 0; i < 4; i++) {
        GH("refTempIP" + i, Soptions);
        GID("refTempIP" + i).value = refTempIP[i];
    }
    checkDisabled();
}
)====";
