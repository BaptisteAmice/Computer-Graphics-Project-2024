#include <Viewer.hpp>
#include <ShaderProgram.hpp>

#include <texturing/TexturedPlaneRenderable.hpp>
#include <texturing/TexturedCubeRenderable.hpp>
#include <texturing/TexturedMeshRenderable.hpp>
#include <texturing/MultiTexturedCubeRenderable.hpp>
#include <texturing/MipMapCubeRenderable.hpp>
#include <texturing/BillBoardPlaneRenderable.hpp>
#include <lighting/DirectionalLightRenderable.hpp>
#include <texturing/TexturedTriangleRenderable.hpp>
#include <texturing/CubeMapRenderable.hpp>
#include <FrameRenderable.hpp>

#include <iostream>
#include <lighting/LightedMeshRenderable.hpp>
#include <lighting/LightedCubeRenderable.hpp>
#include <lighting/LightedCylinderRenderable.hpp>
#include <lighting/DirectionalLightRenderable.hpp>
#include <lighting/PointLightRenderable.hpp>
#include <lighting/SpotLightRenderable.hpp>

#include <dynamics/DynamicSystemRenderable.hpp>
#include <dynamics/DampingForceField.hpp>
#include <dynamics/ConstantForceField.hpp>
#include <dynamics/SpringForceField.hpp>
#include <dynamics/EulerExplicitSolver.hpp>

#include <dynamics/ParticleRenderable.hpp>
#include <dynamics/ParticleListRenderable.hpp>
#include <dynamics/ConstantForceFieldRenderable.hpp>
#include <dynamics/SpringForceFieldRenderable.hpp>
#include <dynamics/SpringListRenderable.hpp>
#include <dynamics/SpringListRenderableGarland.hpp>
#include <dynamics/ControlledForceFieldRenderable.hpp>

#include <texturing/CubeMapRenderable.hpp>
#include <texturing/EnvMapMeshRenderable.hpp>
#include <QuadMeshRenderable.hpp>

void initialize_scene( Viewer& viewer, ParticlePtr& ball, ParticlePtr& badlyFixed)
{

    //////////////////////////VIEWER AND SYSTEM////////////////////
    //Set the initial camera position
    viewer.getCamera().setViewMatrix(glm::lookAt(glm::vec3(0, 2, 8), glm::vec3(0, 2, 0), glm::vec3(0, 3, 0)));

    //Initialize a dynamic system (Solver, Time step, Restitution coefficient)
    DynamicSystemPtr system = std::make_shared<DynamicSystem>();
    EulerExplicitSolverPtr solver = std::make_shared<EulerExplicitSolver>();
    system->setSolver(solver);
    system->setDt(0.01);

    //Activate collision detection
    system->setCollisionsDetection(true);

    //Initialize the restitution coefficient for collision
    //1.0 = full elastic response
    //0.0 = full absorption
    system->setRestitution(0.83f);

    //Create a renderable associated to the dynamic system
    //This renderable is responsible for calling DynamicSystem::computeSimulationStep() in the animate() function
    //It is also responsible for some of the key/mouse events
    DynamicSystemRenderablePtr systemRenderable = std::make_shared<DynamicSystemRenderable>(system);
    viewer.addRenderable(systemRenderable);

    ////////////////////////////////////SHADERS////////////////////
    //Default shader
    ShaderProgramPtr flatShader = std::make_shared<ShaderProgram>(  "../../sfmlGraphicsPipeline/shaders/flatVertex.glsl",
                                                                    "../../sfmlGraphicsPipeline/shaders/flatFragment.glsl");
    viewer.addShaderProgram( flatShader );

    //Add a 3D frame to the viewer
    FrameRenderablePtr frame = std::make_shared<FrameRenderable>(flatShader);
    viewer.addRenderable(frame);

    //Textured shader
    ShaderProgramPtr texShader = std::make_shared<ShaderProgram>(   "../../sfmlGraphicsPipeline/shaders/simpleTextureVertex.glsl",
                                                                    "../../sfmlGraphicsPipeline/shaders/simpleTextureFragment.glsl");
    viewer.addShaderProgram( texShader );

    //Define a shader that encode an illumination model
    ShaderProgramPtr phongShader = std::make_shared<ShaderProgram>( "../../sfmlGraphicsPipeline/shaders/phongVertex.glsl", 
                                                                    "../../sfmlGraphicsPipeline/shaders/phongFragment.glsl");
    viewer.addShaderProgram( phongShader );

    ShaderProgramPtr cubeMapShader = std::make_shared<ShaderProgram>(  "../../sfmlGraphicsPipeline/shaders/cubeMapVertex.glsl",
                                                                    "../../sfmlGraphicsPipeline/shaders/cubeMapFragment.glsl");
    viewer.addShaderProgram(cubeMapShader);
    ShaderProgramPtr envmapShader = std::make_shared<ShaderProgram>(  "../../sfmlGraphicsPipeline/shaders/envmapVertex.glsl",
                                                                    "../../sfmlGraphicsPipeline/shaders/envmapFragment.glsl");
    viewer.addShaderProgram(envmapShader);
    ShaderProgramPtr multiTexShader = std::make_shared<ShaderProgram>(
            "../../sfmlGraphicsPipeline/shaders/multiTextureVertex.glsl",
            "../../sfmlGraphicsPipeline/shaders/multiTextureFragment.glsl");
    ShaderProgramPtr multiTexNormalShader = std::make_shared<ShaderProgram>(
        "../../sfmlGraphicsPipeline/shaders/multiTextureVertex.glsl",
        "../../sfmlGraphicsPipeline/shaders/multiTextureNormalFragment.glsl");
    viewer.addShaderProgram( multiTexShader );
    viewer.addShaderProgram( multiTexNormalShader );

    ShaderProgramPtr nonRigidShader = std::make_shared<ShaderProgram>(  "../../sfmlGraphicsPipeline/shaders/nonRigidVertex.glsl",
                                                                    "../../sfmlGraphicsPipeline/shaders/nonRigidFragment.glsl");
    viewer.addShaderProgram(nonRigidShader);

    ShaderProgramPtr instancedShader = std::make_shared<ShaderProgram>(
        "../../sfmlGraphicsPipeline/shaders/instancedVertex.glsl",
        "../../sfmlGraphicsPipeline/shaders/instancedFragment.glsl");
    viewer.addShaderProgram(instancedShader);

    ////////////////////////////////////RENDERABLES////////////////////

    std::string cubemap_dir = "../../sfmlGraphicsPipeline/textures/bedroom";
    auto cubemap = std::make_shared<CubeMapRenderable>(cubeMapShader, cubemap_dir);
    viewer.addRenderable(cubemap);

    std::string lightbox_dir = "../../sfmlGraphicsPipeline/textures/bedroom/test";
    
    /////Train

    std::string locomotive_mesh_path = "./../../sfmlGraphicsPipeline/meshes/locomotive.obj";
	std::string locomotive_texture_path = "./../../sfmlGraphicsPipeline/textures/locomotive.png";
    
    auto trainMat = std::make_shared<Material>(glm::vec3(0), glm::vec3(1), glm::vec3(1), 100.0f);
    auto locomotive = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        locomotive_mesh_path,
        trainMat,
        locomotive_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale 0.1
    locomotive->setLocalTransform(glm::scale(locomotive->getLocalTransform(), glm::vec3(0.1,0.1,0.1)));
    viewer.addRenderable(locomotive);

    float carriage_length = 6.9;

    std::string carriage_mesh_path = "./../../sfmlGraphicsPipeline/meshes/carriage.obj";
    std::string red_texture_path = "./../../sfmlGraphicsPipeline/textures/colors/red.png";
    std::string yellow_texture_path = "./../../sfmlGraphicsPipeline/textures/colors/yellow.png";
    std::string green_texture_path = "./../../sfmlGraphicsPipeline/textures/colors/green.png";

    auto carriage1 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        carriage_mesh_path,
        trainMat,
        red_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale 0.1
    carriage1->setLocalTransform(glm::scale(carriage1->getLocalTransform(), glm::vec3(0.1,0.1,0.1)));
    //Move behind the locomotive
    carriage1->setLocalTransform(glm::translate(carriage1->getLocalTransform(), glm::vec3(0,0,carriage_length)));
    viewer.addRenderable(carriage1);

    auto carriage2 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        carriage_mesh_path,
        trainMat,
        yellow_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale 0.1
    carriage2->setLocalTransform(glm::scale(carriage2->getLocalTransform(), glm::vec3(0.1,0.1,0.1)));
    //Move behind the first carriage
    carriage2->setLocalTransform(glm::translate(carriage2->getLocalTransform(), glm::vec3(0,0,carriage_length*2)));
    viewer.addRenderable(carriage2);

    auto carriage3 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        carriage_mesh_path,
        trainMat,
        green_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale 0.1
    carriage3->setLocalTransform(glm::scale(carriage3->getLocalTransform(), glm::vec3(0.1,0.1,0.1)));
    //Move behind the second carriage
    carriage3->setLocalTransform(glm::translate(carriage3->getLocalTransform(), glm::vec3(0,0,carriage_length*3)));
    viewer.addRenderable(carriage3);

    HierarchicalRenderable ::addChild(locomotive, carriage1);
    HierarchicalRenderable ::addChild(carriage1, carriage2);
    HierarchicalRenderable ::addChild(carriage2, carriage3);

    /////Floor

    std::string floor_texture_path = "../../sfmlGraphicsPipeline/textures/parquet.jpg";
    TexturedPlaneRenderablePtr floorPlane = std::make_shared<TexturedPlaneRenderable>(texShader, floor_texture_path);
    //offset a little to make it less weird, and a lot to hide the cube
    floorPlane->setLocalTransform(glm::translate(floorPlane->getLocalTransform(), glm::vec3(0.007,0.25,0)));
    floorPlane->setGlobalTransform(getScaleMatrix(200));
    //rotate the plane to be horizontal
    floorPlane->setGlobalTransform(glm::rotate(floorPlane->getGlobalTransform(), glm::radians(-90.0f), glm::vec3(1,0,0)));
    //m_wrap_option(2), m_filter_option(2) //todo
    floorPlane->setWrapOption(2);
    viewer.addRenderable(floorPlane);

    //Initialize a plane from 3 points and add it to the system as an obstacle
    glm::vec3 p1(1.0,0.0,1.0),p2(1.0,0.0,-1.0), p3(-1.0,0.0,-1.0), p4(-1.0,0.0,1.0);
    PlanePtr plane = std::make_shared<Plane>(p1, p2, p3);
    system->addPlaneObstacle(plane);

        /*
    std::string texture_path = "./../../sfmlGraphicsPipeline/textures/parquet.jpg";
    std::string normal_map_path = "./../../sfmlGraphicsPipeline/textures/parquet_normal.jpg";
    auto mtcube2 = std::make_shared<MultiTexturedCubeRenderable>(multiTexNormalShader, texture_path, normal_map_path);
    //scale 
    mtcube2->setLocalTransform(glm::scale(mtcube2->getLocalTransform(), glm::vec3(1,0.1,1)));
    //move
    mtcube2->setLocalTransform(glm::translate(mtcube2->getLocalTransform(), glm::vec3(0,1,0)));
    viewer.addRenderable(mtcube2);*/

    /////Track
    std::string wood_texture_path = "./../../sfmlGraphicsPipeline/textures/wood.jpg";

    auto trackMat = std::make_shared<Material>(glm::vec3(0), glm::vec3(1), glm::vec3(1), 100.0f);

    std::string track_circle_mesh_path = "./../../sfmlGraphicsPipeline/meshes/circle_bigger.obj";
    auto track_circle = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        track_circle_mesh_path,
        trackMat,
        wood_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale 0.1
    track_circle->setLocalTransform(glm::scale(track_circle->getLocalTransform(), glm::vec3(0.1,0.1,0.1)));
    //Move
    track_circle->setLocalTransform(glm::translate(track_circle->getLocalTransform(), glm::vec3(0,1.203,0)));
    viewer.addRenderable(track_circle);

    /////Arch

    auto cubeArchTop = std::make_shared<LightedCubeRenderable>(phongShader, true, Material::Plastic("red"));
    cubeArchTop->setLocalTransform(glm::scale(cubeArchTop->getLocalTransform(), glm::vec3(1,0.2,1)));
    viewer.addRenderable(cubeArchTop);

    auto cubeArchPillarLeft = std::make_shared<LightedCubeRenderable>(phongShader, true, Material::Plastic("green"));
    cubeArchPillarLeft->setLocalTransform(glm::scale(cubeArchPillarLeft->getLocalTransform(), glm::vec3(0.2,1,0.9)));
    cubeArchPillarLeft->setLocalTransform(glm::translate(cubeArchPillarLeft->getLocalTransform(), glm::vec3(-1.8,-0.5,0)));
    viewer.addRenderable(cubeArchPillarLeft);

    auto cubeArchPillarRight = std::make_shared<LightedCubeRenderable>(phongShader, true, Material::Plastic("yellow"));
    cubeArchPillarRight->setLocalTransform(glm::scale(cubeArchPillarRight->getLocalTransform(), glm::vec3(0.2,1,0.9)));
    cubeArchPillarRight->setLocalTransform(glm::translate(cubeArchPillarRight->getLocalTransform(), glm::vec3(1.8,-0.5,0)));
    viewer.addRenderable(cubeArchPillarRight);

    HierarchicalRenderable ::addChild(cubeArchTop, cubeArchPillarLeft);
    HierarchicalRenderable ::addChild(cubeArchTop, cubeArchPillarRight);

    //global move
    //rotate
    cubeArchTop->setGlobalTransform(glm::rotate(cubeArchTop->getGlobalTransform(), glm::radians(45.0f), glm::vec3(0,1,0)));
    //translate
    cubeArchTop->setGlobalTransform(glm::translate(cubeArchTop->getGlobalTransform(), glm::vec3(3.0,1.001,0)));

    /////Cubes

    auto woodenCubeMat = std::make_shared<Material>(glm::vec3(0), glm::vec3(1), glm::vec3(1), 100.0f);

    std::string cuba_A_mesh_path = "./../../sfmlGraphicsPipeline/meshes/cube_a.obj";
    std::string cube_A_texture_path = "./../../sfmlGraphicsPipeline/textures/cube_a.png";
    auto cuba_A = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        cuba_A_mesh_path,
        woodenCubeMat,
        cube_A_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale
    cuba_A->setLocalTransform(glm::scale(cuba_A->getLocalTransform(), glm::vec3(0.5,0.5,0.5)));
    //Move
    cuba_A->setLocalTransform(glm::translate(cuba_A->getLocalTransform(), glm::vec3(-13,1.01,0)));
    viewer.addRenderable(cuba_A);

    std::string cuba_B_mesh_path = "./../../sfmlGraphicsPipeline/meshes/cube_b.obj";
    std::string cube_B_texture_path = "./../../sfmlGraphicsPipeline/textures/cube_b.png";
    auto cuba_b = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        cuba_B_mesh_path,
        woodenCubeMat,
        cube_B_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale
    cuba_b->setLocalTransform(glm::scale(cuba_b->getLocalTransform(), glm::vec3(0.5,0.5,0.5)));
    //Move
    cuba_b->setLocalTransform(glm::translate(cuba_b->getLocalTransform(), glm::vec3(-12,1.01,-3)));
    //rotate
    cuba_b->setLocalTransform(glm::rotate(cuba_b->getLocalTransform(), glm::radians(45.0f), glm::vec3(0,1,0)));
    viewer.addRenderable(cuba_b);

    std::string cuba_C_mesh_path = "./../../sfmlGraphicsPipeline/meshes/cube_c.obj";
    std::string cube_C_texture_path = "./../../sfmlGraphicsPipeline/textures/cube_c.png";
    auto cuba_c = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        cuba_C_mesh_path,
        woodenCubeMat,
        cube_C_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale
    cuba_c->setLocalTransform(glm::scale(cuba_c->getLocalTransform(), glm::vec3(0.5,0.5,0.5)));
    //Move
    cuba_c->setLocalTransform(glm::translate(cuba_c->getLocalTransform(), glm::vec3(-17,1.01,-55)));
    viewer.addRenderable(cuba_c);

    std::string cuba_D_mesh_path = "./../../sfmlGraphicsPipeline/meshes/cube_d.obj";
    std::string cube_D_texture_path = "./../../sfmlGraphicsPipeline/textures/cube_d.png";
    auto cuba_d = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        cuba_D_mesh_path,
        woodenCubeMat,
        cube_D_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale
    cuba_d->setLocalTransform(glm::scale(cuba_d->getLocalTransform(), glm::vec3(0.5,0.5,0.5)));
    //Move
    cuba_d->setLocalTransform(glm::translate(cuba_d->getLocalTransform(), glm::vec3(-30,1.01,-90)));
    viewer.addRenderable(cuba_d);

    std::string blue_texture_path = "./../../sfmlGraphicsPipeline/textures/colors/blue.png";
    auto carriage_loose1 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        carriage_mesh_path,
        trainMat,
        blue_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale 0.1
    carriage_loose1->setLocalTransform(glm::scale(carriage_loose1->getLocalTransform(), glm::vec3(0.1,0.1,0.1)));
    //Move
    carriage_loose1->setLocalTransform(glm::translate(carriage_loose1->getLocalTransform(), glm::vec3(-120,1.4,-600)));
    //viewer.addRenderable(carriage_loose1);

    std::string purple_texture_path = "./../../sfmlGraphicsPipeline/textures/colors/purple.png";
    auto carriage_loose2 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        carriage_mesh_path,
        trainMat,
        purple_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    //scale 0.1
    carriage_loose2->setLocalTransform(glm::scale(carriage_loose2->getLocalTransform(), glm::vec3(0.1,0.1,0.1)));
    //Move
    carriage_loose2->setLocalTransform(glm::translate(carriage_loose2->getLocalTransform(), glm::vec3(-5,1.4,-5)));
    //viewer.addRenderable(carriage_loose2);

    /////Table

    std::string plastic_table_mesh_path = "./../../sfmlGraphicsPipeline/meshes/plastic_table.obj";
    auto plasticTable = std::make_shared<LightedMeshRenderable>(phongShader, plastic_table_mesh_path, Material::Plastic("cyan"));
    //scale
    plasticTable->setGlobalTransform(glm::scale(plasticTable->getGlobalTransform(), glm::vec3(2,2,2)));
    //Move
    plasticTable->setGlobalTransform(glm::translate(plasticTable->getGlobalTransform(), glm::vec3(3,1.601,3.9)));
    viewer.addRenderable(plasticTable);

    //move from 7.4sec to be pulled
    //translate
    plasticTable->addGlobalTransformKeyframe(plasticTable->getGlobalTransform(), 0);
    plasticTable->addGlobalTransformKeyframe(glm::translate(plasticTable->getGlobalTransform(), glm::vec3(0.0,0.0,0)), 7.4);
    plasticTable->addGlobalTransformKeyframe(glm::translate(plasticTable->getGlobalTransform(), glm::vec3(0.2,0.0,0.3)), 7.6);
    plasticTable->addGlobalTransformKeyframe(glm::translate(plasticTable->getGlobalTransform(), glm::vec3(0.2,0.0,0.3)), 61);


    /////Stool

    std::string plastic_stool_mesh_path = "./../../sfmlGraphicsPipeline/meshes/stool.obj";
    auto stool = std::make_shared<LightedMeshRenderable>(phongShader, plastic_stool_mesh_path, Material::Plastic("cyan"));
    //scale
    stool->setGlobalTransform(glm::scale(stool->getGlobalTransform(), glm::vec3(2.5,2.5,2.5)));
    //Move
    stool->setGlobalTransform(glm::translate(stool->getGlobalTransform(), glm::vec3(5.8,0.595,3.5)));
    //rotate
    stool->setGlobalTransform(glm::rotate(stool->getGlobalTransform(), glm::radians(74.0f), glm::vec3(0,0,-1)));
    viewer.addRenderable(stool);

    /////pens
    auto penMat = std::make_shared<Material>(glm::vec3(0), glm::vec3(1), glm::vec3(1), 100.0f);

    std::string pen_mesh_path = "./../../sfmlGraphicsPipeline/meshes/pen.obj";
    std::string yellow_pen_texture_path = "./../../sfmlGraphicsPipeline/textures/pen_yellow.png";
    auto yellow_pen = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        pen_mesh_path,
        penMat,
        yellow_pen_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    yellow_pen->setGlobalTransform(glm::translate(yellow_pen->getGlobalTransform(), glm::vec3(5.8,3.55,7.2)));    
    yellow_pen->setGlobalTransform(glm::rotate(yellow_pen->getGlobalTransform(), glm::radians(90.0f), glm::vec3(1,0,-0.6)));
    viewer.addRenderable(yellow_pen);

    std::string red_pen_texture_path = "./../../sfmlGraphicsPipeline/textures/pen_red.png";
    auto red_pen = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        pen_mesh_path,
        penMat,
        red_pen_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    red_pen->setGlobalTransform(glm::translate(red_pen->getGlobalTransform(), glm::vec3(8,3.55,8)));
    red_pen->setGlobalTransform(glm::rotate(red_pen->getGlobalTransform(), glm::radians(90.0f), glm::vec3(1,0,0.5)));
    viewer.addRenderable(red_pen);


    ////bookshelf
    std::string bookshelf_mesh_path = "./../../sfmlGraphicsPipeline/meshes/bookshelf.obj";
    auto bookshelf = std::make_shared<LightedMeshRenderable>(phongShader, bookshelf_mesh_path, Material::Plastic("cyan"));
    viewer.addRenderable(bookshelf);
    bookshelf->setGlobalTransform(glm::translate(bookshelf->getGlobalTransform(), glm::vec3(-13,0.8,-37)));
    bookshelf->setGlobalTransform(glm::rotate(bookshelf->getGlobalTransform(), glm::radians(20.0f), glm::vec3(0,1,0)));


    std::string book_mesh_path = "./../../sfmlGraphicsPipeline/meshes/book_colored.obj";
    auto bookMat = std::make_shared<Material>(glm::vec3(0), glm::vec3(1), glm::vec3(1), 100.0f); 
    std::string red_book_texture_path = "./../../sfmlGraphicsPipeline/textures/red_book.png";
    std::string purple_book_texture_path = "./../../sfmlGraphicsPipeline/textures/purple_book.png";
    std::string blue_book_texture_path = "./../../sfmlGraphicsPipeline/textures/blue_book.png";

    auto book1 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_mesh_path,
        bookMat,
        red_book_texture_path,
        lightbox_dir,
        lightbox_dir
    );    
    viewer.addRenderable(book1);
    HierarchicalRenderable::addChild(bookshelf, book1);
    book1->setGlobalTransform(glm::translate(book1->getGlobalTransform(), glm::vec3(-1,0.36,0)));


    auto book2 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_mesh_path,
        bookMat,
        purple_book_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    viewer.addRenderable(book2);
    HierarchicalRenderable::addChild(bookshelf, book2);
    book2->setGlobalTransform(glm::translate(book2->getGlobalTransform(), glm::vec3(2,1.15,0)));
    book2->setGlobalTransform(glm::rotate(book2->getGlobalTransform(), glm::radians(90.0f), glm::vec3(1,0,0)));
    book2->setGlobalTransform(glm::rotate(book2->getGlobalTransform(), glm::radians(270.0f), glm::vec3(0,0,1)));

    auto book3 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_mesh_path,
        bookMat,
        blue_book_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    viewer.addRenderable(book3);
    HierarchicalRenderable::addChild(bookshelf, book3);
    book3->setGlobalTransform(glm::translate(book3->getGlobalTransform(), glm::vec3(-2.06,7,0)));
    book3->setGlobalTransform(glm::scale(book3->getGlobalTransform(), glm::vec3(1.5,1,1)));
    book3->setGlobalTransform(glm::rotate(book3->getGlobalTransform(), glm::radians(90.0f), glm::vec3(1,0,0)));
    book3->setGlobalTransform(glm::rotate(book3->getGlobalTransform(), glm::radians(270.0f), glm::vec3(0,0,1)));

    auto book4 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_mesh_path,
        bookMat,
        red_book_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    viewer.addRenderable(book4);
    HierarchicalRenderable::addChild(bookshelf, book4);
    book4->setGlobalTransform(glm::translate(book4->getGlobalTransform(), glm::vec3(-2.16,4.2,0)));
    book4->setGlobalTransform(glm::scale(book4->getGlobalTransform(), glm::vec3(0.7,1.3,1.4)));
    book4->setGlobalTransform(glm::rotate(book4->getGlobalTransform(), glm::radians(90.0f), glm::vec3(1,0,0)));
    book4->setGlobalTransform(glm::rotate(book4->getGlobalTransform(), glm::radians(270.0f), glm::vec3(0,0,1)));

    std::string book_pile_mesh_path = "./../../sfmlGraphicsPipeline/meshes/book_pile.obj";
    std::string book_pile_texture_path = "./../../sfmlGraphicsPipeline/textures/book_pile.png";
    auto book_pile = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_pile_mesh_path,
        bookMat,
        book_pile_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    viewer.addRenderable(book_pile);

    auto book_pile_top = std::make_shared<EnvMapMeshRenderable>(
            envmapShader,
            book_pile_mesh_path,
            bookMat,
            book_pile_texture_path,
            lightbox_dir,
            lightbox_dir
    );
    viewer.addRenderable(book_pile_top);

    book_pile_top->setGlobalTransform(glm::translate(book_pile_top->getGlobalTransform(), glm::vec3(0,5.6,0)));

    HierarchicalRenderable::addChild(book_pile, book_pile_top);

    book_pile->setGlobalTransform(glm::translate(book_pile->getGlobalTransform(), glm::vec3(-21,0.2,-35)));


    auto book_pile2 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_pile_mesh_path,
        bookMat,
        book_pile_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    viewer.addRenderable(book_pile2);
    book_pile2->setGlobalTransform(glm::translate(book_pile2->getGlobalTransform(), glm::vec3(-22.7,0.2,-45)));

    auto book_pile3 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_pile_mesh_path,
        bookMat,
        book_pile_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    viewer.addRenderable(book_pile3);
    book_pile3->setGlobalTransform(glm::translate(book_pile3->getGlobalTransform(), glm::vec3(-14.3,0.2,-48)));

    auto book_stop_train = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_mesh_path,
        bookMat,
        red_book_texture_path,
        lightbox_dir,
        lightbox_dir
    ); 
    viewer.addRenderable(book_stop_train);
    book_stop_train->setGlobalTransform(glm::translate(book_stop_train->getGlobalTransform(), glm::vec3(-27,0.4,-66)));
    book_stop_train->setGlobalTransform(glm::rotate(book_stop_train->getGlobalTransform(), glm::radians(110.0f), glm::vec3(0,1,0)));
    book_stop_train->setGlobalTransform(glm::scale(book_stop_train->getGlobalTransform(), glm::vec3(1,2,1)));


    auto random_book1 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_mesh_path,
        bookMat,
        purple_book_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    viewer.addRenderable(random_book1);
    random_book1->setGlobalTransform(glm::translate(random_book1->getGlobalTransform(), glm::vec3(-30,0.2,-45)));
    random_book1->setGlobalTransform(glm::rotate(random_book1->getGlobalTransform(), glm::radians(90.0f), glm::vec3(0,1,0)));

    auto random_book2 = std::make_shared<EnvMapMeshRenderable>(
        envmapShader,
        book_mesh_path,
        bookMat,
        blue_book_texture_path,
        lightbox_dir,
        lightbox_dir
    );
    viewer.addRenderable(random_book2);
    random_book2->setGlobalTransform(glm::translate(random_book2->getGlobalTransform(), glm::vec3(-20,0.2,-25)));
    random_book2->setGlobalTransform(glm::rotate(random_book2->getGlobalTransform(), glm::radians(20.0f), glm::vec3(0,1,0)));


    //////////////////////////LIGHTS///////////////////////////////////////////////

    /////Lamp
    std::string lamp_mesh_path = "./../../sfmlGraphicsPipeline/meshes/lamp.obj";
	std::string lamp_texture_path = "./../../sfmlGraphicsPipeline/textures/lamp.png";
    
    auto lamp = std::make_shared<LightedMeshRenderable>(phongShader, lamp_mesh_path, Material::Pearl());
    lamp->setLocalTransform(glm::translate(lamp->getLocalTransform(), glm::vec3(5.3,3.5,8)));
    lamp->setLocalTransform(glm::rotate(lamp->getLocalTransform(), glm::radians(110.0f), glm::vec3(0,1,0)));
    viewer.addRenderable(lamp);

    //put a spotlight above the table
    glm::vec3 s_position(5.5,5.0,8.0), s_spotDirection = glm::normalize(glm::vec3(1.0,-1.0,0.0)); //glm::normalize(glm::vec3(1.0,-1.0,0.3));
    glm::vec3 s_ambient(1.0,1.0,1.0), s_diffuse(0.5,0.5,0.25), s_specular(0.5,0.5,0.25);
    float s_constant=1.0, s_linear=0.0, s_quadratic=0.0;
    float s_innerCutOff=std::cos(glm::radians(20.0f)), s_outerCutOff=std::cos(glm::radians(40.0f));
    SpotLightPtr spotLight = std::make_shared<SpotLight>(s_position, s_spotDirection,
                                                        s_ambient, s_diffuse, s_specular,
                                                        s_constant, s_linear, s_quadratic,
                                                        s_innerCutOff, s_outerCutOff);
    viewer.addSpotLight(spotLight);
    spotLight->setGlobalTransform(glm::rotate(spotLight->getGlobalTransform(), glm::radians(90.0f), glm::vec3(0,-1,0)));
    spotLight->setGlobalTransform(glm::rotate(spotLight->getGlobalTransform(), glm::radians(30.0f), glm::vec3(-1,0,0)));

    SpotLightRenderablePtr spotLightRenderable = std::make_shared<SpotLightRenderable>(flatShader, spotLight);
    glm::mat4 spotLightlocalTransformation = glm::scale(glm::mat4(1.0), glm::vec3(0.5,0.5,0.5));
    spotLightRenderable->setLocalTransform(spotLightlocalTransformation);
    //viewer.addRenderable(spotLightRenderable);

    //Define a point light (to simulate the redish light in the lamp)
    /*glm::vec3 p_position(0.0,0.0,0.0), p_ambient(0.0,0.0,0.0), p_diffuse(0.0,0.0,0.0), p_specular(0.0,0.0,0.0);
    float p_constant=0.0, p_linear=0.0, p_quadratic=0.0;

    p_position = glm::vec3(5.25, 5.1, 7.9);
    p_ambient = glm::vec3(0.0,0.0,0.0);
    p_diffuse = glm::vec3(0.25,0.0,0.0);
    p_specular = glm::vec3(0.25,0.0,0.0);
    p_constant=1.0;
    p_linear=5e-1;
    p_quadratic=0;
    PointLightPtr pointLight1 = std::make_shared<PointLight>(p_position, p_ambient, p_diffuse, p_specular, p_constant, p_linear, p_quadratic);
    PointLightRenderablePtr pointLightRenderable1 = std::make_shared<PointLightRenderable>(flatShader, pointLight1);
    glm::mat4  PointLightLocalTransformation = glm::scale(glm::mat4(1.0), glm::vec3(0.2,0.2,0.2));
    pointLightRenderable1->setLocalTransform(PointLightLocalTransformation);
    viewer.addPointLight(pointLight1);
    viewer.addRenderable(pointLightRenderable1);*/
    
    //Define a directional light for the whole scene
    glm::vec3 d_direction = glm::normalize(glm::vec3(0.0,-1.0,-1.0));
    glm::vec3 d_ambient(0.3,0.3,0.3), d_diffuse(0.3,0.3,0.1), d_specular(0.3,0.3,0.1);
    glm::vec3 lightPosition(0.0,20,20);
    DirectionalLightPtr directionalLight = std::make_shared<DirectionalLight>(d_direction, d_ambient, d_diffuse, d_specular);
    directionalLight->setGlobalTransform(getTranslationMatrix(lightPosition) * directionalLight->getGlobalTransform());
    
    //Add a renderable to display the light and control it via mouse/key event
    DirectionalLightRenderablePtr directionalLightRenderable = std::make_shared<DirectionalLightRenderable>(flatShader, directionalLight);
    glm::mat4  directionalLightLocalTransformation = getScaleMatrix(0.5);
    directionalLightRenderable->setLocalTransform(directionalLightLocalTransformation);
    viewer.addDirectionalLight(directionalLight);
    viewer.addRenderable(directionalLightRenderable);


    std::string texture_path = "./../../sfmlGraphicsPipeline/textures/fabric_0023_color_1k.jpg";
    std::string normal_map_path = "./../../sfmlGraphicsPipeline/textures/fabric_0023_normal_opengl_1k.png";
    auto mtcube2 = std::make_shared<MultiTexturedCubeRenderable>(multiTexShader, texture_path, normal_map_path);

    //scale 
    mtcube2->setLocalTransform(glm::scale(mtcube2->getLocalTransform(), glm::vec3(10,0.01,10)));
    
    viewer.addRenderable(mtcube2);


    /////////////////////////BANNER GARLAND////////////////////
    {
        glm::vec3 bannerPlanep1(-16.5,30.0,-40.0),bannerPlanep2(-16.5,-1.0,-40.0), bannerPlanep3(-14.5,-1.0,-30.0), bannerPlanep4(-14.5,30.0,-30.0);
        PlanePtr bannerPlane = std::make_shared<Plane>(bannerPlanep1, bannerPlanep2, bannerPlanep3);
        system->addPlaneObstacle(bannerPlane);

        //Create a plane renderable to display the obstacle
        QuadMeshRenderablePtr bannerPlaneRenderable = std::make_shared<QuadMeshRenderable>(flatShader, bannerPlanep1, bannerPlanep2, bannerPlanep3, bannerPlanep4);
        //HierarchicalRenderable::addChild( systemRenderable, bannerPlaneRenderable );


        // Initialize particle attributes
        float pr = 0.3, pm = 10.0;
        glm::vec3 pv(0.0, 0.0, 0.0);

        // Define line properties
        int particleCount = 11;
        float lineLength = 4.5;
        float step = lineLength / (float)(particleCount - 1);
        glm::vec3 start(-20, 8.8, -34.0);
        glm::vec3 direction(step, 0.1, -step/2);

        // Create particles
        std::vector<ParticlePtr> particles(particleCount);
        for (int i = 0; i < particleCount; ++i) {
            glm::vec3 px = start + (float)i * direction;
            particles[i] = std::make_shared<Particle>(px, pv, pm, pr);
            system->addParticle(particles[i]);
        }

        // Fix the outside particles
        particles.front()->setFixed(true);
        badlyFixed = particles.front();
        particles.back()->setFixed(true);

        // Initialize spring attributes
        float stiffness = 4e3, l0 = step, damping = 0.3;

        // Create springs between particles
        std::list<SpringForceFieldPtr> springForceFields;
        for (int i = 0; i < particleCount - 1; ++i) {
            SpringForceFieldPtr spring = std::make_shared<SpringForceField>(
                particles[i], particles[i + 1], stiffness, l0, damping);
            springForceFields.push_back(spring);
            system->addForceField(spring);
        }

        // Apply gravity
        ConstantForceFieldPtr gravityForceField = std::make_shared<ConstantForceField>(
            system->getParticles(), DynamicSystem::gravity);
        system->addForceField(gravityForceField);

        // Apply damping to simulate air friction
        float dampingCoefficient = 8.0;
        DampingForceFieldPtr dampingForceField = std::make_shared<DampingForceField>(
            system->getParticles(), dampingCoefficient);
        system->addForceField(dampingForceField);

        // Visualize particles
        ParticleListRenderablePtr particleListRenderable =
            std::make_shared<ParticleListRenderable>(instancedShader, particles);
        //HierarchicalRenderable::addChild(systemRenderable, particleListRenderable);

        // Visualize springs
        auto springsRenderable =
            std::make_shared<SpringListRenderable>(flatShader, springForceFields);
        HierarchicalRenderable::addChild(systemRenderable, springsRenderable);

        auto springsRenderableGarland =
            std::make_shared<SpringListRenderableGarland>(flatShader, springForceFields);
        HierarchicalRenderable::addChild(systemRenderable, springsRenderableGarland);
        springsRenderableGarland->set_color("red");

        // Visualize gravity
        ConstantForceFieldRenderablePtr gravityRenderable =
            std::make_shared<ConstantForceFieldRenderable>(flatShader, gravityForceField);
        //HierarchicalRenderable::addChild(systemRenderable, gravityRenderable);
    }

    {
        // Initialize particle attributes
        float pr = 0.1, pm = 10.0;
        glm::vec3 pv(0.0, 0.0, 0.0);

        // Define line properties
        int particleCount = 16;
        float lineLength = 7.0;
        float step = lineLength / (float)(particleCount - 1);
        glm::vec3 start(-22.0, 5.0, -45.0);
        glm::vec3 direction(step, 0.0, -step/2);

        // Create particles
        std::vector<ParticlePtr> particles(particleCount);
        for (int i = 0; i < particleCount; ++i) {
            glm::vec3 px = start + (float)i * direction;
            particles[i] = std::make_shared<Particle>(px, pv, pm, pr);
            system->addParticle(particles[i]);
        }

        // Fix the outide particles
        particles.front()->setFixed(true);
        particles.back()->setFixed(true);

        // Initialize spring attributes
        float stiffness = 8e3, l0 = step, damping = 0.3;

        // Create springs between particles
        std::list<SpringForceFieldPtr> springForceFields;
        for (int i = 0; i < particleCount - 1; ++i) {
            SpringForceFieldPtr spring = std::make_shared<SpringForceField>(
                particles[i], particles[i + 1], stiffness, l0, damping);
            springForceFields.push_back(spring);
            system->addForceField(spring);
        }

        // Apply gravity
        ConstantForceFieldPtr gravityForceField = std::make_shared<ConstantForceField>(
            system->getParticles(), DynamicSystem::gravity);
        system->addForceField(gravityForceField);

        // Apply damping to simulate air friction
        float dampingCoefficient = 3.0;
        DampingForceFieldPtr dampingForceField = std::make_shared<DampingForceField>(
            system->getParticles(), dampingCoefficient);
        system->addForceField(dampingForceField);

        // Visualize particles
        ParticleListRenderablePtr particleListRenderable =
            std::make_shared<ParticleListRenderable>(instancedShader, particles);
        //HierarchicalRenderable::addChild(systemRenderable, particleListRenderable);

        // Visualize springs
        auto springsRenderable =
            std::make_shared<SpringListRenderable>(flatShader, springForceFields);
        HierarchicalRenderable::addChild(systemRenderable, springsRenderable);

        auto springsRenderableGarland =
            std::make_shared<SpringListRenderableGarland>(flatShader, springForceFields);
        HierarchicalRenderable::addChild(systemRenderable, springsRenderableGarland);
        springsRenderableGarland->set_color("random");

        // Visualize gravity
        ConstantForceFieldRenderablePtr gravityRenderable =
            std::make_shared<ConstantForceFieldRenderable>(flatShader, gravityForceField);
        //HierarchicalRenderable::addChild(systemRenderable, gravityRenderable);
    }

    //////////////////////////Ball///////////////////////////////////////////////


    //Initialize a plane from 3 points and add it to the system as an obstacle
    glm::vec3 bumperp1(-2.9,1.0,1.0),bumperp2(-2.9,-1.0,1.0), bumperp3(-2.9,-1.0,-1.0), bumperp4(-2.9,1.0,-1.0);
    PlanePtr bumperPlane = std::make_shared<Plane>(bumperp1, bumperp2, bumperp3);
    system->addPlaneObstacle(bumperPlane);

    //Create a plane renderable to display the obstacle
    QuadMeshRenderablePtr bumperPlaneRenderable = std::make_shared<QuadMeshRenderable>(flatShader, bumperp1, bumperp2, bumperp3, bumperp4);
    //HierarchicalRenderable::addChild( systemRenderable, bumperPlaneRenderable );
    
    {

        //Initialize a particle with position, velocity, mass and radius and add it to the system
        glm::vec3  ballpx = glm::vec3(6.0,3.9,4.0);
        glm::vec3  ballpv = glm::vec3(0.0,0.0,0.0);
        float ballpr = 0.5;
        float ballpm = 1.0;
        ball = std::make_shared<Particle>( ballpx, ballpv, ballpm, ballpr );
        //add a bit of velocity
        ball->incrVelocity(glm::vec3(-0.98,0.0,-0.442));

        //Create a particleRenderable for each particle of the system
        //DynamicSystemRenderable act as a hierarchical renderable
        //This which allows to easily apply transformation on the visualiazation of a dynamicSystem
        ParticleRenderablePtr ballRenderable = std::make_shared<ParticleRenderable>(phongShader, ball);
        HierarchicalRenderable::addChild( systemRenderable, ballRenderable );
    }
    ball->setFixed(true);
    system->addParticle( ball );

    //Initialize a force field that apply to all the particles of the system to simulate gravity
    //Add it to the system as a force field
    ConstantForceFieldPtr gravityForceField = std::make_shared<ConstantForceField>(system->getParticles(), DynamicSystem::gravity );
    system->addForceField( gravityForceField );

    //////////////////////////ANIMATION ROTATION CHEAP///////////////////////////////////////////////
    float locomotive_rotation_start = 0;
    float locomotive_rotation_x = 0.0;
    float locomotive_rotation_y = 0.14;
    float locomotive_rotation_z = 0.0;

    //rotate global transformation of the locomotive
    float arc_start_time = 0.0f;      // Temps de départ de l'animation
    float arc_duration = 17.0f;       // Durée de l'animation
    float radius = 3.0f;             // Rayon du cercle
    float y_position = -0.14f;        // Hauteur constante (axe Y)
    
    locomotive->addLocalTransformKeyframe(glm::rotate(locomotive->getLocalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0);
    carriage1->addLocalTransformKeyframe(glm::rotate(carriage1->getLocalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0);
    carriage2->addLocalTransformKeyframe(glm::rotate(carriage2->getLocalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0);
    carriage3->addLocalTransformKeyframe(glm::rotate(carriage3->getLocalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0);
    
    carriage1->addGlobalTransformKeyframe(glm::rotate(carriage1->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0);
    carriage2->addGlobalTransformKeyframe(glm::rotate(carriage2->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0);
    carriage3->addGlobalTransformKeyframe(glm::rotate(carriage3->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0);

    carriage1->addGlobalTransformKeyframe(glm::rotate(carriage1->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0.001);
    carriage2->addGlobalTransformKeyframe(glm::rotate(carriage2->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0.001);
    carriage3->addGlobalTransformKeyframe(glm::rotate(carriage3->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), 0.001);

    // Ajout des keyframes pour créer l'arc
    float arc_degrees = 360.0f * 5.0;
    glm::highp_mat4 locomotive_rotation_end_position;
    for (int i = 0; i <= arc_degrees; ++i) {
        float t = arc_start_time + (arc_duration / arc_degrees) * i; // Temps pour chaque étape
        float angle = glm::radians((float)i);       // Proportion de l'arc

        float x = radius * glm::cos(angle); // Position en X
        float z = radius * glm::sin(angle); // Position en Z

        // Ajouter un keyframe pour chaque étape
        auto translation_i = glm::translate(glm::mat4(1.0), -glm::vec3(x, y_position, z));

        //add a global rotation for realistic rotation
        glm::highp_mat4 train_rotation = glm::rotate(translation_i, -angle, glm::vec3(0,1,0));
        locomotive->addGlobalTransformKeyframe(train_rotation, t);
        locomotive_rotation_end_position = train_rotation;

        float angle_balance = angle - glm::radians((float)i-carriage_length);

        //add global rotation for the carriages
        carriage1->addGlobalTransformKeyframe(glm::rotate(carriage1->getGlobalTransform(), angle_balance, glm::vec3(0,1,0)), t);
        carriage2->addGlobalTransformKeyframe(glm::rotate(carriage1->getGlobalTransform(), angle_balance, glm::vec3(0,1,0)), t);
        carriage3->addGlobalTransformKeyframe(glm::rotate(carriage1->getGlobalTransform(), angle_balance, glm::vec3(0,1,0)), t);
    }

    auto camera_global_position = viewer.getCamera().getGlobalTransform(); 


    /*********CAMERA PHASE 1***********/
    float camera_arc_phase1_duration = 5.0;

    auto camera_rotated_phase1= glm::rotate(camera_global_position, glm::radians(270.0f), glm::vec3(1,0,0));
    auto camera_translated_phase1 = glm::translate(camera_rotated_phase1, glm::vec3(7,12,2));

    viewer.getCamera().addGlobalTransformKeyframe(
        camera_translated_phase1, locomotive_rotation_start); 

    viewer.getCamera().addGlobalTransformKeyframe(
        camera_translated_phase1, locomotive_rotation_start + 2); 

    /*********CAMERA PHASE 2***********/
    //move to see the whole arc
    auto camera_rotated_phase2= glm::rotate(camera_global_position, glm::radians(300.0f), glm::vec3(1,0,0));
    auto camera_translated_phase2 = glm::translate(camera_rotated_phase2, glm::vec3(0,10,8));

    viewer.getCamera().addGlobalTransformKeyframe(
        camera_translated_phase2, locomotive_rotation_start + camera_arc_phase1_duration + 0.001); // Initial frame, no movement

    viewer.getCamera().addGlobalTransformKeyframe(
        camera_translated_phase2, locomotive_rotation_start+arc_duration); // Initial frame, no movement


    //reset rotation at the end
    locomotive->addLocalTransformKeyframe(glm::rotate(locomotive->getLocalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), arc_duration + 60);
    locomotive->addGlobalTransformKeyframe(glm::rotate(locomotive->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), arc_duration + 60);
    carriage1->addLocalTransformKeyframe(glm::rotate(carriage1->getLocalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), arc_duration + 60);
    carriage2->addLocalTransformKeyframe(glm::rotate(carriage2->getLocalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), arc_duration + 60);
    carriage3->addLocalTransformKeyframe(glm::rotate(carriage3->getLocalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), arc_duration + 60);
    carriage1->addGlobalTransformKeyframe(glm::rotate(carriage1->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), arc_duration + 60);
    carriage2->addGlobalTransformKeyframe(glm::rotate(carriage2->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), arc_duration + 60);
    carriage3->addGlobalTransformKeyframe(glm::rotate(carriage3->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), arc_duration + 60);

    ////////////////////////////////////////ANIMATION TO TRANSLATE///////////////////////////////////////////////
    float locomotive_translation_start = arc_start_time + arc_duration;
    float locomotive_translation_duration = 20.0;

    //keep position of the locomotive
    locomotive->addGlobalTransformKeyframe(glm::translate(locomotive_rotation_end_position, glm::vec3(0,0,0)), locomotive_translation_start + 0.002);

    auto rotation = glm::rotate(locomotive_rotation_end_position, glm::radians(20.0f), glm::vec3(0,1,0));
    auto translation = glm::translate(rotation, glm::vec3(0,0,-0.1));
    locomotive->addGlobalTransformKeyframe(translation, locomotive_translation_start + 0.1);

    //rotate back the carriages to keep them straight
    carriage1->addGlobalTransformKeyframe(glm::rotate(carriage1->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), locomotive_translation_start + 0.3);
    carriage2->addGlobalTransformKeyframe(glm::rotate(carriage2->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), locomotive_translation_start + 0.5);
    carriage3->addGlobalTransformKeyframe(glm::rotate(carriage3->getGlobalTransform(), glm::radians(0.0f), glm::vec3(0,1,0)), locomotive_translation_start + 0.7);

    //translate
    //locomotive->addGlobalTransformKeyframe(glm::translate(translation, glm::vec3(0,0,-80)), locomotive_translation_start + locomotive_translation_duration);
    locomotive->addGlobalTransformKeyframe(glm::translate(translation, glm::vec3(0,0,-69)), locomotive_translation_start + 17.25);
    locomotive->addGlobalTransformKeyframe(glm::translate(translation, glm::vec3(0,0,-69)), locomotive_translation_start + locomotive_translation_duration);

    //get position of the carriages and translate them
    auto carriage1_position = carriage1->getGlobalTransform();
    auto carriage1_translation = glm::translate(carriage1_position, glm::vec3(0,0,0));

    auto carriage2_position = carriage2->getGlobalTransform();
    auto carriage2_translation = glm::translate(carriage2_position, glm::vec3(0,0,0));

    //set the camera to follow the locomotive
    //rotation
    auto camera_at_locomotive = glm::rotate(camera_global_position, glm::radians(20.0f), glm::vec3(0,1,0));
    //move to the locomotive
    camera_at_locomotive = glm::translate(camera_at_locomotive, glm::vec3(0,-1,-6));

    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(camera_at_locomotive, glm::vec3(0,0,0)), locomotive_translation_start + 0.001);

    auto camera_translated = glm::translate(camera_at_locomotive, glm::vec3(0,0,-41));
    //use carriage translation to follow the locomotive
    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(camera_translated, glm::vec3(0,0,0)), locomotive_translation_start + locomotive_translation_duration/2);

    //on the second half of the translation, move the camera to the left of the locomotive
    auto camera_samelvl_locomotive = glm::translate(camera_translated, glm::vec3(2,0,-6 -1.5));
    camera_samelvl_locomotive = glm::rotate(camera_samelvl_locomotive, glm::radians(90.0f), glm::vec3(0,1,0));
    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(camera_samelvl_locomotive, glm::vec3(0,0,0)), locomotive_translation_start + locomotive_translation_duration/2 + 1.5);


    auto camera_ahead_locomotive = glm::translate(camera_translated, glm::vec3(0,0,-12 -3));
    camera_ahead_locomotive = glm::rotate(camera_ahead_locomotive, glm::radians(180.0f), glm::vec3(0,1,0));
    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(camera_ahead_locomotive, glm::vec3(0,0,0)), locomotive_translation_start + locomotive_translation_duration/2 + 3);

    auto camera_ahead_locomotive2 = glm::translate(camera_ahead_locomotive, glm::vec3(0,0,40 -12 - 0.4));
    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(camera_ahead_locomotive2, glm::vec3(0,0,0)), locomotive_translation_start + locomotive_translation_duration);

    ////////////////////////////////////////ANIMATION LOOK FROM TABLE///////////////////////////////////////////////
    float locomotive_look_start = locomotive_translation_start + locomotive_translation_duration;
    float locomotive_look_duration = 10.0;

    
    //set the camera behind the table
    auto camera_behind_table = glm::translate(camera_global_position, glm::vec3(-2,10,12));

    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(camera_behind_table, glm::vec3(0,0,0)), locomotive_look_start + 0.01); // Initial frame, no movement

    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(camera_behind_table, glm::vec3(0,0,0)), locomotive_look_start + locomotive_look_duration/10); // Initial frame, no movement

     //set the camera above the table
    auto camera_above_table = glm::translate(camera_behind_table, glm::vec3(6,-6,-10));
    camera_above_table = glm::rotate(camera_above_table, glm::radians(-20.0f), glm::vec3(1,0,0));
    camera_above_table = glm::rotate(camera_above_table, glm::radians(20.0f), glm::vec3(0,1,0));
    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(camera_above_table, glm::vec3(0,0,0)), locomotive_look_start + locomotive_look_duration/2 - 2);
    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(camera_above_table, glm::vec3(0,0,0)), locomotive_look_start + locomotive_look_duration - 3);

    ////////////////////////////////////////ANIMATION TO THE HORIZON///////////////////////////////////////////////
    float locomotive_horizon_x = 0.0;
    float locomotive_horizon_y = 0.14;
    float locomotive_horizon_z = -2.0; 

    float locomotive_horizon_start = locomotive_look_start + locomotive_look_duration + 0.001;
    float locomotive_setup_duration = 2;
    float locomotive_horizon_duration = 12.0;

    locomotive->setGlobalTransform(glm::translate(locomotive->getGlobalTransform(), glm::vec3(locomotive_horizon_x,locomotive_horizon_y,locomotive_horizon_z)));

    //global translation animation of the locomotive
    locomotive->addGlobalTransformKeyframe(glm::translate(translation, glm::vec3(0,0,-69)), locomotive_horizon_start + 0.999);
    locomotive->addGlobalTransformKeyframe(glm::translate(locomotive->getGlobalTransform(), glm::vec3(locomotive_horizon_x,15,locomotive_horizon_z)), locomotive_horizon_start + 1);
    locomotive->addGlobalTransformKeyframe(glm::translate(locomotive->getGlobalTransform(), glm::vec3(locomotive_horizon_x,locomotive_horizon_y,locomotive_horizon_z)), locomotive_horizon_start + locomotive_setup_duration);
    locomotive->addGlobalTransformKeyframe(glm::translate(locomotive->getGlobalTransform(), glm::vec3(locomotive_horizon_x,locomotive_horizon_y,locomotive_horizon_z - 50)), locomotive_horizon_start + locomotive_setup_duration + locomotive_horizon_duration);



    // Ensure the camera remains static during the first second
    viewer.getCamera().addGlobalTransformKeyframe(
        viewer.getCamera().getGlobalTransform(), locomotive_horizon_start + locomotive_setup_duration +1);

    // Start camera motion at t=2
    //move on the x axis
    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(viewer.getCamera().getGlobalTransform(), glm::vec3(0, -1.0, -17)), locomotive_horizon_start + locomotive_setup_duration + 1.001);
    viewer.getCamera().addGlobalTransformKeyframe(
        glm::translate(viewer.getCamera().getGlobalTransform(), glm::vec3(0, -1.0, -34)), locomotive_horizon_start + locomotive_setup_duration + locomotive_horizon_duration);   

    //////////////////////////ANIMATION CREDITS///////////////////////////////////////////////
    float credits_start = locomotive_horizon_start + locomotive_horizon_duration/2;
    float credits_duration = locomotive_horizon_duration;

    std::string cree_par_mesh_path = "./../../sfmlGraphicsPipeline/meshes/cree_par.obj";
    std::string baptiste_mesh_path = "./../../sfmlGraphicsPipeline/meshes/baptiste.obj";

    auto cree_par = std::make_shared<MeshRenderable>(phongShader, cree_par_mesh_path);
    cree_par->setGlobalTransform(glm::translate(cree_par->getGlobalTransform(), glm::vec3(3,-2,-20)));
    cree_par->setGlobalTransform(glm::rotate(cree_par->getGlobalTransform(), glm::radians(90.0f), glm::vec3(1,0,0)));
    viewer.addRenderable(cree_par);

    auto baptiste = std::make_shared<MeshRenderable>(phongShader, baptiste_mesh_path);
    baptiste->setGlobalTransform(glm::translate(baptiste->getGlobalTransform(), glm::vec3(0,0,4)));
    viewer.addRenderable(baptiste);
    HierarchicalRenderable::addChild(cree_par, baptiste);

    cree_par->addGlobalTransformKeyframe(glm::translate(cree_par->getGlobalTransform(), glm::vec3(0,0,0)), 0);
    cree_par->addGlobalTransformKeyframe(glm::translate(cree_par->getGlobalTransform(), glm::vec3(0,0,0)), credits_start);
    cree_par->addGlobalTransformKeyframe(glm::translate(cree_par->getGlobalTransform(), glm::vec3(0,-25,-32)), credits_start + credits_duration);

}

int main() 
{
    ParticlePtr ball;
    ParticlePtr badlyFixed;
	Viewer viewer(1280,720, glm::vec4(0.8, 0.8, 0.8, 1.0));
	initialize_scene(viewer, ball,badlyFixed);
    //viewer.startAnimation();

    //todo changer mod de flou du parquet en fonction du temps
    //todo cacher repère à l'origine

    bool ballIsMoving = false;
    bool badlyFixedUnfixed = false;

	while( viewer.isRunning() )
	{
		viewer.handleEvent();
		viewer.animate();
		viewer.draw();
		viewer.display();

        float time = viewer.getTime();

        if (!ballIsMoving and time > 7.5) {

            ball->setFixed(false);
            ballIsMoving = true;
        } else if (!badlyFixedUnfixed and time > 21)
        {
            badlyFixed->setFixed(false);
            badlyFixedUnfixed = true;
        }

	}	

	return EXIT_SUCCESS;
}