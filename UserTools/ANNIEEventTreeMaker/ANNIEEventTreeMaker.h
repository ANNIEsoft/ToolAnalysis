#ifndef ANNIEEventTreeMaker_H
#define ANNIEEventTreeMaker_H

#include <string>
#include <iostream>

#include "Tool.h"
// ROOT includes
#include "TApplication.h"
#include <Math/PxPyPzE4D.h>
#include <Math/LorentzVector.h>
#include "TFile.h"
#include "TTree.h"
#include "TH1D.h"
#include "TMath.h"
#include "ADCPulse.h"
#include "Waveform.h"
#include "CalibratedADCWaveform.h"
#include "Hit.h"
#include "RecoDigit.h"
#include "ANNIEalgorithms.h"
#include "TimeClass.h"
#include "BeamStatus.h"
#include "PsecData.h"
#include "LAPPDPulse.h"
#include "LAPPDHit.h"
#include "Geometry.h"

/**
 * \class ANNIEEventTreeMaker
 *
 * $Author: Yue Feng $
 * $Date: 2024/8 $
 * Contact: yuef@iastate.edu
 *
 * Updated by: Anuj Gupta (2026.09.07)
 *
 */

class ANNIEEventTreeMaker : public Tool
{

public:
    ANNIEEventTreeMaker();                                    ///< Simple constructor
    bool Initialise(std::string configfile, DataModel &data); ///< Initialise Function for setting up Tool resources. @param configfile The path and name of the dynamic configuration file to read in. @param data A reference to the transient data class used to pass information between Tools.
    bool Execute();                                           ///< Execute function used to perform Tool purpose.
    bool Finalise();                                          ///< Finalise function used to clean up resources.

    bool LoadEventInfo();
    void LoadBeamInfo();

    void LoadRWMBRFBESInfo();

    void LoadAllTankHits();
    void LoadDirectParentIDsMCHits();
    void LoadSiPMHits();

    void LoadLAPPDInfo();
    void FillLAPPDInfo();
    void FillLAPPDHit();
    void FillLAPPDPulse();

    bool LoadClusterInfo();

    void LoadMRDCluster();

    void LoadMRDInfo();
    void LoadLAPPDRecoInfo();
    void FillLAPPDRecoInfo();
    void FillLAPPDWaveform();
    void FillLAPPDMCHitInfo();

    bool FillMCTruthInfo();
    bool FillTankRecoInfo();
    int LoadMRDTrackReco(int SubEventNumber);
    void LoadAllMRDHits(bool isData);
    void FillRecoDebugInfo();
    void FillTruthRecoDiffInfo(bool got_mc, bool got_reco);

    void RecoSummary();
    void LoadTankClusterHits(std::vector<Hit> cluster_hits);
    void LoadTankClusterHitsMC(std::vector<MCHit> cluster_hits, std::vector<unsigned long> cluster_detkeys);
    bool LoadTankClusterClassifiers(double cluster_time);

    vector<IDConfigRecord> LoadIDConfig(const string& filename);
    tuple<int, string> queryNearestID(const vector<IDConfigRecord>& data, int targetRun, int accid);
    tuple<int, string> queryNearestACCID(const vector<IDConfigRecord>& data, int targetRun, int manufacturerID);

    void ResetVariables();

private:
    // General variables
    bool isData = 1;
    bool hasGenie;

    int ANNIEEventTreeMakerVerbosity = 0;
    int v_error = 0;
    int v_warning = 1;
    int v_message = 2;
    int v_debug = 3;

    int EventNumberIndex = 0;

    // What events will be filled - Triggers
    bool fillAllTriggers; // if true, fill all events with any major trigger
    // if fillAllTriggers = false:
    bool fill_singleTrigger; // if true, only fill events with selected trigger, for example 14
    int fill_singleTriggerWord;
    // if fillAllTriggers = false and fill_singleTrigger = false:
    vector<int> fill_TriggerWord; // fill events with any of these triggers in this vector

    // What events will be filled - status
    bool fillCleanEventsOnly = 0; // Only output events not flagged by EventSelector tool

    // What information will be filled
    bool TankHitInfo_fill = 1;
    bool TankCluster_fill = 1;
    bool cluster_TankHitInfo_fill = 1;
    bool MRDHitInfo_fill = 1;
    bool LAPPDData_fill = 1;
    bool RWMBRF_fill = 1;
    bool LAPPD_PPS_fill = 1;
    bool LAPPD_Waveform_fill = 1;
    bool LAPPD_MC_fill = 0;

    // What reco information will be filled
    bool MCTruth_fill = 0; // Output the MC truth information
    bool TankReco_fill = 0;
    bool MRDReco_fill = 1;
    bool RecoDebug_fill = 0;         // Outputs results of Reconstruction at each step (best fits, FOMs, etc.)
    bool muonTruthRecoDiff_fill = 0; // Output difference in tmuonruth and reconstructed values
    bool SiPMPulseInfo_fill = 0;
    bool LAPPDReco_fill = 1;
    bool BeamInfo_fill = 1;
    bool RingCounting_fill = 0;

    TFile *fOutput_tfile = nullptr;
    TTree *fANNIETree = nullptr;
    Geometry *geom = nullptr;

    int processedEvents = 0;

    // Variables for filling the tree

    // EventInfo
    int fRunNumber;
    int fSubrunNumber;
    int fPartFileNumber;
    int fRunType = 0;
    int fEventNumber;
    int fPrimaryTriggerWord;
    int trigword;
    uint64_t fPrimaryTriggerTime;
    vector<uint64_t> fGroupedTriggerTime;
    vector<uint32_t> fGroupedTriggerWord;
    int fTriggerword;
    int fExtended;
    int fTankMRDCoinc;
    int fNoVeto;
    int fHasTank;
    int fHasMRD;
    int fHasLAPPD;
    std::string fMRDTriggerType;
    int fMRDTriggerTypeInt;

    ULong64_t fEventTimeTank;
    ULong64_t fEventTimeMRD;

    // beam information
    double fPot;
    int fBeamok;
    int fBunchRotationOn;
    double beam_E_TOR860;
    double beam_E_TOR875;
    double beam_THCURR;
    double beam_BTJT2;
    double beam_HP875;
    double beam_VP875;
    double beam_HPTG1;
    double beam_VPTG1;
    double beam_HPTG2;
    double beam_VPTG2;
    double beam_BTH2T2;
    double beam_B_BRRMPL;
    double beam_B_BRRMPQ;
    double beam_B_BRRMPS;
    double beam_B_BRRMP;
    uint64_t fBeamInfoTime;
    int64_t fBeamInfoTimeToTriggerDiff;

    // RWM, BRF and BES information
    double fRWMRisingStart;      // in ns, sample before the rising edge
    double fRWMRisingEnd;        // in ns, top of the rising edge
    double fRWMHalfRising;       // in ps, 50% point on the rising edge (interpolated)
    double fRWMFHWM;             // in ps, full width at half maximum (interpolated)
    double fRWMFirstPeak;        // in ns, first sample above 1600 ADC

    double fBRFFirstPeak;        // in ns, highest sample in the first 10 samples
    double fBRFAveragePeak;      // in ns, average peak position in 10-sample blocks
    double fBRFFirstPeakFit;     // in ps, 50% point on the first full rising edge (interpolated)

    double fBESstartTime;        // in ps, 50% point on the negative pulse's leading edge
    double fBESendTime;          // in ps, 50% point on the positive pulse's leading edge
    double fBESwidth;            // in ps, BESendTime - BESstartTime

    // TankHitInfo_fill
    int fNHits = 0;
    std::vector<int> fIsFiltered;
    std::vector<double> fHitX;
    std::vector<double> fHitY;
    std::vector<double> fHitZ;
    std::vector<double> fHitT;
    std::vector<double> fHitQ;
    std::vector<double> fHitPE;
    std::vector<int> fHitType;
    std::vector<int> fHitDetID;
    std::vector<int> fHitChankey;
    std::vector<int> fHitChankeyMC;
    std::vector<int> fHitPMTType;

    // DirectParent_MCHit_fill
    bool DirectParent_MCHit_fill = 0;
    std::vector<unsigned long>  fDirectParent_PMTID;
    std::vector<double> fDirectParent_HitTime;
    std::vector<std::vector<int>> fDirectParent_TrackIDs;
    std::vector<std::vector<int>> fDirectParent_PDGs;
    std::vector<int> fDirectParent_NeutronAncestorTrackID; //Stored unique neutron ancestor track ID for each MCHit, if it exists. -5 if no neutron ancestor found.
    std::vector<int> fDirectParent_NeutronAncestorPDG; //For now, we are storing Neutron's truth information. But, it could be exapand to other particle types if needed. -5 if no neutron ancestor found.
    std::vector<int> fDirectParent_NeutronAncestorClass; // 0 dark-noise, -5 non-neutron physics, 1 primary, 2 secondary-from-proton, 3 secondary-from-neutron, 4 secondary-other
    std::vector<int> fDirectParent_NeutronParentTrackID; // direct parent track ID of the stored neutron ancestor
    std::vector<int> fDirectParent_NeutronParentPDG; // direct parent PDG of the stored neutron ancestor
    std::vector<int> fDirectParent_IsDarknoise; // 1 if the pulse is pure dark noise, 0 otherwise
    // Immediate background particle: generalizes the neutron-only ancestry walk above to
    // any species via a shallow (at most one-step) walk that skips a leading e-/e+ direct
    // parent, since electrons/positrons are the ubiquitous last-step Cherenkov/ionization
    // carriers in a water Cherenkov detector and aren't informative as "the background particle."
    std::vector<int> fDirectParent_ImmediateAncestorTrackID; // -5 if dark noise or untraced
    std::vector<int> fDirectParent_ImmediateAncestorPDG; // -5 if dark noise or untraced
    std::vector<int> fDirectParent_ImmediateAncestorClass; // 0 dark-noise,1 neutron,2 muon,3 charged pion,4 proton,5 photon,6 kaon,7 electron/positron,8 other,-5 untraced
    // DISABLED: PrimaryAncestor (PrimaryParentID-based, never committed - kept for retrieval).
    // Replaced by the RootAncestor fields below, which reach the same top-of-tree particle by
    // walking DirectParentID, the same mechanism as the neutron scheme.
    // std::vector<int> fDirectParent_PrimaryAncestorTrackID; // -5 if dark noise or unresolved
    // std::vector<int> fDirectParent_PrimaryAncestorPDG;     // -5 if dark noise or unresolved

    // Root ancestor: the particle at the TOP of the DirectParentID chain, i.e. the
    // generator-level particle out of the neutrino interaction that this deposit descends
    // from. Derived by walking DirectParentID to its end -- the same mechanism as the
    // neutron scheme -- NOT from PrimaryParentID. Trust only where LineageStatus == 1.
    std::vector<int> fDirectParent_RootAncestorTrackID; // -5 if dark noise or unresolved
    std::vector<int> fDirectParent_RootAncestorPDG;     // -5 if dark noise or unresolved

    // FULL lineage per hit, the species-general analogue of the neutron scheme's
    // {NeutronAncestor, NeutronParent} pair but as a whole chain. Stored flattened
    // (CSR-style) rather than as vector<vector<int>>, which would need a custom ROOT
    // dictionary. To read hit i, take Depth[i] entries starting at sum(Depth[0..i-1]):
    //   chain_pdgs_of_hit_i = LineagePDG[offset : offset + LineageDepth[i]]
    // Order is nearest-first: [0] the hit's direct parent (nearly always e-/e+),
    // [1] its parent (e.g. a capture gamma), ... up to the generator primary.
    std::vector<int> fDirectParent_LineagePDG;     // concatenated over all hits in the event
    std::vector<int> fDirectParent_LineageTrackID; // concatenated, parallel to LineagePDG
    std::vector<int> fDirectParent_LineageDepth;   // per hit: number of entries contributed
    // per hit: 1 chain reached a generator primary (complete); 0 truncated because WCSim
    // did not save the next ancestor; -1 circular reference or depth cap; -5 dark noise
    std::vector<int> fDirectParent_LineageStatus;

    // SiPMPulseInfo_fill
    int fSiPM1NPulses;
    int fSiPM2NPulses;
    std::vector<double> fSiPMHitQ;
    std::vector<double> fSiPMHitT;
    std::vector<double> fSiPMHitAmplitude;
    std::vector<double> fSiPMNum;

    // LAPPDData_fill
    vector<IDConfigRecord> idConfigRecords; // save the conversion table between RunNumber, ACCID and ManufacturerID
    int fLAPPD_Count;
    vector<int> fLAPPD_ID;
    vector<string> fLAPPD_Position;
    
    vector<uint64_t> fLAPPD_Beamgate_ns_0;
    vector<uint64_t> fLAPPD_Timestamp_ns_0;
    vector<uint64_t> fLAPPD_Beamgate_Raw_0;
    vector<uint64_t> fLAPPD_Timestamp_Raw_0;
    vector<uint64_t> fLAPPD_Offset_0;
    vector<int> fLAPPD_TSCorrection_0;
    vector<int> fLAPPD_BGCorrection_0;
    vector<int> fLAPPD_OSInMinusPS_0;
    vector<uint64_t> fLAPPD_Beamgate_ns_1;
    vector<uint64_t> fLAPPD_Timestamp_ns_1;
    vector<uint64_t> fLAPPD_Beamgate_Raw_1;
    vector<uint64_t> fLAPPD_Timestamp_Raw_1;
    vector<uint64_t> fLAPPD_Offset_1;
    vector<int> fLAPPD_TSCorrection_1;
    vector<int> fLAPPD_BGCorrection_1;
    vector<int> fLAPPD_OSInMinusPS_1;

    vector<uint64_t> fLAPPD_BGPPSBefore_0;
    vector<uint64_t> fLAPPD_BGPPSAfter_0;
    vector<uint64_t> fLAPPD_BGPPSDiff_0;
    vector<int> fLAPPD_BGPPSMissing_0;
    vector<uint64_t> fLAPPD_TSPPSBefore_0;
    vector<uint64_t> fLAPPD_TSPPSAfter_0;
    vector<uint64_t> fLAPPD_TSPPSDiff_0;
    vector<int> fLAPPD_TSPPSMissing_0;
    vector<uint64_t> fLAPPD_BGPPSBefore_1;
    vector<uint64_t> fLAPPD_BGPPSAfter_1;
    vector<uint64_t> fLAPPD_BGPPSDiff_1;
    vector<int> fLAPPD_BGPPSMissing_1;
    vector<uint64_t> fLAPPD_TSPPSBefore_1;
    vector<uint64_t> fLAPPD_TSPPSAfter_1;
    vector<uint64_t> fLAPPD_TSPPSDiff_1;
    vector<int> fLAPPD_TSPPSMissing_1;

    vector<int> fLAPPD_BG_switchBit0;
    vector<int> fLAPPD_BG_switchBit1;

    // LAPPD Reco Fill
    vector<uint64_t> fLAPPDPulseTimeStampUL;
    vector<uint64_t> fLAPPDPulseBeamgateUL;
    vector<int> fLAPPD_IDs;
    vector<int> fChannelID;
    vector<double> fPulsePeakTime;
    vector<double> fPulseHalfHeightTime;
    vector<double> fPulseCharge;
    vector<double> fPulsePeakAmp;
    vector<double> fPulseStart;
    vector<double> fPulseEnd;
    vector<double> fPulseWidth;
    vector<int> fPulseSide;
    vector<int> fPulseStripNum;
    vector<double> fPulseBaseline;
    vector<double> fPulseFollowTime;
    vector<double> fPulseFollowCharge;
    std::map<int, double> fChannelBaseline;

    vector<uint64_t> fLAPPDHitTimeStampUL;
    vector<uint64_t> fLAPPDHitBeamgateUL;
    vector<int> fLAPPDHit_IDs;
    vector<int> fLAPPDHitChannel;
    vector<int> fLAPPDHitStrip;
    vector<double> fLAPPDHitTime;
    vector<double> fLAPPDHitAmp;
    vector<double> fLAPPDHitParallelPos;
    vector<double> fLAPPDHitTransversePos;
    vector<double> fLAPPDHitP1StartTime;
    vector<double> fLAPPDHitP2StartTime;
    vector<double> fLAPPDHitP1EndTime;
    vector<double> fLAPPDHitP2EndTime;
    vector<double> fLAPPDHitP1PeakTime;
    vector<double> fLAPPDHitP2PeakTime;
    vector<double> fLAPPDHitP1PeakAmp;
    vector<double> fLAPPDHitP2PeakAmp;
    vector<double> fLAPPDHitP1HalfHeightTime;
    vector<double> fLAPPDHitP2HalfHeightTime;
    vector<double> fLAPPDHitP1HalfEndTime;
    vector<double> fLAPPDHitP2HalfEndTime;
    vector<double> fLAPPDHitP1Charge;
    vector<double> fLAPPDHitP2Charge;
    vector<double> fLAPPDHitP1Baseline;
    vector<double> fLAPPDHitP2Baseline;
    vector<double> fLAPPDHitP1FollowTime;
    vector<double> fLAPPDHitP2FollowTime;
    vector<double> fLAPPDHitP1FollowCharge;
    vector<double> fLAPPDHitP2FollowCharge;

    // LAPPD waveform Fill
    string LAPPDWaveformInputLabel;
    vector<vector<double>> fLAPPDWaveforms;

    // LAPPD MC Hit info, loaded from WCSim
    vector<int> fLAPPDMCHitTubeIDs;
    vector<unsigned long> fLAPPDMCHitChankeys;
    vector<double> fLAPPDMCHitTime;
    vector<double> fLAPPDMCHitCharge;
    vector<double> fLAPPDMCHitX;
    vector<double> fLAPPDMCHitY;
    vector<double> fLAPPDMCHitZ;
    vector<double> fLAPPDMCHitParallelPos;
    vector<double> fLAPPDMCHitTransversePos;

    // finished ****************************************************

    // tank cluster information

    int fNumberOfClusters; // how many clusters in this event
    // vector<int> fClusterIndex; // index of which cluster this data belongs to
    vector<int> fClusterHits; // how many hits in this cluster
    vector<double> fClusterChargeV;
    vector<double> fClusterTimeV;
    vector<double> fClusterPEV;

    vector<vector<double>> fCluster_HitX; // each vector is a cluster, each element is a hit in that cluster
    vector<vector<double>> fCluster_HitY;
    vector<vector<double>> fCluster_HitZ;
    vector<vector<double>> fCluster_HitT;
    vector<vector<double>> fCluster_HitQ;
    vector<vector<double>> fCluster_HitPE;
    vector<vector<int>> fCluster_HitType;
    vector<vector<int>> fCluster_HitDetID;
    vector<vector<int>> fCluster_HitChankey;
    vector<vector<int>> fCluster_HitChankeyMC;
    vector<vector<int>> fCluster_HitPMTType;

    vector<double> fClusterMaxPEV;
    vector<double> fClusterChargePointXV;
    vector<double> fClusterChargePointYV;
    vector<double> fClusterChargePointZV;
    vector<double> fClusterChargeBalanceV;

    // MRD cluster information
    ULong64_t fEventTimeMRD_Tree;
    int fMRDClusterNumber;
    std::vector<int> fMRDClusterHitNumber;
    std::vector<double> fMRDClusterTime;
    std::vector<double> fMRDClusterTimeSigma;

    // MRDHitInfo_fill
    int fVetoHit;
    std::vector<int> fMRDHitClusterIndex;
    std::vector<double> fMRDHitT;
    std::vector<double> fMRDHitCharge;
    std::vector<int> fMRDHitDigitPMT;
    std::vector<int> fMRDHitDetID;
    std::vector<int> fMRDHitChankey;
    std::vector<int> fMRDHitChankeyMC;

    std::vector<double> fFMVHitT;
    std::vector<int> fFMVHitDetID;
    std::vector<int> fFMVHitChankey;
    std::vector<int> fFMVHitChankeyMC;

    // MRDReco_fill
    int fNumMRDClusterTracks;
    std::vector<double> fMRDTrackAngle;
    std::vector<double> fMRDTrackAngleError;
    std::vector<double> fMRDPenetrationDepth;
    std::vector<double> fMRDTrackLength;
    std::vector<double> fMRDEntryPointRadius;
    std::vector<double> fMRDEnergyLoss;
    std::vector<double> fMRDEnergyLossError;
    std::vector<double> fMRDTrackStartX;
    std::vector<double> fMRDTrackStartY;
    std::vector<double> fMRDTrackStartZ;
    std::vector<double> fMRDTrackStopX;
    std::vector<double> fMRDTrackStopY;
    std::vector<double> fMRDTrackStopZ;
    std::vector<bool> fMRDSide;
    std::vector<bool> fMRDStop;
    std::vector<bool> fMRDThrough;
    std::vector<int> fMRDClusterIndex;

    std::vector<int> fNumClusterTracks;

    // fillCleanEventsOnly
    int fEventStatusApplied;
    int fEventStatusFlagged;

    // MCTruth_fill
    // ************ MC Truth Information **************** //
    uint64_t fMCEventNum;
    uint16_t fMCTriggerNum;
    int fiMCTriggerNum;
    // True muon
    double fTrueVtxX;
    double fTrueVtxY;
    double fTrueVtxZ;
    double fTrueVtxTime;
    double fTrueDirX;
    double fTrueDirY;
    double fTrueDirZ;
    double fTrueAngle;
    double fTruePhi;
    double fTrueMuonEnergy;
    int fTruePrimaryPdg;
    double fTrueTrackLengthInWater;
    double fTrueTrackLengthInMRD;
    std::vector<int> *fTruePrimaryPdgs = nullptr;
    std::vector<double> *fTrueNeutCapVtxX = nullptr;
    std::vector<double> *fTrueNeutCapVtxY = nullptr;
    std::vector<double> *fTrueNeutCapVtxZ = nullptr;
    std::vector<double> *fTrueNeutCapNucleus = nullptr;
    std::vector<double> *fTrueNeutCapTime = nullptr;
    std::vector<double> *fTrueNeutCapGammas = nullptr;
    std::vector<double> *fTrueNeutCapE = nullptr;
    std::vector<double> *fTrueNeutCapGammaE = nullptr;
    int fTrueMultiRing;

    // Genie information for event
    double fTrueNeutrinoEnergy;
    double fTrueNeutrinoMomentum_X;
    double fTrueNeutrinoMomentum_Y;
    double fTrueNeutrinoMomentum_Z;
    double fTrueNuIntxVtx_X;
    double fTrueNuIntxVtx_Y;
    double fTrueNuIntxVtx_Z;
    double fTrueNuIntxVtx_T;
    double fTrueFSLVtx_X;
    double fTrueFSLVtx_Y;
    double fTrueFSLVtx_Z;
    double fTrueFSLMomentum_X;
    double fTrueFSLMomentum_Y;
    double fTrueFSLMomentum_Z;
    double fTrueFSLTime;
    double fTrueFSLMass;
    int fTrueFSLPdg;
    double fTrueFSLEnergy;
    double fTrueQ2;
    int fTrueCC;
    int fTrueNC;
    int fTrueQEL;
    int fTrueRES;
    int fTrueDIS;
    int fTrueCOH;
    int fTrueMEC;
    int fTrueNeutrons;
    int fTrueProtons;
    int fTruePi0;
    int fTruePiPlus;
    int fTruePiPlusCher;
    int fTruePiMinus;
    int fTruePiMinusCher;
    int fTrueKPlus;
    int fTrueKPlusCher;
    int fTrueKMinus;
    int fTrueKMinusCher;

    // TankReco_fill
    double fRecoVtxX;
    double fRecoVtxY;
    double fRecoVtxZ;
    double fRecoVtxTime;
    double fRecoVtxFOM;
    double fRecoDirX;
    double fRecoDirY;
    double fRecoDirZ;
    double fRecoAngle;
    double fRecoPhi;
    int fRecoStatus;

    // RingCounting_fill
    double fRC_singleRingP;
    double fRC_multiRingP;

    // RecoDebug_fill
    //  **************** Full reco chain information ************* //
    //   seed vertices
    std::vector<double> fSeedVtxX;
    std::vector<double> fSeedVtxY;
    std::vector<double> fSeedVtxZ;
    std::vector<double> fSeedVtxFOM;
    double fSeedVtxTime;

    // Reco vertex
    // Point Position Vertex
    double fPointPosX;
    double fPointPosY;
    double fPointPosZ;
    double fPointPosTime;
    double fPointPosFOM;
    int fPointPosStatus;
    double fPointDirX;
    double fPointDirY;
    double fPointDirZ;
    double fPointDirTime;
    double fPointDirFOM;
    int fPointDirStatus;

    // Point Vertex Finder
    double fPointVtxPosX;
    double fPointVtxPosY;
    double fPointVtxPosZ;
    double fPointVtxTime;
    double fPointVtxDirX;
    double fPointVtxDirY;
    double fPointVtxDirZ;
    double fPointVtxFOM;
    int fPointVtxStatus;

    // muonTruthRecoDiff_fill
    // ************* Difference between MC and Truth *********** //
    double fDeltaVtxX;
    double fDeltaVtxY;
    double fDeltaVtxZ;
    double fDeltaVtxR;
    double fDeltaVtxT;
    double fDeltaParallel;
    double fDeltaPerpendicular;
    double fDeltaAzimuth;
    double fDeltaZenith;
    double fDeltaAngle;

    // Pion and kaon counts for event
    int fPi0Count;
    int fPiPlusCount;
    int fPiMinusCount;
    int fK0Count;
    int fKPlusCount;
    int fKMinusCount;

    //********************************************************************************************************************

    // data variables for filling the tree
    // Event Info
    std::map<std::string, bool> fDataStreams;
    std::map<uint64_t, uint32_t> GroupedTrigger;

    // LAPPDData_fill
    std::map<uint64_t, PsecData> LAPPDDataMap;
    
    std::map<uint64_t, uint64_t> LAPPDBeamgate_ns_0;
    std::map<uint64_t, uint64_t> LAPPDTimeStamps_ns_0;
    std::map<uint64_t, uint64_t> LAPPDTimeStampsRaw_0;
    std::map<uint64_t, uint64_t> LAPPDBeamgatesRaw_0;
    std::map<uint64_t, uint64_t> LAPPDOffsets_0;
    std::map<uint64_t, int> LAPPDTSCorrection_0;
    std::map<uint64_t, int> LAPPDBGCorrection_0;
    std::map<uint64_t, int> LAPPDOSInMinusPS_0;
    std::map<uint64_t, uint64_t> LAPPDBeamgate_ns_1;
    std::map<uint64_t, uint64_t> LAPPDTimeStamps_ns_1;
    std::map<uint64_t, uint64_t> LAPPDTimeStampsRaw_1;
    std::map<uint64_t, uint64_t> LAPPDBeamgatesRaw_1;
    std::map<uint64_t, uint64_t> LAPPDOffsets_1;
    std::map<uint64_t, int> LAPPDTSCorrection_1;
    std::map<uint64_t, int> LAPPDBGCorrection_1;
    std::map<uint64_t, int> LAPPDOSInMinusPS_1;

    std::map<uint64_t, uint64_t> LAPPDBG_PPSBefore_0;
    std::map<uint64_t, uint64_t> LAPPDBG_PPSAfter_0;
    std::map<uint64_t, uint64_t> LAPPDBG_PPSDiff_0;
    std::map<uint64_t, int> LAPPDBG_PPSMissing_0;
    std::map<uint64_t, uint64_t> LAPPDTS_PPSBefore_0;
    std::map<uint64_t, uint64_t> LAPPDTS_PPSAfter_0;
    std::map<uint64_t, uint64_t> LAPPDTS_PPSDiff_0;
    std::map<uint64_t, int> LAPPDTS_PPSMissing_0;
    std::map<uint64_t, uint64_t> LAPPDBG_PPSBefore_1;
    std::map<uint64_t, uint64_t> LAPPDBG_PPSAfter_1;
    std::map<uint64_t, uint64_t> LAPPDBG_PPSDiff_1;
    std::map<uint64_t, int> LAPPDBG_PPSMissing_1;
    std::map<uint64_t, uint64_t> LAPPDTS_PPSBefore_1;
    std::map<uint64_t, uint64_t> LAPPDTS_PPSAfter_1;
    std::map<uint64_t, uint64_t> LAPPDTS_PPSDiff_1;
    std::map<uint64_t, int> LAPPDTS_PPSMissing_1;

    std::map<int, vector<int>> SwitchBitBG; 

    std::map<unsigned long, vector<vector<LAPPDPulse>>> lappdPulses;
    std::map<unsigned long, vector<LAPPDHit>> lappdHits;

    //********************************************************************************************************************

    // detector maps, don't clear
    std::map<int, std::string> *AuxChannelNumToTypeMap;
    std::map<int, double> ChannelKeyToSPEMap;

    std::map<int, unsigned long> pmtid_to_channelkey;
    std::map<unsigned long, int> channelkey_to_pmtid;
    std::map<unsigned long, int> channelkey_to_mrdpmtid;
    std::map<int, unsigned long> mrdpmtid_to_channelkey_data;
    std::map<unsigned long, int> channelkey_to_faccpmtid;
    std::map<int, unsigned long> faccpmtid_to_channelkey_data;

    //********************************************************************************************************************
    // some left not used objects

    // left for raw data
    std::vector<int> fADCWaveformChankeys;
    std::vector<int> fADCWaveformSamples;

    // ************ Muon reconstruction level information ******** //
    std::string MRDTriggertype;
};

#endif
