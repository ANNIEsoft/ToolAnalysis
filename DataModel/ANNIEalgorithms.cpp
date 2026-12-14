#include "ANNIEalgorithms.h"
#include "Particle.h"
#include <set>

double FindPulseMax(std::vector<double> *theWav, double &themax, int &maxbin, double &themin, int &minbin){

  std::cout<<"Finding Pulse Max"<<std::endl;

  themax=0;
  maxbin=0;

  int tracesize = theWav->size();
  for(int i=0; i<tracesize; i++){

    if(themax<theWav->at(i)){
      themax = theWav->at(i);
      maxbin=i;
    }

    if(themin>theWav->at(i)){
      themin = theWav->at(i);
      minbin=i;
    }


  }

  return themax;

}

std::string GetStdoutFromCommand(std::string cmd){
	/*
	  credit: Jeremy Morgan, source:
	  https://www.jeremymorgan.com/tutorials/c-programming/how-to-capture-the-output-of-a-linux-command-in-c/
	*/
	std::string data;
	FILE * stream;
	const int max_buffer = 256;
	char buffer[max_buffer];
	cmd.append(" 2>&1");
	
	stream = popen(cmd.c_str(), "r");
	if(stream){
		while(!feof(stream)){
			if (fgets(buffer, max_buffer, stream) != NULL) data.append(buffer);
		}
		pclose(stream);
	}
	return data;
}

int MCParentIndex(int index, std::vector<MCParticle>& particles, const std::map<int,int>& trackid_to_index){
  int parent_id = particles.at(index).GetDirectParentID();
  if(parent_id==0) return -1;
  auto it = trackid_to_index.find(parent_id);
  return (it==trackid_to_index.end()) ? -2 : it->second;
}

std::vector<int> MCLineage(int index, std::vector<MCParticle>& particles, const std::map<int,int>& trackid_to_index, int& status){
  std::vector<int> lineage;
  std::set<int> seen;
  while(true){
    if(!seen.insert(index).second){ status = -1; break; }
    lineage.push_back(index);
    int parent = MCParentIndex(index, particles, trackid_to_index);
    if(parent==-1){ status = 1; break; }
    if(parent==-2){ status = 0; break; }
    index = parent;
  }
  return lineage;
}

int MCNeutronAncestor(int index, std::vector<MCParticle>& particles, const std::map<int,int>& trackid_to_index){
  int status;
  for(int i : MCLineage(index, particles, trackid_to_index, status)){
    if(particles.at(i).GetPdgCode()==2112) return i;
  }
  return -1;
}

int MCNeutronAncestorClass(int index, std::vector<MCParticle>& particles, const std::map<int,int>& trackid_to_index){
  int neutron = MCNeutronAncestor(index, particles, trackid_to_index);
  if(neutron<0) return -5;
  int parent = MCParentIndex(neutron, particles, trackid_to_index);
  if(parent==-1) return 1;
  if(parent>=0 && particles.at(parent).GetPdgCode()==2212) return 2;
  if(parent>=0 && particles.at(parent).GetPdgCode()==2112) return 3;
  return 4;
}
